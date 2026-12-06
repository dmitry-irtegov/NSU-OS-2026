all: server client

server: server.c
	cc -v server.c -o server -lsocket

client: client.c
	cc -v client.c -o client -lsocket

clean:
	rm -f server client
