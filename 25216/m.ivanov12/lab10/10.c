#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    pid_t pid;
    pid_t waited;
    int status;

    if (argc < 2) {
        fprintf(stderr, "Использование: %s <команда> [аргументы...]\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /*
         * argv[1] — имя запускаемой команды.
         * &argv[1] — массив аргументов для execvp:
         * имя команды, остальные аргументы и завершающий NULL.
         */
        execvp(argv[1], &argv[1]);

        /* Сюда попадаем только в случае ошибки execvp(). */
        perror(argv[1]);
        _exit(127);
    }

    /* Родитель ожидает именно созданный им процесс. */
    do {
        waited = waitpid(pid, &status, 0);
    } while (waited == -1 && errno == EINTR);

    if (waited == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    if (WIFEXITED(status)) {
        printf("Код завершения команды: %d\n", WEXITSTATUS(status));
        return EXIT_SUCCESS;
    }

    if (WIFSIGNALED(status)) {
        printf("Команда завершилась по сигналу %d\n", WTERMSIG(status));
        return EXIT_FAILURE;
    }

    fprintf(stderr, "Получен неожиданный статус дочернего процесса.\n");
    return EXIT_FAILURE;
}
