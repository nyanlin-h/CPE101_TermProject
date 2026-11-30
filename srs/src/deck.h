#ifndef DECK_H
#define DECK_H
#include "card.h"
/* Owner: Leeshin */
Deck *deck_create(void);
void  deck_free(Deck *d);
int   deck_add(Deck *d, const char *prompt, const char *answer); /* new id, -1 on error */
int   deck_remove(Deck *d, int id);                              /* 0 ok, -1 not found */
Card *deck_find(Deck *d, int id);                                /* NULL if not found */
#endif
