#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "user_input.h"
#include "users.h"

#define PORT_LOWER_LIMIT 1023
/**
 * @brief Prints the "usage" text if command line arguments are invalid.
 */
static void print_usage(void);

int
parse_args (int argc, char * argv[], fts_params_t * params)
{
    int exit_status = EXIT_FAILURE;

    if ((ARG_COUNT * 2) + 1 != argc)
    {
        printf("\nInvalid number of arguments.\n\n");
        print_usage();
        goto END;
    }

    printf("\n");
    uint16_t user_port = 0;

    bool args_valid = true;
    for (size_t opt_idx = 0; opt_idx < ARG_COUNT; opt_idx++)
    {
        int option = getopt(argc, argv, "t:d:p:");
        switch (option)
        {
            case 't':
                params->timeout = atoi(optarg);
                break;
            case 'd':
                strncpy(params->root_directory, optarg, PATH_MAX);
                break;
            case 'p':
                user_port = atoi(optarg);
                if (PORT_LOWER_LIMIT > user_port)
                {
                    printf("Port not in range: %u\n", user_port);
                }
                params->port = user_port;
                break;
            case ':':
                printf("Missing argument for -%c. Aborting.\n\n", option);
                args_valid = false;
                break;
            case '?':
                printf("Unkown argument: %s\n\n", optarg);
                args_valid = false;
        }
    }

    if (false == args_valid)
    {
        print_usage();
    }
    else
    {
        exit_status = EXIT_SUCCESS;
    }

END:
    return exit_status;
}

void
cli_loop ()
{
    char   inbuf[100];
    char   exmsg[]   = "exit\0";
    size_t max_input = sizeof(exmsg);
    int    cmp       = 0;
    for (;;)
    {
        fgets(inbuf, max_input - 1, stdin);
        cmp = strncmp(inbuf, exmsg, max_input);
        fflush(stdout);
        if (0 == cmp)
        {
            break;
        }
    }
}

void
print_usage ()
{
    printf("\n\n   Usage: capstone -t seconds -d directory -p port\n\n\n");
}