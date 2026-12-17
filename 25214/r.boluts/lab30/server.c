#include <stdio.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <sys/un.h>
#define SOCKET_PATH "./six-seven.sock"
#define MAX_LEN 67
int main() {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_un sock;
    memset(&sock, 0, sizeof(sock));
    sock.sun_family = AF_UNIX;
    strcpy(sock.sun_path, SOCKET_PATH);
    if (bind(server_fd, (struct sockaddr*) &sock, sizeof(sock)) == -1) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 5) == -1) {
        perror("listen");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }
    int socket_fd = accept(server_fd, NULL, NULL);
    if (socket_fd == -1) {
        perror("accept");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }
    char buffer[MAX_LEN + 1];
    ssize_t total_readed = 0;
    int readed_error = 0;
    while (total_readed < MAX_LEN) {
        ssize_t readed = read(socket_fd, buffer + total_readed, MAX_LEN - total_readed);
        if (readed == -1) {
            if (errno == EINTR) {
                continue;
            }
            readed_error = 1;
            break;
        }
        if (readed == 0) {
            break;
        }
        total_readed += readed;
    }
    if (readed_error == 1) {
        perror("read");
        close(socket_fd);
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }
    buffer[total_readed] = '\0';
    char* ptr = buffer;
    while (*ptr != '\0') {
        *ptr = (unsigned char) toupper((unsigned char) *ptr);
        ptr++;
    }
    printf("%s\n", buffer);
    close(socket_fd);
    close(server_fd);
    unlink(SOCKET_PATH);
    return 0;
}