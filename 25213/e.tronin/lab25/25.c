#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <ctype.h>
#define BUFSIZE 4096

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "No file name\n");
        return 1;
    }

    char* filename = argv[1];
    int pipe_des[2];
    if (pipe(pipe_des) == -1) {
        perror("Failed to create a pipe");
        return 1;
    }

    char buff[BUFSIZE];
    pid_t pid = fork();

    if (pid > 0) {
        close(pipe_des[0]);
        int fd = open(filename, O_RDONLY);

        if (fd == -1) {
            perror("Failed to open a file");
            return 1;
        }

        ssize_t byte_count;
        while ((byte_count = read(fd, buff, sizeof(buff))) > 0) {
            if (write(pipe_des[1], buff, byte_count) == -1) {
                perror("Parent write");
                return 1;
            }
        }

        if (byte_count == -1) {
            perror("Parent read");
            return 1;
        }
        close(pipe_des[1]);
    }
    else if (pid == 0) {
        close(pipe_des[1]);

        ssize_t byte_count;
        while ((byte_count = read(pipe_des[0], buff, sizeof(buff))) > 0) {
            for (ssize_t i = 0; i < byte_count; i++) {
                buff[i] = (char)toupper((unsigned char)buff[i]);
            }

            if (write(STDOUT_FILENO, buff, byte_count) == -1) {
                perror("Child write");
                return 1;
            }
        }

        if (byte_count == -1) {
            perror("Child read");
            return 1;
        }
        close(pipe_des[0]);
    }
    else {
        perror("Failed to create subprocess");
        return 1;
    }
    return 0;
}
