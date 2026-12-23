#include "address.h"

#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int print_uppercase(FILE *stream) {
    int ch;

    while ((ch = fgetc(stream)) != EOF) {
        if (putchar(toupper(ch)) == EOF) {
            perror("putchar");
            return EXIT_FAILURE;
        }
    }

    if (ferror(stream)) {
        perror("fgetc");
        return EXIT_FAILURE;
    }

    if (fflush(stdout) == EOF) {
        perror("fflush");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

static int receive_text(int client) {
    FILE *stream = fdopen(client, "r");
    if (stream == NULL) {
        perror("fdopen");
        close(client);
        return EXIT_FAILURE;
    }

    int result = print_uppercase(stream);
    if (fclose(stream) == EOF) {
        perror("fclose");
        return EXIT_FAILURE;
    }

    return result;
}

int main(void) {
    (void) setlocale(LC_CTYPE, "");

    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    if (bind(server, (const struct sockaddr *) &address, sizeof(address)) == -1) {
        perror("bind");
        close(server);
        return EXIT_FAILURE;
    }

    int result = EXIT_FAILURE;
    if (listen(server, 1) == -1) {
        perror("listen");
    } else {
        int client = accept(server, NULL, NULL);
        if (client == -1) {
            perror("accept");
        } else {
            result = receive_text(client);
        }
    }

    close(server);
    if (unlink(address.sun_path) == -1) {
        perror("unlink");
        return EXIT_FAILURE;
    }

    return result;
}
