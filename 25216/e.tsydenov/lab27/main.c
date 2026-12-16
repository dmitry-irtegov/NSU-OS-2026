#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int fd[2];

  if (pipe(fd) == -1) {
    perror("pipe");
    return 1;
  }

  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    close(fd[1]);

    if (dup2(fd[0], STDIN_FILENO) == -1) {
      perror("dup2");
      _exit(1);
    }

    close(fd[0]);

    execlp("wc", "wc", "-l", (char *)NULL);

    perror("execlp");
    _exit(1);
  }

  close(fd[0]);

  int c;
  int empty = 1;

  while ((c = getchar()) != EOF) {
    if (c == '\n') {
      if (empty)
        write(fd[1], "\n", 1);
      empty = 1;
    } else {
      empty = 0;
    }
  }

  close(fd[1]);
  waitpid(pid, NULL, 0);
}
