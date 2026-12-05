#ifndef STORAGE_H
#define STORAGE_H
#include "deck.h"
/* Owner: Jack.
 *
 * Binary deck file (.dat) layout:
 *   [DeckFileHeader][Card][Card]...[Card]
 *
 * Header: magic number, schema version, card count, next_id, checksum.
 *
 * deck_save: writes path.tmp first, then keeps the old file as path.bak,
 *            then renames path.tmp -> path. A crash mid-save never
 *            destroys the last good save.
 * deck_load: validates the header, checksum and every card. If path is
 *            corrupted, it tries path.bak automatically. The deck is only
 *            changed if loading fully succeeds.
 *
 * Return 0 ok, negative on error (see codes below).
 */

#define STORAGE_OK            0
#define STORAGE_ERR_ARGS     -1  /* NULL deck or path */
#define STORAGE_ERR_OPEN     -2  /* file missing or cannot be opened */
#define STORAGE_ERR_IO       -3  /* fread/fwrite/rename failed */
#define STORAGE_ERR_FORMAT   -4  /* wrong magic number or version */
#define STORAGE_ERR_CORRUPT  -5  /* bad checksum, truncated file or invalid card */
#define STORAGE_ERR_MEMORY   -6  /* malloc failed */

int deck_save(const Deck *d, const char *path);
int deck_load(Deck *d, const char *path);

#endif
