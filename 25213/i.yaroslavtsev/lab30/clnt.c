#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <stdlib.h>
#include <string.h>

const char *sock_path = "/tmp/socket";

int main () {
    int conn_fd;
    struct sockaddr_un addr;

    if ((conn_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, sock_path, sizeof(addr.sun_path)-1);

    if ((connect(conn_fd, (struct sockaddr*)&addr, sizeof(addr))) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    ssize_t rd;
    char buffer[BUFSIZ];
    while ((rd = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0) {
        if (write(conn_fd, buffer, rd) != rd) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    if (rd == -1) {
        perror("read");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
