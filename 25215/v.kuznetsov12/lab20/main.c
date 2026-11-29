#define _FILE_OFFSET_BITS 64
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#define SIZE 4096

static int match(const char *pattern, const char *name) {
    const char *star = NULL;
    const char *saved = NULL;

    while (*name != '\0') {
        if (*pattern == '*') {
            star = pattern++;
            saved = name;
        } else if (*pattern == '?' || *pattern == *name) {
            pattern++;
            name++;
        } else if (star != NULL) {
            pattern = star + 1;
            saved++;
            name = saved;
        } else {
            return 0;
        }
    }

    while (*pattern == '*')
        pattern++;
    return *pattern == '\0';
}

static int finish_dir(DIR *dir, int status) {
    if (dir != NULL && closedir(dir) == -1) {
        perror("closedir");
        return 1;
    }
    return status;
}

static int walk(char *path, size_t used, const char *part,
                const char *end, int *found) {
    size_t len = strlen(part);
    const char *next = (part + len == end) ? NULL : part + len + 1;
    int slash = (next != NULL);
    int wildcard = strchr(part, '*') != NULL || strchr(part, '?') != NULL;
    DIR *dir = NULL;

    if (wildcard || !slash) {
        dir = opendir(used ? path : ".");
        if (dir == NULL) {
            if (errno == ENOENT || errno == ENOTDIR)
                return 0;
            perror(used ? path : ".");
            return 1;
        }
    }

    int status = 0;
    if (!slash && len == 0) {
        if (puts(path) == EOF) {
            perror("stdout");
            status = 1;
        } else {
            *found = 1;
        }
        return finish_dir(dir, status);
    }

    while (1) {
        const char *name = part;
        if (dir != NULL) {
            errno = 0;
            struct dirent *entry = readdir(dir);
            if (entry == NULL) {
                if (errno != 0) {
                    perror("readdir");
                    status = 1;
                }
                break;
            }
            name = entry->d_name;
            if (wildcard && (strcmp(name, ".") == 0 || strcmp(name, "..") == 0))
                continue;
            if (!match(part, name))
                continue;
        }

        size_t n = strlen(name);
        if (used + n + slash >= SIZE) {
            fprintf(stderr, "Path is too long: %s%s\n", path, name);
            status = 1;
            if (dir == NULL)
                break;
            continue;
        }

        memcpy(path + used, name, n);
        size_t pos = used + n;
        if (slash)
            path[pos++] = '/';
        path[pos] = '\0';
        if (slash) {
            if (walk(path, pos, next, end, found) != 0)
                status = 1;
        } else if (puts(path) == EOF) {
            perror("stdout");
            status = 1;
            break;
        } else {
            *found = 1;
        }
        path[used] = '\0';
        if (!wildcard)
            break;
    }

    return finish_dir(dir, status);
}

int main(void) {
    char pattern[SIZE + 1];
    char path[SIZE] = "";
    int found = 0;

    fprintf(stderr, "Enter pattern: ");
    fflush(stderr);
    if (fgets(pattern, sizeof pattern, stdin) == NULL) {
        fprintf(stderr, "Input error\n");
        return 1;
    }

    size_t len = strlen(pattern);
    if (len != 0 && pattern[len - 1] == '\n')
        pattern[--len] = '\0';
    else if (len >= SIZE) {
        fprintf(stderr, "Pattern is too long\n");
        return 1;
    }
    if (len == 0)
        return puts(pattern) == EOF;

    char parts[SIZE];
    memcpy(parts, pattern, len + 1);
    for (size_t i = 0; i < len; i++)
        if (parts[i] == '/')
            parts[i] = '\0';

    int status = walk(path, 0, parts, parts + len, &found);
    if (!found && status == 0) {
        if (puts(pattern) == EOF) {
            perror("stdout");
            return 1;
        }
    }
    return status;
}

