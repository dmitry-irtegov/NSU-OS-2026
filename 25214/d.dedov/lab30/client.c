#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_NAME "61f2529360aec54f.socket"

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

    if (connect(sock, (const struct sockaddr*)&sock_un, sizeof sock_un) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char* str = "msg from client\n";

    char* ptr = str;
    ssize_t left = strlen(str);

    while (left > 0) {
        ssize_t n = write(sock, ptr, left);
        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("write");
            exit(EXIT_FAILURE);
        }
        ptr += n;
        left -= n;
    }

    close(sock);
    return 0;
}
