#include <stdio.h>
#include <sys/wait.h>

int main() {
    FILE *fp = popen("tr '[:lower:]' '[:upper:]'", "w");

    if (fp == NULL) {
        perror("popen");
        return 1;
    }

    const char text[] = "HeLLo WoRLd!\n";

    if (fputs(text, fp) == EOF) {
        perror("fputs");
        pclose(fp);
        return 1;
    }

    int child_status = pclose(fp);

    if (child_status == -1) {
        perror("pclose");
        return 1;
    }

    if (!WIFEXITED(child_status) || WEXITSTATUS(child_status) != 0) {
        fprintf(stderr, "child failed\n");
        return 1;
    }

    return 0;
}
