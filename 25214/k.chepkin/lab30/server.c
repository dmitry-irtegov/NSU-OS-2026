#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

#define SOCK_PATH "server.sock"

unsigned char* to_uppercase(unsigned char *array, int length) {
    for (int i = 0; i < length; i++) {
        array[i] = toupper(array[i]);
    }
    return array;
}

int main() {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) - 1);

    int ret = 0;

    ret = unlink(SOCK_PATH);
    if (ret == -1 && errno != ENOENT) {
        perror("Unlink 1 failed");
        close(server_fd);
        exit(1);
    }

    ret = bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    if (ret == -1) {
        perror("Binding failed");
        close(server_fd);
        exit(1);
    }



    ret = listen(server_fd, 1);
    if (ret == -1) {
        perror("Listen failed");
        close(server_fd);
        exit(1);
    }



    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("Accept failed");
        close(server_fd);
        exit(1);
    }
    unsigned char buffer[100] = {0};
    ssize_t bytes_obtained = 0;
    while (1) {
        bytes_obtained = read(client_fd, buffer, sizeof(buffer));
        if (bytes_obtained == -1) {
            perror("Read failed");
            close(server_fd);
            close(client_fd);
            exit(1);
        }
        else if (bytes_obtained == 0) {
            break;
        }
        size_t printed = fwrite(to_uppercase(buffer, bytes_obtained), 1, bytes_obtained, stdout);
        if (printed != (size_t)bytes_obtained) {
            perror("Fwrite failed");
            close(server_fd);
            close(client_fd);
            exit(1);
        }
    }
    


    close(server_fd);
    close(client_fd);
    ret = unlink(SOCK_PATH);
    if (ret == -1) {
        perror("Unlink 2 failed");
        exit(1);
    }
    exit(0);
}