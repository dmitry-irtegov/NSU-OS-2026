#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/lab30_unix.sock"
#define BUF_SIZE 256

ssize_t write_all(int fd, const char *buf, size_t len) {
    size_t total = 0;
    while (total < len) {
        ssize_t written = write(fd, buf + total, len - total);
        if (written <= 0) {
            return -1;
        }
        total += (size_t)written;
    }
    return (ssize_t)total;
}

int main(void) {
    int sock_fd;
    struct sockaddr_un addr;
    const char *message = "Testing lowercase and UPPERCASE letters.\n";

    sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    if (write_all(sock_fd, message, strlen(message)) == -1) {
        perror("write");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    close(sock_fd);

    return 0;
}