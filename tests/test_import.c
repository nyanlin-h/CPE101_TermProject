#include <stdio.h>
#include "../src/import.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

int main(void) {
    const char *path = "test_import_tmp.txt";
    FILE *f = fopen(path, "w");
    if (!f) { printf("cannot write temp file\n"); return 1; }
    fputs("# comment line\n"
          "What is 1+1?|2\n"
          "\n"
          "  Spaces around  |  are trimmed  \r\n"
          "No separator here\n"
          "Two|bars|here\n"
          "|empty prompt\n"
          "empty answer|\n"
          "Last line without newline|ok", f);
    fclose(f);

    Deck *d = deck_create();
    int skipped = -1;
    int added = deck_import_text(d, path, &skipped);
    CHECK(added == 3, "three valid cards imported");
    CHECK(skipped == 4, "four malformed lines skipped");
    CHECK(d->count == 3, "deck holds three cards");
    CHECK(d->count == 3 && d->cards[1].prompt[0] == 'S' && d->cards[1].answer[0] == 'a', "spaces are trimmed");

    /* importing the same file again adds nothing: duplicates are skipped */
    added = deck_import_text(d, path, &skipped);
    CHECK(added == 0 && d->count == 3, "re-import adds no duplicates");
    CHECK(skipped == 7, "duplicates are counted as skipped");

    CHECK(deck_import_text(d, "does_not_exist.txt", NULL) == -1, "missing file returns -1");
    CHECK(deck_import_text(NULL, path, NULL) == -1, "NULL deck returns -1");
    deck_free(d);

    /* the real starter deck loads completely */
    Deck *s = deck_create();
    added = deck_import_text(s, "data/seed_deck.txt", &skipped);
    if (added >= 0) CHECK(skipped == 0 && added == s->count, "seed deck loads with no rejected lines");
    deck_free(s);

    remove(path);
    if (fails) printf("%d import test(s) FAILED\n", fails); else printf("All import tests passed\n");
    return fails != 0;
}
