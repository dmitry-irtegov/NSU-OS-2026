#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>


typedef struct stroke {
    off_t position;
    size_t len;
} stroke_t;

typedef struct stroke_table {
     stroke_t* table;
     size_t cap;
     size_t size;
} str_tab;


int main(int argc, char** argv) {


    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    int fildes = open(argv[1], O_RDONLY);
    if (fildes == -1) {
        perror(argv[1]);
        return 1;
    }

    str_tab* table = malloc(sizeof(str_tab));
    if (!table) {
        perror("malloc");
        close(fildes);
        return 1;
    }

    table->cap = 16;
    table->size = 0;
    table->table = malloc(table->cap * sizeof(stroke_t));
    if (!table->table) {
        perror("malloc");
        free(table);
        close(fildes);
        return 1;
    }

    
    char buf[BUFSIZ];
    ssize_t bytesRead;
    off_t offset = 0;
    size_t curSize = 0;
    off_t curOffset = 0;



    while ((bytesRead = read(fildes, buf, BUFSIZ)) > 0) {
        for (ssize_t i = 0; i < bytesRead; i++) {
            curSize++;
            if (buf[i] == '\n') {

                if (table->size == table->cap - 1) {
                    size_t ncap = table->cap * 2;
                    stroke_t* tmp = realloc(table->table, ncap*sizeof(stroke_t));
                    if (!tmp) {
                        perror("realloc");
                        free(table->table);
                        free(table);
                        close(fildes);
                        return 1;
                    }
                    table->table = tmp;
                    table->cap = ncap;
                }

                table->table[table->size].len = curSize;
                curSize = 0;
                table->table[table->size].position = curOffset;
                curOffset = offset + 1;
                table->size++;
            }
            offset++;
        }
    }

    if (bytesRead == -1) {
        perror("read");
        free(table->table);
        free(table);
        close(fildes);
        return 1;
    }

    if (curSize != 0) {
        if (table->size == table->cap - 1) {
            size_t new_cap = table->cap * 2;
            stroke_t* tmp = realloc(table->table, new_cap * sizeof(stroke_t));
            if (!tmp) {
                perror("realloc");
                free(table->table);
                free(table);
                close(fildes);
                return 1;
            }
            table->table = tmp;
            table->cap = new_cap;
        }

        table->table[table->size].len = curSize;
        table->table[table->size].position = curOffset;
        table->size++;
    }


    printf("Enter the line number for which you want to get information or \"0\" to exit.\n");

    char* inputBuf = NULL;
    size_t inputCap = 0;
    long long lineNum;
    errno = 0;
    
    while (getline(&inputBuf, &inputCap, stdin) != -1) {

        char* endPtr;
        errno = 0;
        lineNum = strtoll(inputBuf, &endPtr, 10);
    

        if (endPtr == inputBuf || (*endPtr != '\n' && *endPtr != '\0') || errno == ERANGE) {
            fprintf(stderr, "Incorrect input. Try again\n");
            printf("Enter the line number for which you want to get information or \"0\" to exit.\n");
            errno = 0;
            continue;
        }


        if (lineNum == 0) {
            printf("Exiting the program\n");
            break;
        }

        if (lineNum < 0 || lineNum > (long long)table->size) {
            fprintf(stderr, "There's no such line in this file. Try again\n");
            printf("Enter the line number for which you want to get information or \"0\" to exit.\n");
            errno = 0;
            continue;
        }


        off_t newOffset = table->table[lineNum - 1].position;
        size_t lineSize = table->table[lineNum - 1].len;

        if (lseek(fildes, newOffset, SEEK_SET) == -1) {
            perror("lseek");
            errno = 0;
            break;
        }

        char* newBuf = malloc(lineSize + 1);
        if (!newBuf) {
            perror("malloc");
            errno = 0;
            break;
        }

        size_t totalRead = 0;
        int readErr = 0;
        while (totalRead < lineSize) {
            ssize_t newBytesRead = read(fildes, newBuf + totalRead, lineSize - totalRead);
            if (newBytesRead <= 0) {
                if (newBytesRead == -1) {
                    perror("read");
                } else {
                    fprintf(stderr, "Unexpected EOF\n");
                }
                readErr = 1;
                break;
            }
            totalRead += (size_t)newBytesRead;
        }

        if (readErr) {
            free(newBuf);
            errno = 0;
            break;
        }

        newBuf[lineSize] = '\0';
        printf("%s", newBuf);
        if (lineSize > 0 && newBuf[lineSize - 1] != '\n') {
            printf("\n");
        }

        free(newBuf);

        printf("Enter the line number for which you want to get information or \"0\" to exit.\n");
        errno = 0;
    }

    if (errno != 0) {
        perror("getline");
    }

    free(inputBuf);
    free(table->table); 
    free(table);
    close(fildes);
    return 0;
}