#include "sm2.h"

/* TODO (xx): implement SM-2 per proposal section 3.2.
 * q < 3: repetitions = 0, interval = 1, EF unchanged, lapses++
 * q >= 3: n==0 -> 1; n==1 -> 6; n>=2 -> ceil(prev_interval * EF) (use EF BEFORE update)
 *         then n++, EF' = max(1.3, EF + 0.1 - (5-q)*(0.08 + (5-q)*0.02))
 * due_day = today + interval */
void sm2_update(Card *c, int q, int today) { (void)c; (void)q; (void)today; }
