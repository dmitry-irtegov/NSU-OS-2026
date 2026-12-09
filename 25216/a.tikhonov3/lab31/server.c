
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/select.h>

#define SOCKET_PATH "/tmp/my_socket"
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_un addr;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    fd_set read_fds;
    int max_fd;

    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    unlink(SOCKET_PATH);

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    if (bind(server_fd, (struct sockaddr *)&addr,
             sizeof(addr)) == -1) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) == -1) {
        perror("listen");
        close(server_fd);
        unlink(SOCKET_PATH);
        exit(EXIT_FAILURE);
    }

    printf("Сервер: ожидание подключения...\n");

    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(server_fd, &read_fds);

        max_fd = server_fd;
        
        static int clients[FD_SETSIZE] = {0};

        for (int i = 0; i < FD_SETSIZE; i++) {
            if (clients[i] > 0) {
                FD_SET(clients[i], &read_fds);

                if (clients[i] > max_fd) {
                    max_fd = clients[i];
                }
            }
        }

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            break;
        }

        if (FD_ISSET(server_fd, &read_fds)) {
            client_fd = accept(server_fd, NULL, NULL);

            if (client_fd == -1) {
                perror("accept");
                continue;
            }

            int added = 0;

            for (int i = 0; i < FD_SETSIZE; i++) {
                if (clients[i] == 0) {
                    clients[i] = client_fd;
                    added = 1;
                    break;
                }
            }

            if (!added) {
                printf("Сервер: достигнуто максимальное количество клиентов.\n");
                close(client_fd);
            } else {
                printf("Сервер: клиент подключен.\n");
            }
        }

        for (int i = 0; i < FD_SETSIZE; i++) {
            if (clients[i] > 0 &&
                FD_ISSET(clients[i], &read_fds)) {

                bytes_read = read(clients[i], buffer, sizeof(buffer));

                if (bytes_read > 0) {
                    for (ssize_t j = 0; j < bytes_read; j++) {
                        buffer[j] = (char)toupper((unsigned char)buffer[j]);
                    }
                    fwrite(buffer, 1, bytes_read, stdout);
                    fflush(stdout);
                }
                else {
                    if (bytes_read == -1) {
                        perror("read");
                    }

                    printf("\nСервер: клиент отключен.\n");

                    close(clients[i]);
                    clients[i] = 0;
                }
            }
        }
    }

    for (int i = 0; i < FD_SETSIZE; i++) {
        if (clients[i] > 0) {
            close(clients[i]);
        }
    }

    close(server_fd);
    unlink(SOCKET_PATH);

    return 0;
}
