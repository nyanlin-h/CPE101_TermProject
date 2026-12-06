// Parinwat Buarungsri
// 69070503483
// CPE101 project - cli

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cli.h"
#include "sim.h"
#include "sm2.h"
#include "queue.h"
#include "log.h"

#define LOG_FILE "reviews.csv"

// fgets only, no scanf
static int read_line(char *buf, int n) {
    if (!fgets(buf, n, stdin)) {
        buf[0] = '\0';
        return 0; // eof
    }
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

// ask until valid number, eof gives def
static int read_int(const char *msg, int lo, int hi, int def) {
    char b[64];
    while (1) {
        printf("%s", msg);
        if (!read_line(b, sizeof b)) return def;
        char *end;
        long v = strtol(b, &end, 10);
        if (end != b && *end == '\0' && v >= lo && v <= hi) return (int)v;
        printf("Bad input, try again.\n");
    }
}

static void review_session(Deck *d, int today) {
    Card **q = NULL;
    int n = build_due_queue(d, today, &q);
    if (n <= 0 || !q) {
        printf("No cards due today.\n");
        free(q);
        return;
    }
    printf("\n%d cards due. Type 0-5 for rating, or -1 to stop.\n", n);

    char tmp[8];
    int done = 0;
    for (int i = 0; i < n; i++) {
        Card *c = q[i];
        printf("\n[%d/%d] Q: %s\n", i + 1, n, c->prompt);
        printf("(press Enter to show answer)");
        if (!read_line(tmp, sizeof tmp)) break;
        printf("A: %s\n", c->answer);

        int r = read_int("Rating 0-5 (-1 = stop): ", -1, 5, -1);
        if (r == -1) break;

        sm2_update(c, r, today);
        log_review(LOG_FILE, today, c, r);
        printf("-> next in %d day(s), EF %.2f\n", c->interval, c->ease_factor);
        done++;
    }
    printf("\nSession end. Reviewed %d card(s).\n", done);
    free(q);
}

static void add_card(Deck *d) {
    char p[256], a[256];
    printf("Question: ");
    read_line(p, sizeof p);
    printf("Answer: ");
    read_line(a, sizeof a);
    if (p[0] == '\0' || a[0] == '\0') {
        printf("Empty text, not added.\n");
        return;
    }
    int id = deck_add(d, p, a);
    if (id < 0) printf("Add failed.\n");
    else printf("Added card id %d.\n", id);
}

static void run_sim(void) {
    printf("Learner type: 1 = good, 2 = hard, 3 = erratic\n");
    int t = read_int("Type: ", 1, 3, 1);
    int days = read_int("Days (1-365): ", 1, 365, 30);
    sim_run((LearnerType)(t - 1), 20, days, "sim_reviews.csv");
}

void cli_menu(Deck *d, int *today) {
    while (1) {
        printf("\n===== Spaced Repetition =====\n");
        printf("1. Review\n2. Add card\n3. Stats\n");
        printf("4. Skip days\n5. Simulate\n6. Quit\n");
        int c = read_int("Choose: ", 1, 6, 6);

        if (c == 1) review_session(d, *today);
        else if (c == 2) add_card(d);
        else if (c == 3) stats_show(d, *today);
        else if (c == 4) {
            int k = read_int("Skip how many days (1-365): ", 1, 365, 1);
            *today += k;
            printf("Now day %d.\n", *today);
        }
        else if (c == 5) run_sim();
        else break;
    }
}
