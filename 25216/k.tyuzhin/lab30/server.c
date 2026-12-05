#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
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

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(fd);
        return 1;
    }

    if (listen(fd, 1) == -1) {
        perror("listen");
        close(fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    int client = accept(fd, NULL, NULL);
    if (client == -1) {
        perror("accept");
        close(fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    close(fd);

    char buf[BUF_SIZE];
    ssize_t n;

    while ((n = read(client, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < n; i++)
            buf[i] = toupper((unsigned char)buf[i]);

        ssize_t total = 0;

        while (total < n) {
            ssize_t w = write(STDOUT_FILENO, buf + total, n - total);

            if (w <= 0) {
                if (w == -1)
                    perror("write");

                close(client);
                unlink(SOCKET_PATH);
                return 1;
            }

            total += w;
        }
    }

    if (n == -1) {
        perror("read");
        close(client);
        unlink(SOCKET_PATH);
        return 1;
    }

    close(client);

    if (unlink(SOCKET_PATH) == -1) {
        perror("unlink");
        return 1;
    }

    return 0;
}