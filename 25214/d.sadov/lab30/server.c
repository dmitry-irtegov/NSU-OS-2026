#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "./unix_socket"
#define BUF_SIZE 1024

int main(void) {
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal failed");
        return EXIT_FAILURE;
    }

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (unlink(SOCKET_PATH) == -1 && errno != ENOENT) {
        perror("unlink failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    if (listen(server_fd, 1) == -1) {
        perror("listen failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        return EXIT_FAILURE;
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("accept failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        return EXIT_FAILURE;
    }

    int status = EXIT_SUCCESS;
    char buf[BUF_SIZE];

    while (status == EXIT_SUCCESS) {
        ssize_t bytes_read = read(client_fd, buf, sizeof(buf));
        if (bytes_read == 0) {
            break;
        }
        if (bytes_read == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read failed");
            status = EXIT_FAILURE;
            break;
        }

        for (ssize_t i = 0; i < bytes_read; i++) {
            buf[i] = (char)toupper((unsigned char)buf[i]);
        }

        size_t to_write = (size_t)bytes_read;
        size_t total = 0;
        while (total < to_write) {
            ssize_t n = write(STDOUT_FILENO, buf + total, to_write - total);
            if (n == -1) {
                if (errno == EINTR) {
                    continue;
                }
                perror("write failed");
                status = EXIT_FAILURE;
                break;
            }
            total += (size_t)n;
        }
    }

    close(client_fd);
    close(server_fd);
    unlink(SOCKET_PATH);

    return status;
}
