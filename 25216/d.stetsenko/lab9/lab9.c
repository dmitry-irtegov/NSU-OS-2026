#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    printf("Parent: before fork (pid=%d)\n", (int)getpid());

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execlp("cat", "cat", "longfile.txt", NULL);
        perror("execlp");
        _exit(1);
    } else {
        printf("Parent: after fork (pid=%d)\n", (int)getpid());

        int status;
        pid_t w = waitpid(pid, &status, 0);
        if (w == -1) {
            perror("waitpid");
            return 1;
        }

        printf("Parent: child finished (status=%d)\n", status);
    }

    return 0;
}
