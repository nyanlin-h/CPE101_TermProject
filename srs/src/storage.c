#include <stdio.h>
#include "storage.h"

/* TODO (Jack): fwrite/fread with header validation. Never fwrite pointers. */
int deck_save(const Deck *d, const char *path) { (void)d; (void)path; return -1; }
int deck_load(Deck *d, const char *path) { (void)d; (void)path; return -1; }
