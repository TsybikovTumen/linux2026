.PHONY: all test clean

all: move libmove.so

move: move.c
	$(CC) $(CFLAGS) -Wall -Wextra move.c -o move

libmove.so: move_so.c
	$(CC) $(CFLAGS) -Wall -Wextra -fPIC -shared move_so.c -o libmove.so

test: all
	sh test.sh

clean:
	rm -f move libmove.so
