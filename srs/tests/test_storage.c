/*
 * File    : test_storage.c
 * Author  : Jack (Binary Memory QA)
 * Purpose : Tests for storage.c - save/load round trip, missing file,
 *           corrupted file, truncated file, backup recovery.
 *
 * Build & run (from the srs folder):
 *   gcc -std=c99 -Wall -Wextra -g -fsanitize=address,undefined -o test_storage tests/test_storage.c src/storage.c
 *   ./test_storage
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/storage.h"

static int passed = 0, failed = 0;

#define CHECK(cond, msg) do { \
    if (cond) { passed++; printf("  PASS  %s\n", msg); } \
    else      { failed++; printf("  FAIL  %s  (line %d)\n", msg, __LINE__); } \
} while (0)

#define TEST_FILE "test_deck.dat"

/* Small helper deck, built by hand so this test does not depend on deck.c */
static Deck *make_deck(int n)
{
    Deck *d = calloc(1, sizeof *d);
    int i;
    d->capacity = (n > 0) ? n : 1;
    d->cards = calloc((size_t)d->capacity, sizeof *d->cards);
    for (i = 0; i < n; i++) {
        Card *c = &d->cards[i];
        c->id = i + 1;
        snprintf(c->prompt, TEXT_LEN, "Question %d", i + 1);
        snprintf(c->answer, TEXT_LEN, "Answer %d", i + 1);
        c->repetitions = i;
        c->interval    = i * 3;
        c->ease_factor = 2.5f - 0.1f * (float)i;
        c->due_day     = 10 + i;
        c->lapses      = i % 2;
    }
    d->count   = n;
    d->next_id = n + 1;
    return d;
}

static void free_deck(Deck *d)
{
    if (d) { free(d->cards); free(d); }
}

static void cleanup_files(void)
{
    remove(TEST_FILE);
    remove(TEST_FILE ".bak");
    remove(TEST_FILE ".tmp");
}

static int decks_equal(const Deck *a, const Deck *b)
{
    int i;
    if (a->count != b->count || a->next_id != b->next_id) return 0;
    for (i = 0; i < a->count; i++) {
        const Card *x = &a->cards[i], *y = &b->cards[i];
        if (x->id != y->id || strcmp(x->prompt, y->prompt) || strcmp(x->answer, y->answer) ||
            x->repetitions != y->repetitions || x->interval != y->interval ||
            x->ease_factor != y->ease_factor || x->due_day != y->due_day || x->lapses != y->lapses)
            return 0;
    }
    return 1;
}

/* Flip one byte somewhere in the file */
static void corrupt_byte(const char *path, long offset)
{
    FILE *fp = fopen(path, "r+b");
    int ch;
    if (!fp) return;
    fseek(fp, offset, SEEK_SET);
    ch = fgetc(fp);
    fseek(fp, offset, SEEK_SET);
    fputc(ch ^ 0xFF, fp);
    fclose(fp);
}

static void write_raw(const char *path, const char *bytes, size_t n)
{
    FILE *fp = fopen(path, "wb");
    if (!fp) return;
    fwrite(bytes, 1, n, fp);
    fclose(fp);
}

int main(void)
{
    Deck *orig, *loaded;
    int rc;

    cleanup_files();

    printf("Test 1: save and load gives the same deck\n");
    orig = make_deck(5);
    loaded = make_deck(0);
    CHECK(deck_save(orig, TEST_FILE) == STORAGE_OK, "save returns OK");
    CHECK(deck_load(loaded, TEST_FILE) == STORAGE_OK, "load returns OK");
    CHECK(decks_equal(orig, loaded), "loaded deck matches original");
    free_deck(loaded);

    printf("Test 2: empty deck\n");
    {
        Deck *empty = make_deck(0), *back = make_deck(3);
        CHECK(deck_save(empty, TEST_FILE) == STORAGE_OK, "save empty deck");
        CHECK(deck_load(back, TEST_FILE) == STORAGE_OK, "load empty deck");
        CHECK(back->count == 0, "count is 0 after load");
        free_deck(empty);
        free_deck(back);
    }
    cleanup_files();

    printf("Test 3: missing file\n");
    loaded = make_deck(2);
    rc = deck_load(loaded, "does_not_exist.dat");
    CHECK(rc == STORAGE_ERR_OPEN, "returns STORAGE_ERR_OPEN");
    CHECK(loaded->count == 2, "deck is left unchanged");
    free_deck(loaded);

    printf("Test 4: NULL arguments\n");
    CHECK(deck_save(NULL, TEST_FILE) == STORAGE_ERR_ARGS, "save(NULL deck)");
    CHECK(deck_save(orig, NULL) == STORAGE_ERR_ARGS, "save(NULL path)");
    CHECK(deck_load(NULL, TEST_FILE) == STORAGE_ERR_ARGS, "load(NULL deck)");

    printf("Test 5: corrupted card data, no backup\n");
    deck_save(orig, TEST_FILE);
    corrupt_byte(TEST_FILE, 40);       /* inside the first card */
    loaded = make_deck(2);
    rc = deck_load(loaded, TEST_FILE);
    CHECK(rc == STORAGE_ERR_CORRUPT, "returns STORAGE_ERR_CORRUPT");
    CHECK(loaded->count == 2, "deck is left unchanged");
    free_deck(loaded);
    cleanup_files();

    printf("Test 6: wrong file type\n");
    write_raw(TEST_FILE, "hello this is not a deck file at all", 36);
    loaded = make_deck(0);
    CHECK(deck_load(loaded, TEST_FILE) == STORAGE_ERR_FORMAT, "returns STORAGE_ERR_FORMAT");
    free_deck(loaded);
    cleanup_files();

    printf("Test 7: truncated and empty files\n");
    deck_save(orig, TEST_FILE);
    {
        /* keep only the first 100 bytes */
        FILE *fp = fopen(TEST_FILE, "rb");
        char buf[100];
        size_t n = fread(buf, 1, sizeof buf, fp);
        fclose(fp);
        write_raw(TEST_FILE, buf, n);
    }
    remove(TEST_FILE ".bak");
    loaded = make_deck(0);
    CHECK(deck_load(loaded, TEST_FILE) == STORAGE_ERR_CORRUPT, "truncated file rejected");
    write_raw(TEST_FILE, "", 0);
    CHECK(deck_load(loaded, TEST_FILE) == STORAGE_ERR_CORRUPT, "empty file rejected");
    free_deck(loaded);
    cleanup_files();

    printf("Test 8: backup is used when the main file is corrupted\n");
    deck_save(orig, TEST_FILE);                 /* first save */
    orig->cards[0].interval = 99;
    deck_save(orig, TEST_FILE);                 /* second save, first becomes .bak */
    corrupt_byte(TEST_FILE, 40);
    loaded = make_deck(0);
    CHECK(deck_load(loaded, TEST_FILE) == STORAGE_OK, "load falls back to .bak");
    CHECK(loaded->count == 5 && loaded->cards[0].interval == 0, "got the older backup data");
    free_deck(loaded);
    cleanup_files();

    printf("Test 9: no .tmp file is left behind\n");
    deck_save(orig, TEST_FILE);
    {
        FILE *fp = fopen(TEST_FILE ".tmp", "rb");
        CHECK(fp == NULL, "test_deck.dat.tmp does not exist");
        if (fp) fclose(fp);
    }
    cleanup_files();

    free_deck(orig);

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
