// Parinwat Buarungsri
// 69070503483
// CPE101 project - stats

#include <stdio.h>
#include "cli.h"

void stats_show(Deck *d, int today) {
    int due = 0, reviews = 0, lapses = 0;
    double ef_sum = 0;

    for (int i = 0; i < d->count; i++) {
        Card *c = &d->cards[i];
        if (c->due_day <= today) due++;
        ef_sum += c->ease_factor;
        reviews += c->reviews;
        lapses += c->lapses;
    }

    printf("\n--- Stats (day %d) ---\n", today);
    printf("Total cards: %d\n", d->count);
    printf("Due today:   %d\n", due);
    if (d->count > 0) printf("Average EF:  %.2f\n", ef_sum / d->count);
    else printf("Average EF:  -\n");
    if (reviews > 0)
        printf("Recall rate: %.1f%% (%d reviews)\n",
               100.0 * (reviews - lapses) / reviews, reviews);
    else printf("Recall rate: - (no reviews yet)\n");
}
