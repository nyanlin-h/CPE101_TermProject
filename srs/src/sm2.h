#ifndef SM2_H
#define SM2_H
#include "card.h"
/* Owner: PP.  q in 0..5.  Updates repetitions, interval, ease_factor, due_day, lapses. */
void sm2_update(Card *c, int q, int today);
#endif
