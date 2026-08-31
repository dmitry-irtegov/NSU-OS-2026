#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char *text;
    struct node *next;
};

int main(void) {
    char buffer[BUFSIZ];
    struct node *head = NULL;
    struct node *tail = NULL;

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (buffer[0] == '.') {
            break;
        }

        char *text = NULL;
        size_t length = 0;

        do {
            size_t part_length = strlen(buffer);

            char *new_text = realloc(text, length + part_length + 1);
            if (new_text == NULL) {
                perror("realloc");
                exit(1);
            }

            text = new_text;
            memcpy(text + length, buffer, part_length + 1);
            length += part_length;

            if (strchr(buffer, '\n') != NULL) {
                break;
            }
        } while (fgets(buffer, sizeof(buffer), stdin) != NULL);

        struct node *item = malloc(sizeof(struct node));
        if (item == NULL) {
            perror("malloc");
            exit(1);
        }

        item->text = text;
        item->next = NULL;

        if (tail == NULL) {
            head = item;
        } else {
            tail->next = item;
        }
        tail = item;
    }

    while (head != NULL) {
        fputs(head->text, stdout);
        struct node *next = head->next;
        free(head->text);
        free(head);
        head = next;
    }

    exit(0);
}
