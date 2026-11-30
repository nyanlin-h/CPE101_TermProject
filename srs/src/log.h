#ifndef LOG_H
#define LOG_H
#include "card.h"
/* Owner: Nyan.  Appends one CSV row per review:
 * day,card_id,q,repetitions,interval,ease_factor,lapses
 * Writes a header row if the file is new/empty. Call AFTER sm2_update. */
int log_review(const char *path, int day, const Card *c, int q);
#endif
