#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int write_all(int fd, const unsigned char *data, size_t length)
{
    while (length > 0) {
        ssize_t written = write(fd, data, length);
        if (written == -1) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (written == 0) {
            errno = EIO;
            return -1;
        }
        data += written;
        length -= (size_t)written;
    }
    return 0;
}

static int print_uppercase(int input)
{
    unsigned char buffer[4096];

    for (;;) {
        ssize_t count = read(input, buffer, sizeof buffer);
        if (count == 0) {
            return EXIT_SUCCESS;
        }
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read from pipe");
            return EXIT_FAILURE;
        }

        for (ssize_t i = 0; i < count; ++i) {
            buffer[i] = (unsigned char)toupper(buffer[i]);
        }
        if (write_all(STDOUT_FILENO, buffer, (size_t)count) == -1) {
            perror("write to stdout");
            return EXIT_FAILURE;
        }
    }
}

static int wait_for_child(pid_t child, const char *name)
{
    int status;
    pid_t result;

    do {
        result = waitpid(child, &status, 0);
    } while (result == -1 && errno == EINTR);

    if (result == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }
    if (WIFSIGNALED(status)) {
        fprintf(stderr, "%s terminated by signal %d\n", name, WTERMSIG(status));
        return EXIT_FAILURE;
    }
    return WIFEXITED(status) && WEXITSTATUS(status) == 0
        ? EXIT_SUCCESS : EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [text]\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *text = argc == 2 ? argv[1] : "Hello, Unix Pipes!\n";

    int channel[2];
    if (pipe(channel) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t reader = fork();
    if (reader == -1) {
        perror("fork reader");
        close(channel[0]);
        close(channel[1]);
        return EXIT_FAILURE;
    }
    if (reader == 0) {
        close(channel[1]);
        int result = print_uppercase(channel[0]);
        close(channel[0]);
        _exit(result);
    }

    pid_t writer = fork();
    if (writer == 0) {
        close(channel[0]);
        int result = write_all(channel[1], (const unsigned char *)text, strlen(text));
        if (result == -1) {
            perror("write to pipe");
        }
        close(channel[1]);
        _exit(result == 0 ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    if (writer == -1) {
        perror("fork writer");
    }
    /* Close the parent's write end so the reader can receive EOF. */
    close(channel[0]);
    close(channel[1]);

    int reader_result = wait_for_child(reader, "reader");
    if (writer == -1) {
        return EXIT_FAILURE;
    }
    int writer_result = wait_for_child(writer, "writer");
    return reader_result == EXIT_SUCCESS && writer_result == EXIT_SUCCESS
        ? EXIT_SUCCESS : EXIT_FAILURE;
}
