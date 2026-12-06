#include <stdio.h>
#include "log.h"

int log_review(const char *path, int day, const Card *c, int q) {
    if (!path || !c) return -1;
    FILE *fp = fopen(path, "a");
    if (!fp) return -1;

    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
        fprintf(fp, "day,card_id,q,repetitions,interval,ease_factor,lapses\n");

    fprintf(fp, "%d,%d,%d,%d,%d,%.2f,%d\n",
            day, c->id, q, c->repetitions, c->interval, c->ease_factor, c->lapses);

    return fclose(fp) == 0 ? 0 : -1;
}
