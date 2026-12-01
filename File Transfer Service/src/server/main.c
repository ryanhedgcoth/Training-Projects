#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "file_transfer_service.h"
#include "signal_handler.h"
#include "user_input.h"

#define MIN_ARGS

int
main (int argc, char * argv[])
{
    int          exit_status    = EXIT_FAILURE;
    fts_params_t fts_parameters = { 0 };

    exit_status = signal_handler_init();
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- Signal handler failed to start.\n\n");
        goto END;
    }

    exit_status = parse_args(argc, argv, &fts_parameters);
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- Invalid args.\n\n");
        goto END;
    }

    exit_status = file_transfer_service_start(fts_parameters);
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- File Transfer Service failed to start.\n\n");
        goto END;
    }

    cli_loop();
    exit_status = file_transfer_service_stop();
    if (EXIT_SUCCESS != exit_status)
    {
        printf("[!] -- File Transfer Service failed to stop correctly.\n\n");
        goto END;
    }

END:
    signal_handler_terminate();
    return exit_status;
}