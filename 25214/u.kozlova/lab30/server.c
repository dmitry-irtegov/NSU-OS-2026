#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main(void) {
    const char *sock_path = "./socket";
    const size_t buf_size = 1024;
    
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    if (unlink(sock_path) == -1 && errno != ENOENT) {
        perror("unlink");
        close(sockfd);
        return 1;
    }

    struct sockaddr_un sa;
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, sock_path, sizeof(sa.sun_path) - 1);

    if (bind(sockfd, (struct sockaddr *)&sa, sizeof(sa)) == -1) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    if (listen(sockfd, 1) == -1) {
        perror("listen");
        close(sockfd);
        unlink(sock_path);
        return 1;
    }

    int connfd = accept(sockfd, NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        close(sockfd);
        unlink(sock_path);
        return 1;
    }

    unsigned char buf[buf_size];
    while (1) {
        ssize_t n = read(connfd, buf, sizeof(buf));
        if (n > 0) {
            for (ssize_t i = 0; i < n; i++) {
                buf[i] = toupper(buf[i]);
            }
            ssize_t total = 0;
            while (total < n) {
                ssize_t w = write(STDOUT_FILENO, buf + total, n - total);
                if (w == -1) {
                    if (errno == EINTR) {
                        continue;
                    }
                    perror("write");
                    close(connfd);
                    close(sockfd);
                    unlink(sock_path);
                    return 1;
                }
                total += w;
            }
        } else if (n == 0) {
            break;
        } else {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            close(connfd);
            close(sockfd);
            unlink(sock_path);
            return 1;
        }
    }

    close(connfd);
    close(sockfd);
    unlink(sock_path);
    return 0;
}
