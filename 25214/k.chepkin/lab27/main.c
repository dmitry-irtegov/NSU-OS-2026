#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <filename>", argv[0]);
        exit(1);
    }

    int descriptors[2];
    int ret = pipe(descriptors);
    if (ret == -1) {
        perror("Pipe failed");
        exit(1);
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork failed");
        close(descriptors[0]);
        close(descriptors[1]);
        exit(1);
    }
    else if (pid == 0) {
        close(descriptors[0]);
        if (dup2(descriptors[1], STDOUT_FILENO) == -1) {
            perror("Dup2 failed");
            close(descriptors[1]);
            exit(1);
        }
        close(descriptors[1]);
        char* args[] = {"grep", "^$", argv[1], NULL};
        execvp("grep", args);
        perror("Execvp 1 failed");
        exit(1);
    }
    
    close(descriptors[1]);
    if (dup2(descriptors[0], STDIN_FILENO) == -1) {
        perror("Dup2 failed");
        close(descriptors[0]);
        exit(1);
    }
    close(descriptors[0]);
    char* args[] = {"wc", "-l", NULL};
    execvp("wc", args);
    perror("Execvp 2 failed");
    exit(1);
}