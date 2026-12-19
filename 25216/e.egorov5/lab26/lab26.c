#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp = popen("tr 'a-z' 'A-Z'", "w");
    if (fp == NULL) {
        perror("popen");
        return 1;
    }

    fputs("0k, @nd my PaSsW0Rd Is wH3r3_i$_Y0uR_bAn@nA_67_42\n", fp);

    if (pclose(fp) == -1) {
        perror("pclose");
        return 1;
    }
    return 0;
}
