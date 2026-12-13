#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main(void) {
    const char *sock_path = "./socket";

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_un sa;
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, sock_path, sizeof(sa.sun_path) - 1);

    if (connect(sockfd, (struct sockaddr *)&sa, sizeof(sa)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    const char *msg = "Hello World\n";
    size_t len = strlen(msg);
    size_t total = 0;

    while (total < len) {
        ssize_t w = write(sockfd, msg + total, len - total);
        if (w == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("write");
            close(sockfd);
            return 1;
        }
        total += (size_t)w;
    }

    close(sockfd);
    return 0;
}
