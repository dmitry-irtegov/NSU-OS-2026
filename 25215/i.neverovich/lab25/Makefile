CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic

lab25: lab25.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

.PHONY: clean
clean:
	rm -f lab25
