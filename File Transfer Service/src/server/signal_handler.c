#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

#include "blocking_queue.h"
#include "signal_handler.h"
#include "utils.h"

pthread_t signal_handler_thread;
sigset_t  sigs_to_handle;

//    SIGNALS TO HANDLE    //

size_t signals[] = { SIGUSR1, SIGINT, SIGTERM, SIGHUP, SIGPIPE, SIGQUIT };

//    CUSTOM MESSAGES    //

char SIGUSR1_MSG[] = "\n[*] -- Program exited normally. \n\n";
char SIGINT_MSG[]  = "\n\n[*] -- SIGINT ignored. --\n\n";
char SIGTERM_MSG[] = "\n\n[*] -- SIGTERM ignored. -- \n\n";
char SIGHUP_MSG[]  = "\n\n[*] -- SIGHUP received. Ignored (no-op). --\n\n";
char SIGPIPE_MSG[] = "\n\n[*] -- Broken Pipe (SIGPIPE) received. Ignored.\n\n";
char SIGQUIT_MSG[] = "\n\n[*] -- SIGQUIT received. Ignored--\n\n";
char HOW_TO_QUIT[] = " *  type 'exit' to initiate a graceful shutdown.\n\n";

static void * init_sighandler_thread(void * sigmask);

int
signal_handler_init (void)
{
    int exit_status = EXIT_FAILURE;

    exit_status = sigemptyset(&sigs_to_handle);
    if (EXIT_SUCCESS != exit_status)
    {
        PRINT_DEBUG("signal_handler_start: sigemptyset() failed\n");
    }

    for (size_t sig = 0; sig < (sizeof(signals) / sizeof(size_t)); sig++)
    {
        exit_status = sigaddset(&sigs_to_handle, signals[sig]);
        if (0 > exit_status)
        {
            PRINT_DEBUG("signal_handler_start: sigaddset() failed\n");
            goto END;
        }
    }

    exit_status = pthread_sigmask(SIG_BLOCK, &sigs_to_handle, NULL);
    if (EXIT_SUCCESS != exit_status)
    {
        PRINT_DEBUG("signal_handler_start: pthread_sigmask() failed\n");
        goto END;
    }

    exit_status = pthread_create(
        &signal_handler_thread, NULL, init_sighandler_thread, &sigs_to_handle);

END:
    return exit_status;
}

static void *
init_sighandler_thread (void * sigmask)
{
    if (NULL == sigmask)
    {
        PRINT_DEBUG("signal_wait_thread(): Pointer arg is erroneously NULL.\n");
        goto END;
    }

    int      signum         = 0;
    size_t   msg_len        = 0;
    sigset_t sigs_to_handle = *((sigset_t *)sigmask);

    sigwait(&sigs_to_handle, &signum);
    switch (signum)
    {

            //      CUSTOM SIGNAL BEHAVIOR     //

        case SIGUSR1:
            // program exited normally
            msg_len = sizeof(SIGUSR1_MSG);
            write(STDOUT_FILENO, SIGUSR1_MSG, msg_len);
            break;
        case SIGINT:
            msg_len = sizeof(SIGINT_MSG);
            write(STDOUT_FILENO, SIGINT_MSG, msg_len);
            msg_len = sizeof(HOW_TO_QUIT);
            write(STDOUT_FILENO, HOW_TO_QUIT, msg_len);
            break;
        case SIGTERM:
            msg_len = sizeof(SIGTERM_MSG);
            write(STDOUT_FILENO, SIGTERM_MSG, msg_len);
            msg_len = sizeof(HOW_TO_QUIT);
            write(STDOUT_FILENO, HOW_TO_QUIT, msg_len);
            break;
        case SIGHUP:
            msg_len = sizeof(SIGHUP_MSG);
            write(STDOUT_FILENO, SIGHUP_MSG, msg_len);
            msg_len = sizeof(HOW_TO_QUIT);
            write(STDOUT_FILENO, HOW_TO_QUIT, msg_len);
            break;
        case SIGPIPE:
            msg_len = sizeof(SIGPIPE_MSG);
            write(STDOUT_FILENO, SIGPIPE_MSG, msg_len);
            msg_len = sizeof(HOW_TO_QUIT);
            write(STDOUT_FILENO, HOW_TO_QUIT, msg_len);
            break;
        case SIGQUIT:
            msg_len = sizeof(SIGQUIT_MSG);
            write(STDOUT_FILENO, SIGQUIT_MSG, msg_len);
            msg_len = sizeof(HOW_TO_QUIT);
            write(STDOUT_FILENO, HOW_TO_QUIT, msg_len);
            break;
        default:
            PRINT_DEBUG(
                "Signal handler caught signal %d but no alternative "
                "behavior is defined.\n",
                signum);
            sigmask = NULL;
            goto END;
    }

END:
    return sigmask;
}

int
signal_handler_terminate (void)
{
    int exit_status = pthread_kill(signal_handler_thread, SIGUSR1);
    if (EXIT_SUCCESS != exit_status)
    {
        PRINT_DEBUG("Failed to kill signal handler threa\n");
    }

    exit_status = pthread_join(signal_handler_thread, NULL);
    return exit_status;
}

/*** end of file ***/