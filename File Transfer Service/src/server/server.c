/**
 * @brief poll() server implementation. This implementation uses a
 * multi-threaded approach: A single, dedicated "server" thread handles *all*
 * I/O operations, while a pool of worker threads are kept in reserve in a
 * thread pool for handling non-I/O operations.
 *
 * This approach maximizes efficiency; Threads do not have to compete over
 * shared I/O resources, and the "server" thread only has to work on listening,
 * reading, and writing, passing raw data to worker threads to perform
 * validation, or other such tasks that may be started immediately once the raw
 * bytes have become available.
 */

#include <arpa/inet.h> // htons(), htonl(), ntohs(), ntohl()
#include <netinet/in.h>
#include <poll.h> // struct pollfd, poll()
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/eventfd.h> // eventfd
#include <sys/socket.h>  // bind()
#include <unistd.h>      // close()

#include "blocking_queue.h"
#include "protocol.h"
#include "query.h"
#include "server.h"
#include "signal_handler.h"
#include "thread_pool.h"
#include "utils.h"

#define REGISTERED_PORTS_LOWER_LIMIT 1025
#define MAX_SIZE_RESPONSE_QUEUE      256

// Useful for artificially waking up poll()
// see: man eventfd(2)
uint64_t wakeup_hint = 1;

struct server_
{
    pthread_t server_io_thread;
    pthread_t session_manager_thread;

    execution_status_t execution_status;
    thread_pool_t *    worker_thread_pool;

    uint16_t        port;
    struct pollfd * clients;
    size_t          client_capacity;
    size_t          qty_clients;

    int listener_fd;
    int wakeup_fd;

    uint8_t            inbuf[MAX_SIZE_MESSAGE];
    uint8_t            outbuf[MAX_SIZE_MESSAGE];
    blocking_queue_t * response_queue;
};

/**
 * @brief   Bind the new-incoming-connection event listener to an address and
 *          port, and register the wakeup event listener.
 *
 * @param server: non-NULL server_t *
 * @return 0: success
 *         !0: error
 */
static int server_init(server_t * server);

/**
 * @brief Dispatches the server's dedicated thread to run the main server loop
 *
 * @param server
 * @return
 */

static void * server_thread_init(void * server);

/**
 * @brief This function contains the server's core functionality: the event
 * handler loop. While in a "RUN" state (the server has been started with
 * server_start()), the server continuously calls poll() to monitor an array of
 * pfds (see man poll) for new events. The array of pfds includes two inherent
 * file descriptors: a listener to accept new connections, and a wakeup event
 * file descriptor which wakes up the waiting server when it is time to shut
 * down.
 *
 * @param server: non-NULL server_t *
 * @return 0: server exited with no errors
 *         !0: error
 */
static int server_event_loop(server_t * server);

/**
 * @brief Add a newly connected client to the list of pfds to monitor.
 *
 * @param server: non-NULL server_t *
 * @param new_fd: file descriptor for the new connection
 * @return:
 */
static int add_client(server_t * server, int new_fd);

/**
 * @brief
 *
 * @param server
 * @param index
 * @return
 */
static int remove_client(server_t * server, int fd_to_remove);

/**
 * @brief Server event demultiplexor
 *
 * @param server
 * @return
 */
static int handle_io_events(server_t * server);

/**
 * @brief
 * @param client_fd
 * @param server
 * @return
 */
static int parse_client_request(int client_fd, server_t * server);

