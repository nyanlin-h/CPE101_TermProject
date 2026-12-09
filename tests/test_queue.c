#include <stdio.h>
#include <stdlib.h>
#include "../src/deck.h"
#include "../src/queue.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

int main(void) {
    Deck *d = deck_create();
    for (int i = 0; i < 5; i++) deck_add(d, "q", "a");
    /* ids 1..5 */
    d->cards[0].ease_factor = 2.5f; d->cards[0].due_day = 3;   /* due, easy */
    d->cards[1].ease_factor = 1.8f; d->cards[1].due_day = 5;   /* due, hard but later */
    d->cards[2].ease_factor = 1.8f; d->cards[2].due_day = 2;   /* due, hard and earlier */
    d->cards[3].ease_factor = 2.0f; d->cards[3].due_day = 99;  /* not due */
    d->cards[4].ease_factor = 2.0f; d->cards[4].due_day = 10;  /* due exactly today */

    Card **q = NULL;
    int n = build_due_queue(d, 10, &q);
    CHECK(n == 4 && q != NULL, "four cards are due (due day equal to today counts)");
    if (n == 4 && q) {
        CHECK(q[0]->id == 3, "lowest EF with earliest due day comes first");
        CHECK(q[1]->id == 2, "same EF: later due day second");
        CHECK(q[2]->id == 5, "EF 2.0 next");
        CHECK(q[3]->id == 1, "highest EF last");
        CHECK(q[0] == &d->cards[2], "queue points into the deck, not copies");
    }
    free(q);

    /* tie on EF and due day: lowest id first */
    Deck *t = deck_create();
    deck_add(t, "a", "a"); deck_add(t, "b", "b");
    t->cards[0].due_day = 1; t->cards[1].due_day = 1;
    n = build_due_queue(t, 1, &q);
    CHECK(n == 2 && q[0]->id < q[1]->id, "full tie is broken by id");
    free(q);
    deck_free(t);

    q = (Card **)1;
    CHECK(build_due_queue(d, 0, &q) == 0 && q == NULL, "nothing due gives 0 and NULL");

    Deck *e = deck_create();
    CHECK(build_due_queue(e, 100, &q) == 0 && q == NULL, "empty deck gives 0");
    deck_free(e);

    CHECK(build_due_queue(NULL, 1, &q) == -1, "NULL deck is an error");
    CHECK(build_due_queue(d, 1, NULL) == -1, "NULL out pointer is an error");

    deck_free(d);
    if (fails) printf("%d queue test(s) FAILED\n", fails); else printf("All queue tests passed\n");
    return fails != 0;
}
