#define _POSIX_C_SOURCE 200809L
#include "lab30.h"

#include <ctype.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

static void stop_server(int signal_number)
{
    unlink(server_address.sun_path);
    _exit(128 + signal_number);
}

static int prepare_signals(struct sigaction *stop, sigset_t *old_mask)
{
    const int stop_signals[] = {SIGHUP, SIGINT, SIGQUIT, SIGTERM};
    const size_t count = sizeof stop_signals / sizeof stop_signals[0];

    stop->sa_handler = stop_server;
    sigemptyset(&stop->sa_mask);
    for (size_t i = 0; i < count; ++i) {
        sigaddset(&stop->sa_mask, stop_signals[i]);
    }

    /* A stop handler may remove the path only after a successful bind. */
    if (sigprocmask(SIG_BLOCK, &stop->sa_mask, old_mask) == -1) {
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        if (sigaction(stop_signals[i], stop, NULL) == -1) {
            return -1;
        }
    }
    return signal(SIGPIPE, SIG_IGN) == SIG_ERR ? -1 : 0;
}

static int serve_client(int listener)
{
    if (listen(listener, 1) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    int connection = accept(listener, NULL, NULL);
    if (connection == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }
    close(listener);

    unsigned char buffer[BUFFER_SIZE];
    ssize_t count;
    while ((count = read_chunk(connection, buffer, sizeof buffer)) > 0) {
        for (ssize_t i = 0; i < count; ++i) {
            buffer[i] = (unsigned char)toupper(buffer[i]);
        }
        if (write_all(STDOUT_FILENO, buffer, (size_t)count) == -1) {
            perror("write to stdout");
            return EXIT_FAILURE;
        }
    }
    if (count == -1) {
        perror("read from socket");
        return EXIT_FAILURE;
    }

    close(connection);
    return EXIT_SUCCESS;
}

int main(void)
{
    struct sigaction stop = {0};
    sigset_t old_mask;

    if (prepare_signals(&stop, &old_mask) == -1) {
        perror("signal setup");
        return EXIT_FAILURE;
    }

    int listener = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listener == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    if (bind(listener, (const struct sockaddr *)&server_address,
             sizeof server_address) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    int result = EXIT_FAILURE;
    if (sigprocmask(SIG_SETMASK, &old_mask, NULL) == -1) {
        perror("sigprocmask");
    } else {
        result = serve_client(listener);
    }

    /* Let only the normal exit path remove the socket from here on. */
    if (sigprocmask(SIG_BLOCK, &stop.sa_mask, NULL) == -1) {
        perror("sigprocmask");
        result = EXIT_FAILURE;
    }
    if (unlink(server_address.sun_path) == -1) {
        perror("unlink");
        result = EXIT_FAILURE;
    }
    return result;
}
