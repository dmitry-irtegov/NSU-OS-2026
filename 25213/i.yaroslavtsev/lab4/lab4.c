#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct chunk {
    char *str;
    struct chunk *next;
} chunk;

chunk* create_chunk(char *buffer) {
    chunk *new_chunk = malloc(sizeof(chunk));
    if (new_chunk == NULL) {
        perror("malloc");
        return NULL;
    }

    size_t len = strlen(buffer) + 1; // '\0'
    new_chunk->str = malloc(len);
    if (new_chunk->str == NULL) {
        perror("malloc");
        free(new_chunk);
        return NULL;
    }

    memcpy(new_chunk->str, buffer, len);
    new_chunk->next = NULL;
    return new_chunk;
}

void free_all(chunk *head) {
    chunk *cur = head;
    while (cur != NULL) {
        chunk *next = cur->next;
        free(cur->str);
        free(cur);
        cur = next;
    }
}

int main(void) {
    char buffer[BUFSIZ];
    chunk *head = NULL;
    chunk *tail = NULL;
    int str_start = 1;

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (str_start && buffer[0] == '.') {
            break;
        }
        chunk *new_chunk = create_chunk(buffer);
        if (new_chunk == NULL) {
            free_all(head);
            return EXIT_FAILURE;
        }
        if (head == NULL) {
            head = new_chunk;
        } else {
            tail->next = new_chunk;
        }
        tail = new_chunk;

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1]=='\n') {
            str_start = 1;
        } else {
            str_start = 0;
        }
    }

    for (chunk *curr = head; curr != NULL; curr = curr->next) {
        fputs(curr->str, stdout);
    }
    free_all(head);
    return EXIT_SUCCESS;
}
