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
        exit(EXIT_FAILURE);
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    char buf[BUF_SIZE];
    for(;;) {
        ssize_t bytes_read = read(STDIN_FILENO, buf, sizeof(buf));
        if (bytes_read == 0) {
            break;
        }

        if (bytes_read == -1) {
            perror("read from stdin failed");
            break;
        }

        size_t total = 0;
        while (total < (size_t)bytes_read) {
            ssize_t n = write(sock_fd, buf + total, bytes_read - total);
            if (n == -1) {
                perror("write to socket failed");
                close(sock_fd);
                exit(EXIT_FAILURE);
            }
            total += (size_t)n;
        }
    }

    close(sock_fd);
    return EXIT_SUCCESS;
}
