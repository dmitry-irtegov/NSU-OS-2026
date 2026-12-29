#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>

#define INITIAL_CAPACITY 100
#define READ_BUF_SIZE    4096

typedef struct {
    off_t offset;
    off_t length;
} line_t;

static volatile sig_atomic_t timeout_flag = 0;

static void handle_alarm(int sig) {
    (void)sig;
    timeout_flag = 1;
}

static int read_line_number(int *out_num) {
    char buf[64];
    ssize_t total = 0;
    ssize_t n;

    while (total < (ssize_t)sizeof(buf) - 1) {
        n = read(STDIN_FILENO, &buf[total], 1);

        if (n < 0) {
            if (errno == EINTR) return -2;
            return -3;
        }

        if (n == 0) break;

        if (buf[total] == '\n') {
            total++;
            break;
        }

        total++;
    }

    buf[total] = '\0';

    if (n == 0 && total == 0) return -1;

    char *end;
    long val = strtol(buf, &end, 10);

    if (end == buf) return 0;

    while (*end) {
        if (*end != ' ' && *end != '\t' && *end != '\n')
            return 0;
        end++;
    }

    *out_num = (int)val;
    return 1;
}

static void print_all_file(int fd, char *buf, size_t buf_size) {
    if (lseek(fd, 0, SEEK_SET) < 0) {
        perror("lseek");
        return;
    }

    ssize_t n;

    while ((n = read(fd, buf, buf_size)) > 0) {
        if (fwrite(buf, 1, (size_t)n, stdout) != (size_t)n) {
            perror("fwrite");
            return;
        }
    }

    if (n < 0) {
        perror("read");
    }

    fflush(stdout);
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    struct sigaction sa;
    sa.sa_handler = handle_alarm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        close(fd);
        return 1;
    }

    size_t capacity = INITIAL_CAPACITY;
    size_t line_count = 0;

    line_t *lines = malloc(capacity * sizeof *lines);

    if (!lines) {
        perror("malloc");
        close(fd);
        return 1;
    }

    off_t pos = 0, cur_start = 0, cur_len = 0;
    char buf[READ_BUF_SIZE];
    ssize_t n;

    while ((n = read(fd, buf, sizeof buf)) > 0) {
        for (ssize_t i = 0; i < n; ++i) {
            ++cur_len;
            ++pos;

            if (buf[i] == '\n') {
                if (line_count >= capacity) {
                    capacity *= 2;

                    line_t *tmp = realloc(lines, capacity * sizeof *lines);

                    if (!tmp) {
                        perror("realloc");
                        free(lines);
                        close(fd);
                        return 1;
                    }

                    lines = tmp;
                }

                lines[line_count].offset = cur_start;
                lines[line_count].length = cur_len;

                ++line_count;
                cur_start = pos;
                cur_len = 0;
            }
        }
    }

    if (n < 0) {
        perror("read");
        free(lines);
        close(fd);
        return 1;
    }

    if (cur_len > 0) {
        if (line_count >= capacity) {
            capacity *= 2;

            line_t *tmp = realloc(lines, capacity * sizeof *lines);

            if (!tmp) {
                perror("realloc");
                free(lines);
                close(fd);
                return 1;
            }

            lines = tmp;
        }

        lines[line_count].offset = cur_start;
        lines[line_count].length = cur_len;

        ++line_count;
    }

    printf("\n+----------+------------------+------------------+\n");
    printf("| Line #   | Offset (bytes)   | Length (bytes)   |\n");
    printf("+----------+------------------+------------------+\n");

    for (size_t i = 0; i < line_count; ++i) {
        printf("| %8zu | %16lld | %16lld |\n",
               i + 1,
               (long long)lines[i].offset,
               (long long)lines[i].length);
    }

    printf("+----------+------------------+------------------+\n");
    printf("Total lines: %zu\n\n", line_count);
    fflush(stdout);

    printf("You have 5 seconds to enter the first line number.\n"
           "If you do not enter it in time, the full file will be printed and the program will exit.\n\n");
    fflush(stdout);

    int line_index = 0;
    int first_input = 1;

    while (1) {
        printf("Enter line number (0 to exit): ");
        fflush(stdout);

        if (first_input) {
            timeout_flag = 0;
            alarm(5);
        }

        int res = read_line_number(&line_index);

        if (first_input) {
            alarm(0);
            first_input = 0;
        }

        if (timeout_flag) {
            fprintf(stderr, "\nTimeout! Printing full file:\n");

            print_all_file(fd, buf, sizeof buf);

            free(lines);
            close(fd);
            return 0;
        }

        if (res == -1) {
            break;
        }

        if (res == -2) {
            continue;
        }

        if (res == -3) {
            perror("read");
            free(lines);
            close(fd);
            return 1;
        }

        if (res == 0) {
            fprintf(stderr, "Invalid input\n");
            continue;
        }

        if (line_index == 0) {
            break;
        }

        if (line_index < 1 || (size_t)line_index > line_count) {
            fprintf(stderr, "Error: line number must be in range 1..%zu\n",
                    line_count);
            continue;
        }

        size_t idx = (size_t)line_index - 1;

        if (lseek(fd, lines[idx].offset, SEEK_SET) < 0) {
            perror("lseek");
            continue;
        }

        printf("Content of line %d:\n", line_index);

        off_t len = lines[idx].length;

        while (len > 0) {
            size_t chunk = (len > (off_t)sizeof buf)
                           ? sizeof buf : (size_t)len;

            n = read(fd, buf, chunk);

            if (n == -1) {
                if (errno == EINTR) continue;

                perror("read");
                free(lines);
                close(fd);
                return 1;
            }

            if (n == 0) {
                break;
            }

            fwrite(buf, 1, (size_t)n, stdout);
            len -= n;
        }

        fputc('\n', stdout);
    }

    free(lines);
    close(fd);

    return 0;
}
