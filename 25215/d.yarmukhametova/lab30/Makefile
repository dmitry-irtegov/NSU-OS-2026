CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

# LDFLAGS = -lsocket -lnsl
TARGETS = server client

all: $(TARGETS)

server: build/server.o
	$(CC) -o $@ $< $(LDFLAGS)

client:	build/client.o 
	$(CC) -o $@ $< $(LDFLAGS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGETS)

.PHONY: all clean