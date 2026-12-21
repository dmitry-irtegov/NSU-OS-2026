#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>


extern char **environ;


int nexecvpe(char* path, char** args, char** newenv) {

    environ = newenv;

    execvp(path, args);

    return -1;
}





int main(int argc, char* argv[]) {


    if (argc == 1) {
        fprintf(stderr, "Usage: %s <program> [args...]\n", argv[0]);
        return 1;
    }


    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {

        char* newenv[] = {
            "LAB=11",
            "USER=Testing",
            NULL 
        };


        nexecvpe(argv[1], &argv[1], newenv);
        perror(argv[1]);
        exit(127);

    } else {

        int stat;
        if (wait(&stat) == -1) {
            perror("wait");
            return 1;
        }

        if (WIFEXITED(stat)) {
            printf("\nProcess exit code: %d\n", WEXITSTATUS(stat));
        } else if (WIFSIGNALED(stat)) {
            printf("\nProcess terminated by signal: %d\n", WTERMSIG(stat));
        }
    }

    return 0;

}