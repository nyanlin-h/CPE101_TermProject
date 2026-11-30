#ifndef STORAGE_H
#define STORAGE_H
#include "deck.h"
/* Owner: xxxx.  Header: magic number, schema version, card count (checksum later).
 * Save writes path.tmp then rename()s over path. Return 0 ok, negative on error. */
int deck_save(const Deck *d, const char *path);
int deck_load(Deck *d, const char *path);
#endif
