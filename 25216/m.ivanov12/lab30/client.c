#include "address.h"

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int send_text(int server) {
    char buffer[BUFSIZ];

    for (;;) {
        ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));
        if (count == 0) {
            return EXIT_SUCCESS;
        }
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            return EXIT_FAILURE;
        }

        ssize_t sent = 0;
        while (sent < count) {
            ssize_t n = write(server, buffer + sent, (size_t) (count - sent));
            if (n == -1) {
                if (errno == EINTR) {
                    continue;
                }
                perror("write");
                return EXIT_FAILURE;
            }
            sent += n;
        }
    }
}

int main(void) {
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    int result = EXIT_FAILURE;
    if (connect(server, (const struct sockaddr *) &address, sizeof(address)) == -1) {
        perror("connect");
    } else {
        result = send_text(server);
    }

    if (close(server) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return result;
}
