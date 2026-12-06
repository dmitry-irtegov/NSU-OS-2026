#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <poll.h>
#include <signal.h>
#include <ctype.h>
#include <string.h>
#define BUFSIZE 4096

char* socket_name = "./my_socket";

void signal_reaction(int sig) {
    unlink(socket_name);
    _exit(0);
}

int main() {
    struct sockaddr_un serv_addr;
    int sockfd;
    if ((sockfd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("Failed to create a socket");
        return 1;
    }
    unlink(socket_name);
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sun_family = AF_UNIX;
    strcpy(serv_addr.sun_path, socket_name);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Bind error");
        return 1;
    }
    signal(SIGINT, signal_reaction);
    if (listen(sockfd, 50) == -1) {
        perror("Listen error");
        unlink(socket_name);
        return 1;
    }
    struct pollfd fds[1000];
    nfds_t nfds = 1;
    fds[0].fd = sockfd;
    fds[0].events = POLLIN;
    fds[0].revents = 0;
    for ( ; ; ) {
        if (poll(fds, nfds, -1) == -1) {
            perror("Poll error");
            unlink(socket_name);
            return 1;
        }
        for (nfds_t i = 0; i < nfds; i++) {
            if (fds[i].revents == 0) {
                continue;
            }
            if (fds[i].fd == sockfd && (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL))) {
                unlink(socket_name);
                return 1;
            }
            if (fds[i].revents & POLLIN) {
                if (fds[i].fd == sockfd) {
                    int clientfd;
                    if ((clientfd = accept(sockfd, NULL, NULL)) == -1) {
                        perror("Accept error");
                        continue;
                    }
                    if (nfds == 1000) {
                        close(clientfd);
                        continue;
                    }
                    fds[nfds].fd = clientfd;
                    fds[nfds].events = POLLIN;
                    fds[nfds++].revents = 0;
                }
                else {
                    char buff[BUFSIZE];
                    ssize_t byte_count = read(fds[i].fd, buff, sizeof(buff));
                    if (byte_count <= 0) {
                        if (byte_count == -1) {
                            perror("Read error");
                        }
                        close(fds[i].fd);
                        fds[i] = fds[nfds - 1];
                        nfds--;
                        i--;
                        continue;
                    }
                    for (ssize_t j = 0; j < byte_count; j++) {
                        buff[j] = (char)toupper((unsigned char)buff[j]);
                    }
                    if (write(STDOUT_FILENO, buff, byte_count) == -1) {
                        perror("Write error");
                        continue;
                    }
                }
            }
            else if (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
                if (fds[i].revents & (POLLERR | POLLHUP)) {
                    close(fds[i].fd);
                }
                fds[i] = fds[nfds - 1];
                nfds--;
                i--;
                continue;
            }
        }
    }
}
