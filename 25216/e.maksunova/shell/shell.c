#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include "shell.h"

char *infile, *outfile, *appfile;
struct command cmds[MAXCMDS];
char bkgrnd;

#define MAXJOBS 64
static pid_t jobs[MAXJOBS];
static int njobs = 0;

static void job_add(pid_t pid)
{
    if (njobs < MAXJOBS)
        jobs[njobs++] = pid;
}

static void job_del(pid_t pid)
{
    int k;
    for (k = 0; k < njobs; k++)
        if (jobs[k] == pid) {
            jobs[k] = jobs[--njobs];
            return;
        }
}

static int job_find(pid_t pid)
{
    int k;
    for (k = 0; k < njobs; k++)
        if (jobs[k] == pid)
            return 1;
    return 0;
}

static void redirect(const char *path, int flags, int target)
{
    int fd = open(path, flags, 0666);
    if (fd < 0) {
        perror(path);
        _exit(1);
    }
    close(target);
    dup(fd);
    close(fd);
}

static void take_terminal(void)
{
    tcsetpgrp(0, getpgrp());
}


static void wait_foreground(pid_t pid)
{
    int status;

    while (waitpid(pid, &status, WUNTRACED) < 0) {
        if (errno != EINTR)
            break;
    }
    take_terminal();

    if (WIFSTOPPED(status)) {
        kill(-pid, SIGCONT);
        fprintf(stderr, "%d\n", (int) pid);
        if (!job_find(pid))
            job_add(pid);
    }
}

static int builtin(char **args)
{
    pid_t pid;
    int isfg;

    if (strcmp(args[0], "fg") == 0)
        isfg = 1;
    else if (strcmp(args[0], "bg") == 0)
        isfg = 0;
    else
        return 0;

    if (args[1] != NULL)
        pid = (pid_t) atoi(args[1]);
    else if (njobs > 0)
        pid = jobs[njobs - 1];
    else {
        fprintf(stderr, "%s: no current job\n", args[0]);
        return 1;
    }

    if (!job_find(pid)) {
        fprintf(stderr, "%s: %d: no such job\n", args[0], (int) pid);
        return 1;
    }

    if (isfg) {
        job_del(pid);
        tcsetpgrp(0, pid);
        kill(-pid, SIGCONT);
        wait_foreground(pid);
    } else {
        kill(-pid, SIGCONT);
    }
    return 1;
}

int main(int argc, char *argv[])
{
    register int i;
    char line[1024];
    int ncmds;
    char prompt[50];

    /* PLACE SIGNAL CODE HERE */
    signal(SIGINT,  SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);  

    setpgid(0, 0);
    take_terminal();

    sprintf(prompt, "[%s] ", argv[0]);

    while (promptline(prompt, line, sizeof(line)) > 0) {
        if ((ncmds = parseline(line)) <= 0)
            continue;
#ifdef DEBUG
{
    int i, j;
    for (i = 0; i < ncmds; i++) {
        for (j = 0; cmds[i].cmdargs[j] != (char *) NULL; j++)
            fprintf(stderr, "cmd[%d].cmdargs[%d] = %s\n",
             i, j, cmds[i].cmdargs[j]);
        fprintf(stderr, "cmds[%d].cmdflag = %o\n", i, cmds[i].cmdflag);
    }
}
#endif

        for (i = 0; i < ncmds; i++) {
            pid_t pid;

            if (cmds[i].cmdargs[0] == NULL)
                continue;

            if (builtin(cmds[i].cmdargs))
                continue;

            pid = fork();
            if (pid < 0) {
                perror("fork");
                continue;
            }

            if (pid == 0) {
                setpgid(0, 0);

                if (bkgrnd) {
                    signal(SIGINT,  SIG_IGN);
                    signal(SIGQUIT, SIG_IGN);
                } else {
                    signal(SIGINT,  SIG_DFL);
                    signal(SIGQUIT, SIG_DFL);
                }
                signal(SIGTSTP, SIG_DFL);
                signal(SIGTTIN, SIG_DFL);
                signal(SIGTTOU, SIG_DFL);

                if (i == 0 && infile != NULL)
                    redirect(infile, O_RDONLY, 0);

                if (i == ncmds - 1) {
                    if (outfile != NULL)
                        redirect(outfile, O_WRONLY | O_CREAT | O_TRUNC, 1);
                    else if (appfile != NULL)
                        redirect(appfile, O_WRONLY | O_CREAT | O_APPEND, 1);
                }

                execvp(cmds[i].cmdargs[0], cmds[i].cmdargs);
                perror(cmds[i].cmdargs[0]);
                _exit(127);
            }

           
            setpgid(pid, pid);

            if (bkgrnd) {
                printf("%d\n", (int) pid);
                fflush(stdout);
                job_add(pid);
            } else {
                tcsetpgrp(0, pid);
                wait_foreground(pid);
            }
        }

       
        {
            pid_t done;
            while ((done = waitpid(-1, NULL, WNOHANG)) > 0)
                job_del(done);
        }

    }
    return 0;
}