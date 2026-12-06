// Parinwat Buarungsri
// 69070503483
// CPE101 project - simulator

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "sim.h"
#include "sm2.h"
#include "queue.h"
#include "log.h"

// strength: bigger = remembers longer
static double strength(LearnerType t) {
    if (t == LEARNER_GOOD) return 3.0;
    if (t == LEARNER_HARD) return 0.7;
    // erratic: random each time
    return 0.3 + 2.7 * ((double)rand() / RAND_MAX);
}

// forgetting curve: p = e^(-elapsed / S)
static double recall_prob(const Card *c, int today, LearnerType t) {
    int last = c->due_day - c->interval; // last review day
    int elapsed = today - last;
    if (elapsed < 0) elapsed = 0;
    int base = c->interval > 0 ? c->interval : 1;
    double s = base * strength(t);
    return exp(-(double)elapsed / s);
}

// turn recall result into rating 0-5
static int pick_rating(double p) {
    double r = (double)rand() / RAND_MAX;
    if (r < p) {
        // remembered -> 3..5, higher p = easier
        if (p > 0.85) return 5;
        if (p > 0.6) return 4;
        return 3;
    }
    // forgot -> 0..2
    return rand() % 3;
}

static const char *type_name(LearnerType t) {
    if (t == LEARNER_GOOD) return "good";
    if (t == LEARNER_HARD) return "hard";
    return "erratic";
}

void sim_run(LearnerType type, int ncards, int days, const char *logpath) {
    srand((unsigned)time(NULL));

    Deck *d = deck_create();
    if (!d) {
        printf("Sim: cant make deck.\n");
        return;
    }
    for (int i = 0; i < ncards; i++) {
        char p[32], a[32];
        sprintf(p, "Sim Q%d", i + 1);
        sprintf(a, "Sim A%d", i + 1);
        deck_add(d, p, a);
    }

    int start = 0; // fake day index
    printf("\nSim: %s learner, %d cards, %d days\n", type_name(type), ncards, days);
    printf("day  reviewed  forgot  avg_interval\n");

    int total = 0, total_forgot = 0;
    for (int day = start; day < start + days; day++) {
        Card **q = NULL;
        int n = build_due_queue(d, day, &q);
        if (n < 0) n = 0;
        int forgot = 0;

        for (int i = 0; i < n; i++) {
            Card *c = q[i];
            double p = (c->reviews == 0) ? 1.0 : recall_prob(c, day, type);
            int r = pick_rating(p);
            if (r < 3) forgot++;
            sm2_update(c, r, day);
            log_review(logpath, day, c, r);
        }
        free(q);

        double sum = 0;
        for (int i = 0; i < d->count; i++) sum += d->cards[i].interval;
        printf("%3d  %8d  %6d  %12.1f\n", day - start + 1, n, forgot,
               d->count ? sum / d->count : 0.0);

        total += n;
        total_forgot += forgot;
    }

    printf("Total reviews: %d, forgot: %d", total, total_forgot);
    if (total > 0) printf(" (%.1f%%)", 100.0 * total_forgot / total);
    printf("\nLog saved to %s\n", logpath);

    deck_free(d);
}
