#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#define BUFSIZE 4096

int main() {
    char* socket_name = "./my_socket";
    struct sockaddr_un serv_addr;
    int sockfd;
    if ((sockfd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("Failed to create a socket");
        return 1;
    }
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sun_family = AF_UNIX;
    strcpy(serv_addr.sun_path, socket_name);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Connect error");
        return 1;
    }
    char buff[BUFSIZE];
    ssize_t byte_count;
    while ((byte_count = read(STDIN_FILENO, buff, sizeof(buff))) > 0) {
        if (write(sockfd, buff, byte_count) == -1) {
            perror("Write error");
            return 1;
        }
    }
    if (byte_count == -1) {
        perror("Read error");
        return 1;
    }
    return 0;
}
