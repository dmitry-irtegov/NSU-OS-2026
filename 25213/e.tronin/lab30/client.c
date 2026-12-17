#include <stdlib.h>
#include <stdio.h>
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

    if (connect(sock, (struct sockaddr *)&un, sizeof(un)) == -1) {
        perror("connect");
        exit(1);
    }

    ssize_t count;
    char buff[BUFSIZ];

    while ((count = read(STDIN_FILENO, buff, sizeof(buff))) > 0) {
        ssize_t sent = 0;
        while (sent < count) {
            ssize_t n = send(sock, buff + sent, count - sent, 0);
            if (n == -1) {
                perror("send");
                exit(1);
            }
            if (n == 0) {
                fprintf(stderr, "send: nothing was sent\n");
                exit(1);
            }
            sent += n;
        }
    }

    if (count == -1) {
        perror("read");
        exit(1);
    }

    return 0;
}
