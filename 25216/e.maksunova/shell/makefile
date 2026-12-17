all:
	gcc -Wall -o shell shell.c parseline.c promptline.c

run: all
	./shell

rundebug:
	cc -DDEBUG -Wall -o shell shell.c parseline.c promptline.c
	./shell