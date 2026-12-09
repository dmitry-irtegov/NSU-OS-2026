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

enum { P_RUN, P_STOP, P_DEAD };
struct job {
    int    used;
    int    fg;
    long   seq;
    pid_t  pgid;
    int    n;
    pid_t  pid[MAXCMDS];
    int    state[MAXCMDS];
};

#define MAXJOBS 64
static struct job jobs[MAXJOBS];
static long   job_seq = 0;
static pid_t  shell_pgid;


static void block_chld(void)
{
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGCHLD);
    sigprocmask(SIG_BLOCK, &s, NULL);
}

static void unblock_chld(void)
{
    sigset_t s;
    sigemptyset(&s);
    sigaddset(&s, SIGCHLD);
    sigprocmask(SIG_UNBLOCK, &s, NULL);
}

static int job_alive(const struct job *j)
{
    int k, a = 0;
    for (k = 0; k < j->n; k++)
        if (j->state[k] != P_DEAD)
            a++;
    return a;
}


static int job_stopped(const struct job *j)
{
    int k, a = 0;
    for (k = 0; k < j->n; k++) {
        if (j->state[k] == P_RUN)
            return 0;
        if (j->state[k] == P_STOP)
            a++;
    }
    return a > 0;
}

static struct job *job_alloc(void)
{
    int m;
    for (m = 0; m < MAXJOBS; m++)
        if (!jobs[m].used) {
            memset(&jobs[m], 0, sizeof jobs[m]);
            jobs[m].used = 1;
            jobs[m].seq = ++job_seq;
            return &jobs[m];
        }
    return NULL;
}

static struct job *job_by_pgid(pid_t pgid)
{
    int m;
    for (m = 0; m < MAXJOBS; m++)
        if (jobs[m].used && jobs[m].pgid == pgid)
            return &jobs[m];
    return NULL;
}


static void reap_jobs(void)
{
    int m;
    for (m = 0; m < MAXJOBS; m++)
        if (jobs[m].used && !jobs[m].fg && job_alive(&jobs[m]) == 0)
            jobs[m].used = 0;
}

static void clean_jobs(void)
{
    block_chld();
    reap_jobs();
    unblock_chld();
}


static int *find_state(pid_t p)
{
    int m, k;
    for (m = 0; m < MAXJOBS; m++) {
        if (!jobs[m].used)
            continue;
        for (k = 0; k < jobs[m].n; k++)
            if (jobs[m].pid[k] == p)
                return &jobs[m].state[k];
    }
    return NULL;
}

static void sigchld_handler(int sig)
{
    int saved = errno, st;
    int *s;
    pid_t p;

    (void) sig;
    while ((p = waitpid(-1, &st, WNOHANG | WUNTRACED | WCONTINUED)) > 0) {
        s = find_state(p);
        if (s == NULL)
            continue;
        if (WIFSTOPPED(st))
            *s = P_STOP;
        else if (WIFCONTINUED(st))
            *s = P_RUN;
        else
            *s = P_DEAD;
    }
    errno = saved;
}


static void dup_to(int from, int to)
{
    if (from == to)
        return;
    if (dup2(from, to) < 0) {
        perror("dup2");
        _exit(1);
    }
    close(from);
}

static void redirect(const char *path, int flags, int target)
{
    int fd = open(path, flags, 0666);
    if (fd < 0) {
        perror(path);
        _exit(1);
     }
    dup_to(fd, target);
}


static void wait_foreground(struct job *j)
{
    sigset_t empty;
    sigemptyset(&empty);

    while (job_alive(j) && !job_stopped(j))
        sigsuspend(&empty);

    tcsetpgrp(0, shell_pgid);

    if (job_alive(j)) {
        j->fg = 0;
        fprintf(stderr, "%d\n", (int) j->pgid);
    } else {
        j->used = 0;
    }
}

