#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>
#include <ctype.h>
#include <sys/un.h>
#include <string.h>
#define BUF_SIZE 1024 * 4


int main() {
	// if(setlocale(LC_ALL, "ru_RU.KOI8-R") == NULL) {
    //     perror("ошибка установки локали");
    //     return 1;
    // }
	char path_to_socket[] = "/tmp/socketLab30";
	int fd;
	if ((fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
		perror("ошибка socket");
		return 1;
	}
	struct sockaddr_un addr = { 0 };
	unlink(path_to_socket);
	strcpy(addr.sun_path, path_to_socket);
	addr.sun_family = AF_UNIX;

	if (bind(fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
		perror("ошибка bind");
		return 1;
	}
	if (listen(fd, 1) == -1) {
		perror("ошибка listen");
		return 1;
	}
	int client_fd;
	if ((client_fd = accept(fd, NULL, NULL)) == -1) {
		perror("ошибка accept");
		return 1;
	}

	unsigned char buf[BUF_SIZE];
	ssize_t n;

	while ((n = read(client_fd, buf, BUF_SIZE)) > 0) {
		for (ssize_t i = 0; i < n; i++) {
			fputc(toupper(buf[i]), stdout);
		}

	}
	unlink(path_to_socket);
	close(client_fd);
	close(fd);

	return 0;
}