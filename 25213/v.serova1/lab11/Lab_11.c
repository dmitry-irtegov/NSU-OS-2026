#include <stdio.h>
#include <errno.h>
#include <unistd.h>

extern char **environ;

int execvpe(const char *file, char *const argv[], char* envp[]) {
    if (file == NULL || argv == NULL || envp == NULL) {
        errno = EINVAL;
        return -1;
    }
    char **old_env = environ;
    environ = envp;
    execvp(file, argv);
    environ = old_env;
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Error: no program given\n");
        return 1;
    }
    char *new_env[] = {"PATH=/usr/bin:/bin", NULL};
    execvpe(argv[1], argv + 1, new_env); 
    perror("execvpe");
    return 1;
}
