#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Invalid arguments. Usage: %s program-name <args>\n", argv[0]);
        return EXIT_FAILURE;
    }       
            
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        execvp(argv[1], &argv[1]);
        perror("execvp failed");
        _exit(EXIT_FAILURE);
    }

    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno == EINTR) {
            continue;
        }
        perror("waitpid failed");
        return EXIT_FAILURE;
    }
        
    if (WIFEXITED(status)) {
        printf("Exit code: %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Terminated by signal: %d\n", WTERMSIG(status));
    }

    return EXIT_SUCCESS;
}
