CC     = gcc
SAN   ?= -fsanitize=address,undefined
CFLAGS = -std=c99 -Wall -Wextra -g $(SAN)
LIBS   = -lm
SRC    = src/deck.c src/sm2.c src/queue.c src/storage.c src/log.c src/import.c \
         src/ui.c src/compare.c src/cli.c src/sim.c src/stats.c src/main.c

all: srs

srs: $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Runs every test. Windows without sanitizers:  mingw32-make SAN=
test:
	$(CC) $(CFLAGS) -o test_sm2     tests/test_sm2.c     src/sm2.c $(LIBS)
	$(CC) $(CFLAGS) -o test_storage tests/test_storage.c src/storage.c
	$(CC) $(CFLAGS) -o test_deck    tests/test_deck.c    src/deck.c
	$(CC) $(CFLAGS) -o test_queue   tests/test_queue.c   src/queue.c src/deck.c
	$(CC) $(CFLAGS) -o test_log     tests/test_log.c     src/log.c
	$(CC) $(CFLAGS) -o test_import  tests/test_import.c  src/import.c src/deck.c
	$(CC) $(CFLAGS) -o test_ui      tests/test_ui.c      src/ui.c
	$(CC) $(CFLAGS) -o test_compare tests/test_compare.c src/compare.c src/deck.c src/sm2.c src/queue.c src/ui.c $(LIBS)
	./test_sm2
	./test_storage
	./test_deck
	./test_queue
	./test_log
	./test_import
	./test_ui
	./test_compare

# Checks every card line in the starter decks: one '|', non-empty sides, under 256 chars
check-deck:
	@awk -F'|' '/^#/ || /^[ \t]*$$/ {next} {n++} NF!=2 || $$1=="" || $$2=="" || length($$1)>255 || length($$2)>255 {print FILENAME": line "NR" is malformed"; bad=1} END {print n" cards checked"; exit bad}' data/seed_deck.txt data/demo_cards.txt

clean:
	rm -f srs test_sm2 test_storage test_deck test_queue test_log test_import test_ui test_compare *.o

.PHONY: all test check-deck clean
