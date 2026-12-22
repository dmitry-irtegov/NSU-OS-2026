CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic

lab26: lab26.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

.PHONY: clean
clean:
	rm -f lab26
