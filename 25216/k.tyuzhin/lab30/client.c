#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>

#define SOCKET_PATH "/tmp/uppercase_socket"
#define BUF_SIZE 1024

int main() {
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(fd);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t n;

    while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
        ssize_t total = 0;

        while (total < n) {
            ssize_t w = write(fd, buf + total, n - total);

            if (w <= 0) {
                if (w == -1)
                    perror("write");

                close(fd);
                return 1;
            }

            total += w;
        }
    }

    if (n == -1) {
        perror("read");
        close(fd);
        return 1;
    }

    close(fd);

    return 0;
}