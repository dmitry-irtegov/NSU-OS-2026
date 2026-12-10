#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static int compare(const char *pattern, const char *name) {
    if (*pattern == '\0') {
        return *name == '\0';
    }
    if (*pattern == '*') {
        const char *new_pattern = pattern + 1, *new_name = name - 1;
        do {
            new_name++;
            if (compare(new_pattern, new_name)) {
                return 1;
            }
        } while (*new_name != '\0' && *new_name != '/');
        return 0;
    }
    if (*pattern == '?') {
        if (*name == '\0' || *name == '/') {
            return 0;
        }
        return compare(pattern + 1, name + 1);
    }
    if (*pattern == *name) {
        return compare(pattern + 1, name + 1);
    }
    return 0;
}

static void dir_compare(const char *pattern, const char *dir, int *found) {
    DIR *directory = opendir(dir);
    if (directory == NULL) {
        return;
    }

    struct dirent *entry;
    entry = readdir(directory);
    while (entry != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            entry = readdir(directory);
            continue;
        }

        char new_dir[PATH_MAX];
        snprintf(new_dir, sizeof new_dir, "%s/%s", dir, entry->d_name);

        const char *cmp = new_dir;
        if (cmp[0] == '.' && cmp[1] == '/') {
            cmp += 2;
        }

        if (compare(pattern, cmp)) {
            printf("%s\n", cmp);
            *found = 1;
        }

        struct stat st;
        if (lstat(new_dir, &st) == 0 && S_ISDIR(st.st_mode)) {
            dir_compare(pattern, new_dir, found);
        }
        
        entry = readdir(directory);
    }
    closedir(directory);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s \"шаблон\"\n", argv[0]);
        return 1;
    }

    const char *pattern = argv[1];
    int found = 0;

    dir_compare(pattern, ".", &found);

    if (!found) {
        printf("%s\n", pattern);
    }

    return 0;
}