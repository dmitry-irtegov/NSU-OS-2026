#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static pid_t pid;
//pipe + fork + dup + execl + fdopen
// fclose мvmesto pclose
FILE *mypopen(const char *cmd, const char *type)
{
    int fd[2];
    pipe(fd);
    pid = fork();
    if (pid == 0) { close(fd[1]); dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        //е�if harcoding then i can ise execlp
        //execlp("tr", "tr", "[:lower:]", "[:upper:]", (char *)0);
        execl("/bin/sh", "sh", "-c", cmd, type);
        _exit(127);
    }
    close(fd[0]);
    return fdopen(fd[1], type);
}

int main(void)
{
    const char *text = "Hello, UNIX! This Is Mixed Case Text 123.\n";
    FILE *fp;
    int status;

    fp = mypopen("tr '[:lower:]' '[:upper:]'", "w");
    if (fp == NULL)
        exit(1);

    if (fputs(text, fp) == EOF) {
        fclose(fp);
        waitpid(pid, NULL, 0);
        exit(1);
    }

    fclose(fp);
    waitpid(pid, &status, 0);
    return 0;
}