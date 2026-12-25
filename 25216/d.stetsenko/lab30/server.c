#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCK_PATH "/tmp/lab30.sock"

int main(void)
{
    int srv, cli;
    struct sockaddr_un addr;
    char buf[1024];
    ssize_t n;

    srv = socket(AF_UNIX, SOCK_STREAM, 0);
    if (srv == -1) { perror("socket"); return 1; }

    unlink(SOCK_PATH);

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) - 1);

    if (bind(srv, (struct sockaddr *)&addr, sizeof(addr)) == -1) { perror("bind"); close(srv); return 1; }
    if (listen(srv, 1) == -1) { perror("listen"); close(srv); return 1; }

    printf("Server: listening on %s\n", SOCK_PATH);
    fflush(stdout);

    cli = accept(srv, NULL, NULL);
    if (cli == -1) { perror("accept"); close(srv); return 1; }

    while ((n = read(cli, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            putchar(toupper((unsigned char)buf[i]));
        }
    }
    fflush(stdout);

    close(cli);
    close(srv);
    unlink(SOCK_PATH);
    return 0;
}

