#include <sys/types.h>
#include <stdio.h>
#include <time.h>
extern char *tzname[];

int main(int argc, char* argv[], char* envp[]){
    time_t now;
    struct tm *sp;
    
    time(&now);
    
    printf("%s", ctime(&now));
    sp = localtime(&now);

    printf("%d/%d/%02d %d:%02d %s\n",
        sp->tm_mon + 1, sp->tm_mday,
        sp->tm_year, sp->tm_hour,
        sp->tm_min, tzname[sp->tm_isdst]);

    printf("\n");

    for (int i = 0; envp[i] != NULL; i++) {
        printf("%s\n", envp[i]);
    }
    
    return 0;
}