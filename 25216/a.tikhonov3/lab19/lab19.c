#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>

int match_pattern(const char *pattern, const char *name)
{
    const char *star = NULL;
    const char *retry = NULL;

    while (*name != '\0') {
        if (*pattern == '/') {
            return 0;
        }
        else if (*pattern == '?' || *pattern == *name) {
            pattern++;
            name++;
        }
        else if (*pattern == '*') {
            star = pattern++;
            retry = name;
        }
        else if (star != NULL) {
            pattern = star + 1;
            name = ++retry;
        }
        else {
            return 0;
        }
    }

    while (*pattern == '*') {
        pattern++;
    }

    return *pattern == '\0';
}

int main(void)
{
    char *pattern = NULL;
    size_t size = 0;
    ssize_t length;

    printf("Введите шаблон для поиска: ");
    fflush(stdout);

    length = getline(&pattern, &size, stdin);

    if (length == -1) {
        printf("Ошибка чтения шаблона.\n");
        free(pattern);
        return 1;
    }

    if (length > 0 && pattern[length - 1] == '\n') {
        pattern[--length] = '\0';

        if (length > 0 && pattern[length - 1] == '\r') {
            pattern[--length] = '\0';
        }
    }

    DIR *dir = opendir(".");

    if (dir == NULL) {
        perror("Ошибка открытия директории");
        free(pattern);
        return 1;
    }

    struct dirent *entry;
    int found = 0;

    errno = 0;

    while ((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") != 0 &&
            strcmp(entry->d_name, "..") != 0 &&
            match_pattern(pattern, entry->d_name)) {

            printf("%s\n", entry->d_name);
            found = 1;
        }

        errno = 0;
    }

    if (errno != 0) {
        perror("Ошибка чтения директории");
    }
    else if (!found) {
        printf("Файлы, соответствующие шаблону '%s', не найдены.\n", pattern);
    }

    closedir(dir);
    free(pattern);

    return 0;
}