static int builtin(char **args)
{
    struct job *j = NULL;
    int isfg, m, k;

    if (strcmp(args[0], "fg") == 0)
        isfg = 1;
    else if (strcmp(args[0], "bg") == 0)
        isfg = 0;
    else
        return 0;

    block_chld();
    reap_jobs();

    if (args[1] != NULL) {
        char *end;
        long v = strtol(args[1], &end, 10);
        if (*end != '\0' || v <= 0) {
            fprintf(stderr, "%s: %s: bad pid\n", args[0], args[1]);
            unblock_chld();
            return 1;
        }
        j = job_by_pgid((pid_t) v);
        if (j == NULL || j->fg || job_alive(j) == 0) {
            fprintf(stderr, "%s: %ld: no such job\n", args[0], v);
            unblock_chld();
            return 1;
        }
    } else {
        for (m = 0; m < MAXJOBS; m++) {
            struct job *c = &jobs[m];
            if (!c->used || c->fg || job_alive(c) == 0)
                continue;
            if (!isfg && !job_stopped(c))
                continue;
            if (j == NULL || c->seq > j->seq)
                j = c;
        }
        if (j == NULL) {
            fprintf(stderr, "%s: no current job\n", args[0]);
            unblock_chld();
            return 1;
        }
    }

    /* помечаем остановленные процессы как работающие до прихода SIGCONT */
    for (k = 0; k < j->n; k++)
        if (j->state[k] == P_STOP)
            j->state[k] = P_RUN;

    if (isfg) {
        j->fg = 1;
        tcsetpgrp(0, j->pgid);          /* отдаём терминал заданию */
        if (kill(-j->pgid, SIGCONT) < 0 && errno != ESRCH)
            perror("kill");
        wait_foreground(j);
    } else {
        if (kill(-j->pgid, SIGCONT) < 0 && errno != ESRCH)
            perror("kill");
    }

    unblock_chld();
    return 1;
}



static void run_pipeline(int first, int last, int ncmds)
{
    struct job *j;
    int k, prev = -1, fds[2];
    pid_t pid, pgid = 0;

    block_chld();

    if ((j = job_alloc()) == NULL) {
        fprintf(stderr, "too many jobs\n");
        unblock_chld();
        return;
    }
    j->fg = !bkgrnd;

    for (k = first; k <= last; k++) {
        fds[0] = fds[1] = -1;

        if (k < last && pipe(fds) < 0) {
            perror("pipe");
            break;
        }

        pid = fork();
        if (pid < 0) {
            perror("fork");
            if (fds[0] >= 0) {
                close(fds[0]);
                close(fds[1]);
            }
            break;
        }

        if (pid == 0) 
        {
            sigset_t empty;

            setpgid(0, pgid);
            if (!bkgrnd)
                tcsetpgrp(0, getpgrp());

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
            signal(SIGCHLD, SIG_DFL);
            sigemptyset(&empty);
            sigprocmask(SIG_SETMASK, &empty, NULL);

            
            if (k > first)
                dup_to(prev, 0);
            if (k < last) {
                close(fds[0]);
                dup_to(fds[1], 1);
            }

            
            if (k == 0 && infile != NULL)
                redirect(infile, O_RDONLY, 0);
            if (k == ncmds - 1) {
                if (outfile != NULL)
                    redirect(outfile, O_WRONLY | O_CREAT | O_TRUNC, 1);
                else if (appfile != NULL)
                    redirect(appfile, O_WRONLY | O_CREAT | O_APPEND, 1);
            }

            execvp(cmds[k].cmdargs[0], cmds[k].cmdargs);
            perror(cmds[k].cmdargs[0]);
            _exit(127);
        }

        
        if (pgid == 0) {
            pgid = pid;
            j->pgid = pgid;
        }
        setpgid(pid, pgid);

        j->pid[j->n] = pid;
        j->state[j->n] = P_RUN;
        j->n++;

        if (prev >= 0)
            close(prev);
        if (fds[1] >= 0)
            close(fds[1]);
        prev = fds[0];
    }

    if (prev >= 0)
        close(prev);



    if (j->n == 0) {
        j->used = 0;
        unblock_chld();
        return;
    }

    if (bkgrnd) {
        if (printf("%d\n", (int) pgid) < 0 || fflush(stdout) == EOF)
            perror("printf");
    } else {
        tcsetpgrp(0, pgid);
        wait_foreground(j);
    }

    unblock_chld();
}


int main(int argc, char *argv[])
{
    register int i;
    char line[1024];
    int ncmds;
    char prompt[50];
    struct sigaction sa;

    signal(SIGINT,  SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGCHLD, &sa, NULL) < 0) {
        perror("sigaction");
        exit(1);
    }
    setpgid(0, 0);
    shell_pgid = getpgrp();
    tcsetpgrp(0, shell_pgid);

    sprintf(prompt, "[%s] ", argv[0]);

    while (clean_jobs(), promptline(prompt, line, sizeof(line)) > 0) {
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

        for (i = 0; i < ncmds; ) {

            int last = i;


            while (last < ncmds - 1 && (cmds[last].cmdflag & OUTPIP))
                last++;

            if (cmds[i].cmdargs[0] == NULL) {
                i = last + 1;
                continue;
            }
            if (last == i && builtin(cmds[i].cmdargs)) {
                i++;
                continue;
            }

            run_pipeline(i, last, ncmds);
            i = last + 1;
        }

    }
    return 0;
}
