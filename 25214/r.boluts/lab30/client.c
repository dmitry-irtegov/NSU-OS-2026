#include <stdio.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
const char* path = "./six-seven.sock";
const char* top_secret = "I'm using UNIX domain socket to send message!";
int main() {
    int socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_un sock;
    memset(&sock, 0, sizeof(sock));
    sock.sun_family = AF_UNIX;
    strcpy(sock.sun_path, path);
    if (connect(socket_fd, (struct sockaddr *) &sock, sizeof(sock)) == -1) {
        perror("connect");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }
    ssize_t total_written = 0;
    size_t message_len = strlen(top_secret);
    int write_error = 0;
    int wrote_not_full = 0;
    while (total_written < message_len) {
        ssize_t bites_written = write(socket_fd, top_secret + total_written, message_len - total_written);
        if (bites_written == -1) {
            if (errno == EINTR) {
                continue;
            }
            write_error = 1;
            break;
        }
        if (bites_written == 0) {
            wrote_not_full = 1;
            break;
        }
        total_written += bites_written;
    }
    if (write_error == 1) {
        perror("write_error");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }
    if (wrote_not_full == 1) {
        fprintf(stdout, "%s", "Wrote is not full!\n");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }
    close(socket_fd);
    return 0;
}