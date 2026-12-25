#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <string.h>

int main() {
    const char *sock_name = "egor.socket";
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_un un;
    memset(&un, 0, sizeof(un));
    un.sun_family = AF_UNIX;
    strncpy(un.sun_path, sock_name, sizeof(un.sun_path) - 1);

    unlink(sock_name);

    if (bind(sock, (struct sockaddr *)&un, sizeof(un)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 1) == -1) {
        perror("listen");
        unlink(sock_name);
        exit(1);
    }

    int client = accept(sock, NULL, NULL);
    if (client == -1) {
        perror("accept");
        unlink(sock_name);
        exit(1);
    }

    ssize_t count;
    char buff[BUFSIZ];

    while ((count = recv(client, buff, sizeof(buff), 0)) > 0) {
        for (int i = 0; i < count; i++) {
            buff[i] = toupper((unsigned char)buff[i]);
        }

        ssize_t written = 0;
        while (written < count) {
            ssize_t n = write(STDOUT_FILENO, buff + written, count - written);
            if (n == -1) {
                perror("write");
                exit(1);
            }
            if (n == 0) {
                fprintf(stderr, "write: nothing was written\n");
                exit(1);
            }
            written += n;
        }
    }

    if (count == -1) {
        perror("recv");
        exit(1);
    }

    unlink(sock_name);

    return 0;
}
