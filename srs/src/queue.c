#include <stdlib.h>
#include "queue.h"

/* TODO (Jack): filter + qsort. */
int build_due_queue(const Deck *d, int today, Card ***out) { (void)d; (void)today; if (out) *out = NULL; return 0; }
int card_compare(const void *a, const void *b) { (void)a; (void)b; return 0; }
