#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/lab30_unix.sock"
#define BUF_SIZE 256

int main(void) {
    int listen_fd, conn_fd;
    struct sockaddr_un addr;
    char buf[BUF_SIZE];
    ssize_t n;

    listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (unlink(SOCKET_PATH) == -1 && errno != ENOENT) {
        perror("unlink");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        close(listen_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    conn_fd = accept(listen_fd, NULL, NULL);
    if (conn_fd == -1) {
        perror("accept");
        close(listen_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    while ((n = read(conn_fd, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            buf[i] = (char)toupper((unsigned char)buf[i]);
        }

        if (write(STDOUT_FILENO, buf, (size_t)n) == -1) {
            perror("write to stdout");
            break;
        }
    }

    if (n == -1) {
        perror("read");
    }

    close(conn_fd);
    close(listen_fd);
    unlink(SOCKET_PATH);

    return 0;
}