int
server_create (server_t ** server, uint16_t desired_port)
{
    int exit_status = EXIT_FAILURE;

    if ((NULL == server) || (NULL != *server))
    {
        PRINT_DEBUG("server_create: param `server` not a NULL server_t **\n");
        goto END;
    }

    *server = calloc(1, sizeof(server_t));
    if (NULL == *server)
    {
        PRINT_DEBUG("init_server: calloc failure\n");
        goto END;
    }

    server_t * server_p = *server;

    pthread_t          server_io_thread   = { 0 };
    execution_status_t execution_status   = SHUTDOWN;
    thread_pool_t *    worker_thread_pool = NULL;
    uint16_t           port               = desired_port;
    struct pollfd *    clients            = NULL;
    size_t             client_capacity    = MAX_CONCURRENT_CLIENTS;
    size_t             qty_clients        = 0;
    int                listener_fd        = -1;
    int                wakeup_fd          = -1;

    memset(server_p->inbuf, 0, sizeof(MAX_SIZE_MESSAGE));
    memset(server_p->outbuf, 0, sizeof(MAX_SIZE_MESSAGE));
    blocking_queue_t * response_queue = NULL;

    worker_thread_pool = thread_pool_init(DEFAULT_THREAD_COUNT);
    if (NULL == worker_thread_pool)
    {
        PRINT_DEBUG("create_server: thread_pool_init failure\n");
        goto FREE_ON_FAIL;
    }

    client_capacity += 1; // listener
    client_capacity += 1; // wakeup eventfd

    clients = calloc(client_capacity, sizeof(struct pollfd));
    if (NULL == clients)
    {
        PRINT_DEBUG("create_server: calloc failure (pfds)\n");
        goto FREE_ON_FAIL;
    }

    response_queue = blocking_queue_create(MAX_SIZE_RESPONSE_QUEUE);
    if (NULL == response_queue)
    {
        PRINT_DEBUG("server_create: blocking_queue_create failed\n");
        goto FREE_ON_FAIL;
    }

    server_p->server_io_thread   = server_io_thread;
    server_p->execution_status   = execution_status;
    server_p->worker_thread_pool = worker_thread_pool;
    server_p->port               = port;
    server_p->clients            = clients;
    server_p->client_capacity    = client_capacity;
    server_p->qty_clients        = qty_clients;
    server_p->listener_fd        = listener_fd;
    server_p->wakeup_fd          = wakeup_fd;
    memset(server_p->inbuf, 0, sizeof(MAX_SIZE_MESSAGE));
    memset(server_p->outbuf, 0, sizeof(MAX_SIZE_MESSAGE));
    server_p->response_queue = response_queue;

    exit_status = server_init(*server);
    if (EXIT_SUCCESS == exit_status)
    {
        goto END;
    }

FREE_ON_FAIL:
    thread_pool_destroy(&worker_thread_pool);
    free(clients);
    clients = NULL;
    blocking_queue_destroy(&response_queue);
    free(*server);
    (*server) = NULL;

END:
    return exit_status;
}

int
server_start (server_t * server)
{
    int exit_status = EXIT_FAILURE;
    if (NULL == server)
    {
        PRINT_DEBUG("server_start: NULL ptr deref\n");
        goto END;
    }

    if (READY != server->execution_status)
    {
        PRINT_DEBUG("server_start: server not ready to start\n");
        goto END;
    }

    exit_status = listen(server->listener_fd, MAX_CONCURRENT_CLIENTS);

    if (EXIT_SUCCESS != exit_status)
    {
        PRINT_DEBUG("server_start: listen() failed\n");
        goto END;
    }

    exit_status = pthread_create(
        &(server->server_io_thread), NULL, server_thread_init, server);

    if (EXIT_SUCCESS != exit_status)
    {
        printf("\n\n    [!] FAILED TO START SERVER\n\n\n");
        close(server->listener_fd);
        goto END;
    }

    server->execution_status = RUN;
    printf("\n\n    SERVER LISTENING ON PORT: %u \n\n\n", server->port);

END:
    return exit_status;
}

int
server_shutdown (server_t ** server)
{
    int      exit_status   = EXIT_FAILURE;
    uint64_t wakeup_signal = 1;

    if (NULL == server)
    {
        PRINT_DEBUG("server_shutdown: NULL ptr deref\n");
        goto END;
    }

    server_t * server_p = (*server);
    if (RUN != server_p->execution_status)
    {
        PRINT_DEBUG("server_shutdown: Server isn't running\n");
        goto END;
    }

    thread_pool_destroy(&(server_p->worker_thread_pool));
    server_p->execution_status = SHUTDOWN;

    write((*server)->wakeup_fd, &wakeup_signal, sizeof(wakeup_signal));
    pthread_join(server_p->server_io_thread, NULL);

    exit_status = close(server_p->listener_fd);
    free(server_p->clients);

    free((*server));
    *server = NULL;

END:
    return exit_status;
}

