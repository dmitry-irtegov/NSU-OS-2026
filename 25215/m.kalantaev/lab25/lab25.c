#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int print_uppercase(int read_end)
{
    unsigned char buffer[256];
    ssize_t count;

    while ((count = read(read_end, buffer, sizeof buffer)) != 0) {
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            return EXIT_FAILURE;
        }

        for (ssize_t i = 0; i < count; ++i) {
            if (putchar(toupper(buffer[i])) == EOF) {
                perror("putchar");
                return EXIT_FAILURE;
            }
        }
    }
    if (fflush(stdout) == EOF) {
        perror("fflush");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int main(void)
{
    const char message[] = "HeLLo, woRLd! 25\n";
    const size_t length = sizeof message - 1;
    int ends[2];
    int status;
    ssize_t written;

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }
    if (pipe(ends) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (child == 0) {
        if (close(ends[1]) == -1) {
            perror("close pipe write end in child");
            _exit(EXIT_FAILURE);
        }
        _exit(print_uppercase(ends[0]));
    }

    if (close(ends[0]) == -1) {
        perror("close pipe read end in parent");
        return EXIT_FAILURE;
    }
    do {
        written = write(ends[1], message, length);
    } while (written == -1 && errno == EINTR);
    if (written == -1) {
        perror("write");
    } else if ((size_t)written != length) {
        fprintf(stderr, "Incomplete pipe write\n");
    }

    if (close(ends[1]) == -1) {
        perror("close pipe write end in parent");
        return EXIT_FAILURE;
    }
    while (waitpid(child, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return EXIT_FAILURE;
        }
    }

    if (written == (ssize_t)length && WIFEXITED(status) &&
        WEXITSTATUS(status) == EXIT_SUCCESS) {
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
