#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <string>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    FILE *fp = popen("./upper_worker", "w");
    if (!fp) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    if (fprintf(fp, "%s\n", argv[1]) < 0) {
        perror("fprintf error");
        pclose(fp);
        exit(EXIT_FAILURE);
    }
    
    if (pclose(fp) == -1) {
        perror("pclose failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}
