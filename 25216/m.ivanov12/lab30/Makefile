CC = gcc
CFLAGS = -std=gnu17 -Wall -Wextra -Werror
LDLIBS = `if [ "$$(uname -s)" = SunOS ]; then echo -lsocket -lnsl; fi`

.PHONY: all clean check

all: server client

server: server.c address.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o server server.c $(LDLIBS)

client: client.c address.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o client client.c $(LDLIBS)

check: all
	@set -e; \
	dir=$$(mktemp -d ./test.XXXXXX); \
	cd "$$dir"; \
	trap 'rm -f output lab30.sock; cd ..; rmdir "$$dir"' EXIT; \
	../server > output & pid=$$!; \
	sleep 1; \
	if ! printf 'Hello, Unix! 123\n' | ../client; then \
	    kill "$$pid" 2>/dev/null || true; wait "$$pid" || true; exit 1; \
	fi; \
	wait "$$pid"; \
	printf 'HELLO, UNIX! 123\n' | cmp - output; \
	test ! -e lab30.sock; \
	cat output

clean:
	rm -f server client
