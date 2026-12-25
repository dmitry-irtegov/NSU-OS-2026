#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct node {
	char* str;
	struct node* next;
}node;

void free_list(node* head) {
	node* p = head;
	while (p != NULL) {
		node* next = p->next;
		free(p->str);
		free(p);
		p = next;
	}
}

int main() {
	char buffer[1024];
	size_t len;

	node* head = NULL;
	node* tail = NULL;

	while (1) {
		if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
			if (ferror(stdin)) {
				perror("fgets");
				free_list(head);
				return 1;
			}
			break;
		}

		len = strlen(buffer);

		if (len > 0 && buffer[0] == '.') {
			break;
		}
		if (len > 0 && buffer[len - 1] == '\n') {
			buffer[--len] = '\0';
		}

		char* copy = malloc(len + 1);
		if (copy == NULL) {
			perror("malloc");
			free_list(head);
			return 1;
		}

		strcpy(copy, buffer);

		node* n = malloc(sizeof(node));
		if (n == NULL) {
			perror("malloc");
			free(copy);
			free_list(head);
			return 1;
		}
		n->str = copy;
		n->next = NULL;

		if (head == NULL) {
			head = n;
			tail = n;
		}
		else {
			tail->next = n;
			tail = n;
		}

	}

	for (node* p = head; p != NULL; p = p->next) {
		printf("%s\n", p->str);
	}

	free_list(head);

	return 0;
}

