#include <stdlib.h>
#include <string.h>
#include "deck.h"

#define INITIAL_CAPACITY 8

Deck *deck_create(void) {
    Deck *d = calloc(1, sizeof *d);
    if (!d) return NULL;
    d->cards = malloc(INITIAL_CAPACITY * sizeof *d->cards);
    if (!d->cards) { free(d); return NULL; }
    d->capacity = INITIAL_CAPACITY;
    d->next_id = 1;
    return d;
}

void deck_free(Deck *d) {
    if (!d) return;
    free(d->cards);
    free(d);
}

int deck_add(Deck *d, const char *prompt, const char *answer) {
    if (!d || !prompt || !answer) return -1;

    if (d->count >= d->capacity) {
        if (d->capacity > 1000000) return -1;           /* sanity limit */
        int new_cap = d->capacity > 0 ? d->capacity * 2 : INITIAL_CAPACITY;
        Card *tmp = realloc(d->cards, (size_t)new_cap * sizeof *tmp);
        if (!tmp) return -1;                            /* old array is still valid */
        d->cards = tmp;
        d->capacity = new_cap;
    }

    Card *c = &d->cards[d->count];
    memset(c, 0, sizeof *c);
    strncpy(c->prompt, prompt, TEXT_LEN - 1);
    strncpy(c->answer, answer, TEXT_LEN - 1);
    c->id = d->next_id++;
    c->ease_factor = 2.5f;
    c->due_day = 0;                                     /* due immediately */
    d->count++;
    return c->id;
}

int deck_remove(Deck *d, int id) {
    if (!d) return -1;
    for (int i = 0; i < d->count; i++) {
        if (d->cards[i].id == id) {
            memmove(&d->cards[i], &d->cards[i + 1],
                    (size_t)(d->count - i - 1) * sizeof *d->cards);
            d->count--;
            return 0;
        }
    }
    return -1;
}

Card *deck_find(Deck *d, int id) {
    if (!d) return NULL;
    for (int i = 0; i < d->count; i++)
        if (d->cards[i].id == id) return &d->cards[i];
    return NULL;
}
