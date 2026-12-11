#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Использование: %s команда [аргументы...]\n",
                argv[0]);
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Ошибка создания процесса");
        return 1;
    }

    if (pid == 0) {
        execvp(argv[1], &argv[1]);

        perror("Ошибка запуска команды");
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

        if (WIFEXITED(status)) {
            int exit_code = WEXITSTATUS(status);

            printf("Код завершения команды: %d\n", exit_code);
        } else if (WIFSIGNALED(status)) {
            int signal_number = WTERMSIG(status);

            printf("Команда завершилась из-за сигнала: %d\n", signal_number);
            printf("Условный код завершения: %d\n", 128 + signal_number);
        }
    }

    return 0;
}
