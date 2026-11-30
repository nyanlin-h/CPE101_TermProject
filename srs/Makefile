CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -g -fsanitize=address,undefined
SRC    = src/deck.c src/sm2.c src/queue.c src/storage.c src/log.c

all: srs

srs: $(SRC) src/main.c
	$(CC) $(CFLAGS) -o $@ $^

test:
	$(CC) $(CFLAGS) -o test_sm2 tests/test_sm2.c src/sm2.c -lm
	./test_sm2

clean:
	rm -f srs test_sm2 *.o

.PHONY: all test clean
