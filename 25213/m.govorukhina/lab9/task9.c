#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Use correctly: %s <filename>\n", argv[0]);
        return 1;
    }

    pid_t pid = fork();

    if (pid > 0) {
        printf("Parent: I am waiting for child (PID = %d) to finish...\n", pid);

        int status;
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            return 1;
        }

        printf("\nParent: child finished! This is the last line.\n");
    }
    else if (pid == 0) {
        execlp("cat", "cat", argv[1], NULL);

        perror("execlp");
        _exit(1);
    }
    else {
        perror("fork");
        return 1;
    }

    return 0;
}
