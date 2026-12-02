#include <ctype.h>
#include <errno.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "./unix_socket"
#define BUF_SIZE 1024

int main(void) {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    
    if (server_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    unlink(SOCKET_PATH);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 1) == -1) {
        perror("listen failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("accept failed");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    char buf[BUF_SIZE];
    
    for (;;) {
        ssize_t bytes_read = read(client_fd, buf, sizeof(buf));
        if (bytes_read == 0) {
            break;
        }
        if (bytes_read == -1) {
            perror("read failed");
            break;
        }

        for (ssize_t i = 0; i < bytes_read; i++) {
            buf[i] = (char)toupper((unsigned char)buf[i]);
        }

        size_t total = 0;
        while (total < (size_t)bytes_read) {
        ssize_t n = write(STDOUT_FILENO, buf + total, bytes_read - total);
            if (n == -1) {
                perror("write failed");
                break;
            }
            total += (size_t)n;
        }
    }

    close(client_fd);
    close(server_fd);
    unlink(SOCKET_PATH);

    return EXIT_SUCCESS;
}
