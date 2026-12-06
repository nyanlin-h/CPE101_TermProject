#include <stdlib.h>
#include "queue.h"

/* qsort comparator over Card**: lowest EF first, then earliest due day, then lowest id */
int card_compare(const void *a, const void *b) {
    const Card *x = *(Card *const *)a;
    const Card *y = *(Card *const *)b;
    if (x->ease_factor < y->ease_factor) return -1;
    if (x->ease_factor > y->ease_factor) return 1;
    if (x->due_day != y->due_day) return (x->due_day < y->due_day) ? -1 : 1;
    if (x->id != y->id) return (x->id < y->id) ? -1 : 1;
    return 0;
}

int build_due_queue(const Deck *d, int today, Card ***out) {
    if (!out) return -1;
    *out = NULL;
    if (!d || d->count < 0 || (d->count > 0 && !d->cards)) return -1;

    int n = 0;
    for (int i = 0; i < d->count; i++)
        if (d->cards[i].due_day <= today) n++;
    if (n == 0) return 0;

    Card **q = malloc((size_t)n * sizeof *q);
    if (!q) return -1;

    int k = 0;
    for (int i = 0; i < d->count; i++)
        if (d->cards[i].due_day <= today) q[k++] = &d->cards[i];

    qsort(q, (size_t)n, sizeof *q, card_compare);
    *out = q;
    return n;
}
