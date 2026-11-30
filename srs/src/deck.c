#include <stdlib.h>
#include <string.h>
#include "deck.h"

/* TODO (Leeshin): implement with malloc/realloc/free. Stubs compile but do nothing. */
Deck *deck_create(void) { return NULL; }
void  deck_free(Deck *d) { (void)d; }
int   deck_add(Deck *d, const char *prompt, const char *answer) { (void)d; (void)prompt; (void)answer; return -1; }
int   deck_remove(Deck *d, int id) { (void)d; (void)id; return -1; }
Card *deck_find(Deck *d, int id) { (void)d; (void)id; return NULL; }
