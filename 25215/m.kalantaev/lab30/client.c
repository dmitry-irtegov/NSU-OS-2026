#define _POSIX_C_SOURCE 200809L
#include "lab30.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    unsigned char buffer[BUFFER_SIZE];
    ssize_t count;

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    int connection = socket(AF_UNIX, SOCK_STREAM, 0);
    if (connection == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    if (connect(connection, (const struct sockaddr *)&server_address,
                sizeof server_address) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    while ((count = read_chunk(STDIN_FILENO, buffer, sizeof buffer)) > 0) {
        if (write_all(connection, buffer, (size_t)count) == -1) {
            perror("write to socket");
            return EXIT_FAILURE;
        }
    }
    if (count == -1) {
        perror("read from stdin");
        return EXIT_FAILURE;
    }

    close(connection);
    return EXIT_SUCCESS;
}
