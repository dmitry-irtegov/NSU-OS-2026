#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_NAME "61f2529360aec54f.socket"
#define BUF_SIZE 256

int main() {
    struct sockaddr_un sock_un;
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&sock_un, 0, sizeof(sock_un));
    sock_un.sun_family = AF_UNIX;
    strncpy(sock_un.sun_path, SOCKET_NAME, sizeof(sock_un.sun_path) - 1);

    if (unlink(SOCKET_NAME) == -1) {
        if (errno != ENOENT) {
            perror("unlink");
            exit(EXIT_FAILURE);
        }
    }
    if (bind(sock, (const struct sockaddr*)&sock_un, sizeof(sock_un)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 1) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    int client = accept(sock, NULL, NULL);
    if (client == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    } else {
        printf("new connection\n");
    }

    unsigned char buf[BUF_SIZE];

    for (;;) {
        ssize_t b = read(client, buf, sizeof(buf));
        if (b > 0) {
            for (ssize_t i = 0; i < b; i++) {
                buf[i] = toupper(buf[i]);
            }
            if (fwrite(buf, 1, (size_t)b, stdout) < (size_t)b) {
                perror("fwrite");
                exit(EXIT_FAILURE);
            }
        } else if (b == 0) {
            printf("connection closed\n");
            break;
        } else if (errno == EINTR) {
            continue;
        } else {
            perror("read");
            exit(EXIT_FAILURE);
        }
    }

    close(client);
    close(sock);

    if (unlink(SOCKET_NAME) == -1) {
        perror("unlink on exit");
        exit(EXIT_FAILURE);
    }
    return 0;
}
