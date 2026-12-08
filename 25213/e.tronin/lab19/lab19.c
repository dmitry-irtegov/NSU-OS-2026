#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>

int main() {
    DIR *dir;
    struct dirent *entry;
    char *pattern;
    long max_name;
    int found = 0;

    dir = opendir(".");

    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    errno = 0;
    max_name = pathconf(".", _PC_NAME_MAX);

    if (max_name == -1) {
        if (errno != 0) {
            perror("pathconf");
        }
        else {
            fprintf(stderr, "Maximum filename length is indeterminate\n");
        }

        return 1;
    }

    pattern = malloc(max_name + 2);

    if (pattern == NULL) {
        perror("malloc");
        return 1;
    }

    printf("Enter pattern: ");
    if (fgets(pattern, max_name + 2, stdin) == NULL) {
        perror("fgets");
        return 1;
    }

    pattern[strcspn(pattern, "\n")] = '\0';

    if (strchr(pattern, '/') != NULL) {
        fprintf(stderr, "Pattern must not contain '/'\n");
        return 1;
    }

    while ((entry = readdir(dir)) != NULL) {
        char *name = entry->d_name;
        int i = 0, j = 0;
        int star = -1, pos = -1;

        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }

        while (name[j] != '\0') {
            if (pattern[i] == name[j] || pattern[i] == '?') {
                i++;
                j++;
            }
            else if (pattern[i] == '*') {
                star = i++;
                pos = j;
            }
            else if (star != -1) {
                i = star + 1;
                j = ++pos;
            }
            else {
                break;
            }
        }

        while (pattern[i] == '*') {
            i++;
        }

        if (pattern[i] == '\0' && name[j] == '\0') {
            printf("%s\n", name);
            found = 1;
        }
    }

    if (found == 0) {
        fprintf(stderr, "No such files. Pattern: %s\n", pattern);
    }

    return 0;
}
