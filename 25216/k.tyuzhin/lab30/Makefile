LIBS = -lsocket -lnsl

all: server client

server: server.c
	gcc server.c -o server $(LIBS)

client: client.c
	gcc client.c -o client $(LIBS)

clean:
	rm -f server client