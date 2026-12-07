#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    pid_t pid;
    int code;

    if (argc < 2) {
        fprintf(stderr, "No command specified\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(argv[1], argv + 1);
        perror("execvp");
        return 1;
    }

    if (wait(&code) == -1) {
        perror("wait");
        return 1;
    }

    if (WIFEXITED(code))
        printf("Exit code: %d\n", WEXITSTATUS(code));
    else
        printf("Abnormal termination\n");

    return 0;
}