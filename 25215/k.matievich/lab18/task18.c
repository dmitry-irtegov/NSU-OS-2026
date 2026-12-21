#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <pwd.h>
#include <grp.h>
#include <libgen.h>
#include <time.h> 
#include <errno.h>

#define PERMS_BUF_LEN 10 
#define LOCAL_BUF_LEN  32 

typedef struct myfileinfo {
    char perms[PERMS_BUF_LEN];
    char* ownername;
    char* groupname;
    char size[LOCAL_BUF_LEN];
    char modtime[LOCAL_BUF_LEN];
    char* filename;
    unsigned long nlink;
    char type;
} myfileinfo;


void free_fileinfo(myfileinfo* finfo) {
    if (!finfo) return;
    free(finfo->ownername);
    free(finfo->groupname);
    free(finfo->filename);
    free(finfo);
}

myfileinfo* getinfo(struct stat* st, char* filepath) {

    myfileinfo* finfo = calloc(1, sizeof(myfileinfo));
    if (!finfo) {
        return NULL;
    }


    finfo->type = '?';
    if (S_ISREG(st->st_mode)) {
        finfo->type = '-';
    } else if (S_ISDIR(st->st_mode)) {
        finfo->type = 'd';
    }   

    finfo->perms[0] = (st->st_mode & S_IRUSR) ? 'r' : '-';
    finfo->perms[1] = (st->st_mode & S_IWUSR) ? 'w' : '-';
    finfo->perms[2] = (st->st_mode & S_IXUSR) ? 'x' : '-';
    
    finfo->perms[3] = (st->st_mode & S_IRGRP) ? 'r' : '-';
    finfo->perms[4] = (st->st_mode & S_IWGRP) ? 'w' : '-';
    finfo->perms[5] = (st->st_mode & S_IXGRP) ? 'x' : '-';
    
    finfo->perms[6] = (st->st_mode & S_IROTH) ? 'r' : '-';
    finfo->perms[7] = (st->st_mode & S_IWOTH) ? 'w' : '-';
    finfo->perms[8] = (st->st_mode & S_IXOTH) ? 'x' : '-';
    finfo->perms[9] = '\0';

    finfo->nlink = (unsigned long)st->st_nlink;

    struct passwd* pw = getpwuid(st->st_uid);
    if (pw) {
        finfo->ownername = strdup(pw->pw_name);
    } else {
        char buf[LOCAL_BUF_LEN];
        snprintf(buf, sizeof(buf), "%lu", (unsigned long)st->st_uid);
        finfo->ownername = strdup(buf);
    }

    struct group* gr = getgrgid(st->st_gid);
    if (gr) {
        finfo->groupname = strdup(gr->gr_name);
    } else {
        char buf[LOCAL_BUF_LEN];
        snprintf(buf, sizeof(buf), "%lu", (unsigned long)st->st_gid);
        finfo->groupname = strdup(buf);
    }

    char* path_copy = strdup(filepath);
    if (path_copy) {
        char* bname = basename(path_copy);
        finfo->filename = strdup(bname);
        free(path_copy);
    }
    
    if (!finfo->ownername || !finfo->groupname || !finfo->filename) {
        free_fileinfo(finfo);
        return NULL;
    }

    if (finfo->type == '-') {
        snprintf(finfo->size, sizeof(finfo->size), "%lld", (long long)st->st_size);
    } else {
        finfo->size[0] = '\0';
    }
    

    time_t modtime = st->st_mtime;
    struct tm* sp = localtime(&modtime);
    if (sp) {
        snprintf(finfo->modtime, sizeof(finfo->modtime), "%02d/%02d/%04d",
                 sp->tm_mday, sp->tm_mon + 1, sp->tm_year + 1900);
    } else {
        snprintf(finfo->modtime, sizeof(finfo->modtime), "00/00/0000");
    }

    return finfo;
}

int main(int argc, char *argv[]) {
    
    
    if (argc == 1) {
        struct stat st;
        char curdir[PATH_MAX];

        if (!getcwd(curdir, sizeof(curdir))) {
            perror("getcwd");
            return 1;
        }
        if (lstat(curdir, &st) == -1) {
            perror("lstat");
            return 1;
        }


        myfileinfo* finfo = getinfo(&st, curdir);
        if (!finfo) {
            perror("getinfo");
            return 1;
        }

        printf("%c%s %lu %s %s %s %s %s\n", finfo->type, finfo->perms, finfo->nlink, finfo->ownername, finfo->groupname, "", finfo->modtime, finfo->filename);

        free_fileinfo(finfo);
        return 0;
    }   

    myfileinfo** finfos = malloc((argc-1)*sizeof(myfileinfo*));

    if (!finfos) {
        perror("malloc");
        return 1;
    }

    int cnt = 0;
    int maxuname = 0;
    int maxgname = 0;
    int maxsize = 0; 

    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (lstat(argv[i], &st) == -1) {
            fprintf(stderr, "%s: cannot access '%s': %s\n", argv[0], argv[i], strerror(errno));
            continue;
        } 

        myfileinfo* info = getinfo(&st, argv[i]);
        if (!info) {
            perror("getinfo");
            for (int j = 0; j < cnt; j++) {
                free_fileinfo(finfos[j]);
            }
            free(finfos);
            return 1;
        }

        finfos[cnt++] = info;

        int uname = (int)strlen(finfos[cnt-1]->ownername);
        int gname = (int)strlen(finfos[cnt-1]->groupname);
        int szlen = (int)strlen(finfos[cnt-1]->size);

        if (uname > maxuname) maxuname = uname;
        if (gname > maxgname) maxgname = gname;
        if (szlen > maxsize) maxsize = szlen;

    }

    for (int i = 0; i < cnt; i++) {

        printf("%c%s %3lu %-*s %-*s %-*s %10s %s\n",
               finfos[i]->type,
               finfos[i]->perms,
               finfos[i]->nlink,
               maxuname, finfos[i]->ownername,
               maxgname, finfos[i]->groupname,
               maxsize, finfos[i]->size,
               finfos[i]->modtime,
               finfos[i]->filename);
    }




    for (int i = 0; i < cnt; i++) {
        free_fileinfo(finfos[i]);
    }
    free(finfos);
    return 0;
}