static int
server_init (server_t * new_server)
{
    int exit_status = EXIT_FAILURE;
    int listener_fd = 0;
    int wakeup_fd   = 0;

    struct sockaddr_in server_addr = { 0 };
    server_addr.sin_family         = AF_INET;
    server_addr.sin_port           = htons(new_server->port);
    server_addr.sin_addr.s_addr    = INADDR_ANY;

    if (NULL == new_server)
    {
        PRINT_DEBUG("server_init: Illegal argument (NULL pointer).\n");
        goto END;
    }

    listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (0 > listener_fd)
    {
        PRINT_DEBUG("server_init: Failed to bind listener socket\n");
        goto END;
    }

    wakeup_fd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
    if (0 > wakeup_fd)
    {
        close(listener_fd);
        PRINT_DEBUG("server_init: failed to assign shutdown eventfd\n");
        goto END;
    }

    exit_status = bind(
        listener_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (EXIT_SUCCESS != exit_status)
    {
        PRINT_DEBUG("\n[!] -- Failed to bind listener socket to port %d\n\n",
                    new_server->port);
        close(listener_fd);
        close(wakeup_fd);
        goto END;
    }

    new_server->listener_fd = listener_fd;
    add_client(new_server, listener_fd);

    new_server->wakeup_fd = wakeup_fd;
    add_client(new_server, wakeup_fd);

    new_server->execution_status = READY;

END:
    return exit_status;
}

static void *
server_thread_init (void * server)
{
    server_event_loop((server_t *)server);
    return NULL;
}

static int
server_event_loop (server_t * server)
{
    int exit_status = EXIT_FAILURE;

    if (NULL == server)
    {
        PRINT_DEBUG("server_event_loop: NULL ptr deref\n");
        goto GRACEFUL_SHUTDOWN;
    }

    int events = -1;
    while (RUN == server->execution_status)
    {
        events = poll(server->clients, server->qty_clients, -1);
        if (0 == events)
        {
            continue;
        }
        else if (0 > events)
        {
            PRINT_DEBUG("Error with poll()\n");
            goto GRACEFUL_SHUTDOWN;
        }
        else
        {
            handle_io_events(server);
        }
    }

GRACEFUL_SHUTDOWN:

    exit_status = EXIT_SUCCESS;

    int     close_status = exit_status;
    uint8_t eof_msg      = 0;
    for (size_t i = 0; i < server->qty_clients; i++)
    {
        if ((server->clients[i].fd != server->listener_fd)
            && (server->clients[i].fd) != server->wakeup_fd)
        {
            send(server->clients[i].fd, &eof_msg, sizeof(eof_msg), 0);
        }
        close_status = close(server->clients[i].fd);
        if (EXIT_SUCCESS != close_status)
        {
            exit_status = close_status;
        }
    }

    return exit_status;
}

static int
add_client (server_t * server, int newfd)
{
    int exit_status = EXIT_FAILURE;

    if (NULL == server)
    {
        PRINT_DEBUG("add_pfd: NULL ptr deref\n");
        goto END;
    }

    if (server->client_capacity == server->qty_clients)
    {
        size_t new_capacity = server->client_capacity *= 2;
        server->clients = realloc(server->clients,
                                  sizeof(*(server->clients)) * new_capacity);

        if (NULL == server->clients)
        {
            PRINT_DEBUG("add_pfd: realloc failure\n");
            goto END;
        }
    }

    size_t next_pfd_idx = server->qty_clients;

    ((server->clients)[next_pfd_idx]).fd      = newfd;
    ((server->clients)[next_pfd_idx]).events  = POLLIN;
    ((server->clients)[next_pfd_idx]).revents = 0;

    server->qty_clients++;
    exit_status = EXIT_SUCCESS;
END:
    return exit_status;
}

static int
remove_client (server_t * server, int to_remove)
{
    int exit_status = EXIT_FAILURE;

    if (NULL == server)
    {
        PRINT_DEBUG("add_pfd: NULL ptr deref\n");
        goto END;
    }

    struct pollfd * pfds         = server->clients;
    int             pollfd_count = server->qty_clients;
    for (int idx = 0; idx < pollfd_count; idx++)
    {
        if (to_remove == pfds[idx].fd)
        {
            (server->clients)[idx]
                = (server->clients)[(server->qty_clients) - 1];
            server->qty_clients--;
        }
    }

    exit_status = EXIT_SUCCESS;

END:
    return exit_status;
}

static int
handle_io_events (server_t * server)
{
    int exit_status = EXIT_FAILURE;

    struct pollfd this_pfd = { 0 };

    int listener      = server->listener_fd;
    int shutdown_flag = server->wakeup_fd;

    memset(server->inbuf, 0, MAX_SIZE_MESSAGE);

    for (size_t pfd_idx = 0; pfd_idx < server->qty_clients; pfd_idx++)
    {
        this_pfd    = (server->clients)[pfd_idx];
        int this_fd = this_pfd.fd;

        if (0 == this_pfd.revents)
        {
            continue;
        }

        if ((POLLHUP & this_pfd.revents) || (POLLERR & this_pfd.revents))
        {
            printf("POLLHUP or POLLERR triggered\n");
            continue;
        }

        if (POLLIN & this_pfd.revents)
        {
            if (this_fd == shutdown_flag)
            {
                break;
            }
            else if (this_fd == listener)
            {
                printf("The listener has received a new connection.\n");
                int new_client_socket = accept(server->listener_fd, NULL, NULL);
                if (0 < new_client_socket)
                {
                    add_client(server, new_client_socket);
                }
                else
                {
                    PRINT_DEBUG("Error accepting client!\n");
                    continue;
                }

                PRINT_DEBUG("New cient connected (%d)! \n", new_client_socket);
                continue;
            }
            else
            {
                parse_client_request(this_fd, server);
            }
        }
    }
    printf("---------------------------------------------\n");
    return exit_status;
}

static int
parse_client_request (int client_fd, server_t * server)
{
    int       exit_status   = EXIT_FAILURE;
    ssize_t   bytes_read    = 0;
    ssize_t   bytes_written = 0;
    query_t * new_query     = NULL;

    bytes_read = recv(client_fd, server->inbuf, MAX_SIZE_MESSAGE, 0);
    printf("%d sent a message. \n", client_fd);
    if (1 > bytes_read)
    {
        if (0 > bytes_read)
        {
            PRINT_DEBUG("Fatal connection error with %d. ", client_fd);
        }

        PRINT_DEBUG("%d closed the connection. \n", client_fd);
        close(client_fd);
        remove_client(server, client_fd);
        exit_status = EXIT_FAILURE;
    }

    printf("Client request: \n");
    for (uint8_t byte = 0; byte < bytes_read; byte++)
    {
        printf("%u ", server->inbuf[byte]);
    }
    printf("\n\n");

    new_query = query_create(client_fd, server->inbuf, bytes_read);
    if (NULL == new_query)
    {
        PRINT_DEBUG("Query creation failed...\n");
        goto END;
    }

    int request_process_status = process_request(new_query);

    if (EXIT_SUCCESS == request_process_status)
    {
        ssize_t response_len = load_response(new_query, server->outbuf);

        printf("Server response: \n");
        for (uint8_t byte = 0; byte < response_len; byte++)
        {
            printf("%u ", server->outbuf[byte]);
        }
        printf("\n\n");

        bytes_written = send(client_fd, server->outbuf, response_len, 0);

        if (0 > bytes_written)
        {
            printf("server: failed to send data.\n");
            goto END;
        }
    }

    exit_status = EXIT_SUCCESS;

END:
    free(new_query);
    return exit_status;
}

/*** end of file ***/