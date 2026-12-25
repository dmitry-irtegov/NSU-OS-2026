#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <libgen.h>

void format_mode(mode_t mode, char *str) {
    if (S_ISDIR(mode)) {
        str[0] = 'd';
    } else if (S_ISREG(mode)) {
        str[0] = '-';
    } else {
        str[0] = '?';
    }

    str[1] = (mode & S_IRUSR) ? 'r' : '-';
    str[2] = (mode & S_IWUSR) ? 'w' : '-';
    str[3] = (mode & S_IXUSR) ? 'x' : '-';

    str[4] = (mode & S_IRGRP) ? 'r' : '-';
    str[5] = (mode & S_IWGRP) ? 'w' : '-';
    str[6] = (mode & S_IXGRP) ? 'x' : '-';

    str[7] = (mode & S_IROTH) ? 'r' : '-';
    str[8] = (mode & S_IWOTH) ? 'w' : '-';
    str[9] = (mode & S_IXOTH) ? 'x' : '-';

    str[10] = '\0';
}

void print_file_info(const char *path) {
    struct stat st;

    if (lstat(path, &st) == -1) {
        perror(path);
        return;
    }

    char mode_str[11];
    format_mode(st.st_mode, mode_str);

    struct passwd *pw = getpwuid(st.st_uid);
    char user_buf[32];
    if (pw != NULL) {
        snprintf(user_buf, sizeof(user_buf), "%s", pw->pw_name);
    } else {
        snprintf(user_buf, sizeof(user_buf), "%u", st.st_uid);
    }

    struct group *gr = getgrgid(st.st_gid);
    char group_buf[32];
    if (gr != NULL) {
        snprintf(group_buf, sizeof(group_buf), "%s", gr->gr_name);
    } else {
        snprintf(group_buf, sizeof(group_buf), "%u", st.st_gid);
    }

    char size_buf[32];
    if (S_ISREG(st.st_mode)) {
        snprintf(size_buf, sizeof(size_buf), "%lld", (long long)st.st_size);
    } else {
        size_buf[0] = '\0';
    }

    char time_buf[64];
    struct tm *tm_info = localtime(&st.st_mtime);
    if (tm_info != NULL) {
        strftime(time_buf, sizeof(time_buf), "%b %d %H:%M", tm_info);
    } else {
        snprintf(time_buf, sizeof(time_buf), "unknown");
    }

    char *path_copy = strdup(path);
    if (path_copy == NULL) {
        perror("strdup");
        return;
    }
    char *name = basename(path_copy);

    printf("%s %4lu %-10s %-10s %10s %s %s\n",
           mode_str,
           (unsigned long)st.st_nlink,
           user_buf,
           group_buf,
           size_buf,
           time_buf,
           name);

    free(path_copy);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> [file2 ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        print_file_info(argv[i]);
    }

    return 0;
}
