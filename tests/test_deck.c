#include <stdio.h>
#include <string.h>
#include "../src/deck.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

int main(void) {
    Deck *d = deck_create();
    CHECK(d != NULL, "deck_create returns a deck");
    CHECK(d && d->count == 0, "new deck is empty");

    int a = deck_add(d, "Q1", "A1"), b = deck_add(d, "Q2", "A2"), c = deck_add(d, "Q3", "A3");
    CHECK(a > 0 && b > a && c > b, "ids are positive and increasing");
    CHECK(d->count == 3, "count is 3");
    Card *x = deck_find(d, b);
    CHECK(x && strcmp(x->prompt, "Q2") == 0 && strcmp(x->answer, "A2") == 0, "find returns the right card");
    CHECK(x && x->ease_factor == 2.5f && x->repetitions == 0 && x->interval == 0 &&
          x->lapses == 0 && x->reviews == 0 && x->due_day == 0, "new card has starting values");

    /* growth beyond the initial capacity */
    for (int i = 0; i < 500; i++) deck_add(d, "bulk", "bulk");
    CHECK(d->count == 503 && d->capacity >= 503, "deck grows without a fixed limit");
    CHECK(deck_find(d, a) && strcmp(deck_find(d, a)->prompt, "Q1") == 0, "old cards survive realloc");

    /* removal */
    CHECK(deck_remove(d, b) == 0, "remove existing card");
    CHECK(deck_find(d, b) == NULL, "removed card is gone");
    CHECK(d->count == 502, "count drops by one");
    CHECK(deck_find(d, a) && deck_find(d, c), "neighbours are intact");
    CHECK(d->cards[0].id == a && d->cards[1].id == c, "order is kept after removal");
    CHECK(deck_remove(d, b) == -1, "removing twice reports not found");
    CHECK(deck_remove(d, 999999) == -1, "removing unknown id reports not found");
    int n = deck_add(d, "after", "x");
    CHECK(n > d->cards[d->count - 2].id, "ids are not reused after a removal");
    CHECK(deck_remove(d, a) == 0 && d->cards[0].id == c, "remove first card");
    CHECK(deck_remove(d, n) == 0, "remove last card");

    /* long text is cut safely */
    char longtext[600];
    memset(longtext, 'x', sizeof longtext - 1);
    longtext[sizeof longtext - 1] = '\0';
    int l = deck_add(d, longtext, longtext);
    Card *lc = deck_find(d, l);
    CHECK(lc && strlen(lc->prompt) == TEXT_LEN - 1 && strlen(lc->answer) == TEXT_LEN - 1,
          "over-long text is truncated and terminated");

    /* bad arguments */
    CHECK(deck_add(NULL, "a", "b") == -1, "add to NULL deck fails");
    CHECK(deck_add(d, NULL, "b") == -1, "add NULL prompt fails");
    CHECK(deck_add(d, "a", NULL) == -1, "add NULL answer fails");
    CHECK(deck_find(NULL, 1) == NULL, "find in NULL deck gives NULL");
    CHECK(deck_remove(NULL, 1) == -1, "remove from NULL deck fails");
    deck_free(NULL);

    deck_free(d);
    if (fails) printf("%d deck test(s) FAILED\n", fails); else printf("All deck tests passed\n");
    return fails != 0;
}
