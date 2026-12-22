#define _POSIX_C_SOURCE 200809L

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [text]\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *text = argc == 2 ? argv[1] : "Hello, Unix Pipes!\n";

    /* Report EPIPE and still call pclose if tr exits before reading. */
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }
    FILE *channel = popen("LC_ALL=C tr '[:lower:]' '[:upper:]'", "w");
    if (channel == NULL) {
        perror("popen");
        return EXIT_FAILURE;
    }

    int result = EXIT_SUCCESS;
    if (fputs(text, channel) == EOF || fflush(channel) == EOF) {
        perror("write to pipe");
        result = EXIT_FAILURE;
    }

    int status = pclose(channel);
    if (status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }
    if (WIFSIGNALED(status)) {
        fprintf(stderr, "tr terminated by signal %d\n", WTERMSIG(status));
        return EXIT_FAILURE;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
        fprintf(stderr, "tr exited with status %d\n", WEXITSTATUS(status));
        return EXIT_FAILURE;
    }
    return result;
}
