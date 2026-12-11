#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("Ошибка создания процесса");
        return 1;
    }

    if (pid == 0) {
        execlp("cat", "cat", "longfile.txt", (char *)NULL);

        perror("Ошибка запуска cat");
        _exit(127);
    } else {
        int status;
        pid_t result;

        do {
            result = waitpid(pid, &status, 0);
        } while (result == -1 && errno == EINTR);

        if (result == -1) {
            perror("Ошибка waitpid");
            return 1;
        }

        printf("Родительский процесс: дочерний процесс завершил работу.\n");

        if (WIFEXITED(status)) {
            printf("Код завершения дочернего процесса: %d\n", WEXITSTATUS(status));
        }
    }

    return 0;
}