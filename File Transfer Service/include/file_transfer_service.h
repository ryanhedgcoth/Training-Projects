#ifndef FILE_TRANSFER_SERVICE_H
#define FILE_TRANSFER_SERVICE_H

#include <linux/limits.h>
#include <stdint.h>
#include <time.h>

/**
 * @brief Start the file transfer service.
 * @param port: Port for the server to listen on. i.e. 1024 < port < 65536.
 * @param fs_root: non-null string of the root directory for the file system.
 * @param timeout: Time in seconds for which a client session is valid.
 */
typedef struct fts_params_
{
    uint16_t port;
    char     root_directory[PATH_MAX];
    time_t   timeout;
} fts_params_t;

/**
 * @brief Start the file transfer service.
 * @param params: fts_params_t parameters.
 * @return EXIT_SUCCESS
 *         EXIT_FAILURE
 */
int file_transfer_service_start(fts_params_t params);

/**
 * @brief Stop file transfer service.
 * @return EXIT_SUCCESS
 *         EXIT_FAILURE
 */
int file_transfer_service_stop(void);

#endif

/*** end of file ***/