
#define __EXTENSIONS__

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    pid_t pid;
    int status;

    if (argc != 2) {
        fprintf(stderr, "Использование: %s <имя_файла>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Дочерний процесс запускает cat
        execlp("cat", "cat", argv[1], (char *)NULL);

        // Если exec завершился, значит произошла ошибка
        perror("execlp");
        _exit(127);
    }

    // Родительский процесс
    printf("Родитель: создан дочерний процесс PID=%ld.\n", (long)pid);
    fflush(stdout);

    // Ожидаем завершения дочернего процесса
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return EXIT_FAILURE;
        }
    }

    // Последнее сообщение родителя выводится после завершения cat
    if (WIFEXITED(status)) {
        printf("Родитель: дочерний процесс завершился с кодом %d.\n",
               WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Родитель: дочерний процесс завершился по сигналу %d.\n",
               WTERMSIG(status));
    }

    return EXIT_SUCCESS;
}
