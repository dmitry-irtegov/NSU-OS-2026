#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <errno.h>

typedef struct {
    off_t offset;
    off_t length;
} Line;

typedef struct {
    Line *lines;
    size_t size;
    size_t capacity;
} Table;

int add_line(Table *t, off_t offset, off_t length)
{
    if (t->size == t->capacity) {
        size_t capacity;

        if (t->capacity == 0)
            capacity = 16;
        else
            capacity = t->capacity * 2;

        Line *tmp = realloc(t->lines,capacity * sizeof(Line));

        if (tmp == NULL) {
            perror("realloc");
            return -1;
        }

        t->lines = tmp;
        t->capacity = capacity;
    }

    t->lines[t->size].offset = offset;
    t->lines[t->size].length = length;
    t->size++;

    return 0;
}

int build_table(int fd, Table *t)
{
    char buf[BUFSIZ];
    off_t start = 0;
    off_t pos = 0;

    while (1) {
        ssize_t n = read(fd, buf, sizeof(buf));

        if (n == -1) {
            perror("read");
            return -1;
        }

        if (n == 0)
            break;

        for (ssize_t i = 0; i < n; i++) {
            pos++;

            if (buf[i] == '\n') {
                if (add_line(t, start, pos - start) == -1)
                    return -1;

                start = pos;
            }
        }
    }

    if (pos > start) {
        if (add_line(t, start, pos - start) == -1)
            return -1;
    }

    return 0;
}

int print_line(int fd, Line line)
{
    if (lseek(fd, line.offset, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }

    char buf[BUFSIZ];

    while (line.length > 0) {
        size_t size;

        if (line.length > BUFSIZ)
            size = BUFSIZ;
        else
            size = (size_t)line.length;

        ssize_t n = read(fd, buf, size);

        if (n == -1) {
            if (errno == EINTR)
                continue;

            perror("read");
            return -1;
        }

        if (n == 0) {
            fprintf(stderr, "Unexpected end of file\n");
            return -1;
        }

        if (printf("%.*s", (int)n, buf) < 0) {
            perror("printf");
            return -1;
        }

        line.length = line.length - n;

        if (line.length == 0 && buf[n - 1] != '\n') {
            if (printf("\n") < 0) {
                perror("printf");
                return -1;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    Table t;
    t.lines = NULL;
    t.size = 0;
    t.capacity = 0;

    int result = 0;

    if (build_table(fd, &t) == -1) {
        result = 1;
    } else {
        long number;

        while (1) {
            printf("Enter line number (0 to exit): ");

            if (fflush(stdout) == EOF) {
                perror("fflush");
                result = 1;
                break;
            }

            if (scanf("%ld", &number) != 1)
                break;

            if (number == 0)
                break;

            if (number < 0 || (unsigned long)number > t.size) {
                printf("Invalid line number\n");
                continue;
            }

            if (print_line(fd, t.lines[number - 1]) == -1) {
                result = 1;
                break;
            }
        }
    }

    free(t.lines);

    if (close(fd) == -1) {
        perror("close");
        result = 1;
    }

    return result;
}