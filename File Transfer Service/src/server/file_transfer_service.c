#include <stdio.h>
#include <stdlib.h>

#include "file_transfer_service.h"
#include "filesystem.h"
#include "protocol.h"
#include "server.h"
#include "session_manager.h"
#include "users.h"

static server_t * io_handler = NULL;

int
file_transfer_service_start (fts_params_t paramters)
{
    int exit_status = EXIT_SUCCESS;
    printf("\n[*] -- Starting File Transfer Service...\n\n");

    exit_status = filesystem_init(paramters.root_directory);
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- Failed to initialize filesystem.\n");
        goto END;
    }

    printf(" *  File system initialized.\n");
    exit_status = user_database_init();
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- Failed to initialize user database.\n");
        goto END;
    }

    printf(" *  User database initialized.\n");
    exit_status = session_manager_start(paramters.timeout);
    if (EXIT_SUCCESS != exit_status)
    {
        printf("\n[!] -- Failed to start session manager.\n\n");
        goto END;
    }

    printf(" *  Session manager started.\n");
    exit_status = server_create(&io_handler, paramters.port);
    if (EXIT_SUCCESS != exit_status)
    {
        printf(" *  Failed to initialize and bind server.\n\n");
        goto END;
    }

    printf(" *  Server initialized. Ready to listen on port %hu\n",
           paramters.port);

    exit_status = server_start(io_handler);
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- Failed to start server.\n\n");
        goto END;
    }

    printf("[*] -- File Transfer Service started successfully.\n\n");
    perm_code_t root_perm = user_create("admin", "password", PERM_ADMIN);
    if (PERM_INVALID == root_perm)
    {
        printf("\n[!] -- Failed to create default user.\n\n");
        exit_status = EXIT_FAILURE;
        goto END;
    }

END:
    return exit_status;
}

int
file_transfer_service_stop (void)
{
    server_shutdown(&io_handler);

    user_database_shutdown();

    session_manager_shutdown();

    int exit_status = EXIT_SUCCESS;
    return exit_status;
}
