CFLAGS = -Wall -Wextra -g
all: heap_alias recursion dangling
heap_alias: programs/heap_alias.c
	gcc $(CFLAGS) -o $@ $<
recursion: programs/recursion.c
	gcc $(CFLAGS) -o $@ $<
dangling: programs/dangling.c
	gcc $(CFLAGS) -o $@ $<
clean:
	rm -f heap_alias recursion dangling
