CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDLIBS = -lsocket -lnsl

all: server client

server: server.c lab30.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ server.c $(LDLIBS)

client: client.c lab30.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ client.c $(LDLIBS)

clean:
	rm -f server client

.PHONY: all clean
