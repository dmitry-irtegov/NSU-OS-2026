#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCK_PATH "server.sock"


int main() {
    int socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) - 1);

    int ret = connect(socket_fd, (struct sockaddr *)&addr, sizeof(addr));
    if (ret == -1) {
        perror("Connection failed");
        close(socket_fd);
        exit(1);
    }

    const char* message = "Hello World!";
    ssize_t bytes_written = 0;
    const char* offset = message;
    size_t bytes_to_write = strlen(message);
    do {
        bytes_written = write(socket_fd, offset, bytes_to_write);
        if (bytes_written == -1) {
            perror("Write failed");
            close(socket_fd);
            exit(1);
        }
        bytes_to_write -= bytes_written;
        offset += bytes_written;
    } while (bytes_written != 0 && bytes_to_write > 0);

    close(socket_fd);
    exit(0);
}