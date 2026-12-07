#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "./unix_socket"
#define BUF_SIZE 1024

int main(void) {
    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect failed");
        close(sock_fd);
        return EXIT_FAILURE;
    }

    int status = EXIT_SUCCESS;
    char buf[BUF_SIZE];

    while (status == EXIT_SUCCESS) {
        ssize_t bytes_read = read(STDIN_FILENO, buf, sizeof(buf));
        if (bytes_read == 0) {
            break;
        }
        if (bytes_read == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read from stdin failed");
            status = EXIT_FAILURE;
            break;
        }

        size_t total = 0;
        while (total < (size_t)bytes_read) {
            ssize_t n = send(sock_fd, buf + total, (size_t)bytes_read - total, MSG_NOSIGNAL);
            if (n == -1) {
                if (errno == EINTR) {
                    continue;
                }
                perror("send to socket failed");
                status = EXIT_FAILURE;
                break;
            }
            total += (size_t)n;
        }
    }

    close(sock_fd);
    return status;
}
