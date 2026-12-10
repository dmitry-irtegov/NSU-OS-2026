#include <signal.h>
#include <stdio.h>
#include <unistd.h>

volatile sig_atomic_t count = 0;
volatile sig_atomic_t running = 1;

void handle_sigint(int sig) {
  count++;
  write(STDOUT_FILENO, "\a", 1);
}

void handle_sigquit(int sig) { running = 0; }

int main(void) {
  struct sigaction sa = {0};

  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;

  sa.sa_handler = handle_sigint;
  sigaction(SIGINT, &sa, NULL);

  sa.sa_handler = handle_sigquit;
  sigaction(SIGQUIT, &sa, NULL);

  while (running)
    pause();

  printf("\nBeep count: %d\n", (int)count);

  return 0;
}
