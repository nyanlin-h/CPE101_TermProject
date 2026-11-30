#ifndef QUEUE_H
#define QUEUE_H
#include "deck.h"
/* Owner: Jack.  Returns number of due cards (due_day <= today).
 * *out is a malloc'd array of pointers into the deck, sorted by lowest EF then earliest due_day.
 * Caller frees *out (not the cards). Returns 0 and *out = NULL if nothing due, -1 on error. */
int build_due_queue(const Deck *d, int today, Card ***out);
int card_compare(const void *a, const void *b); /* qsort comparator over Card** */
#endif
