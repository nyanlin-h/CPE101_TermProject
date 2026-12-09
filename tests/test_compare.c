#include <stdio.h>
#include <string.h>
#include "../src/compare.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

int main(void) {
    /* repeatable: same inputs, same numbers */
    CompareStats a = compare_one(SCHED_SM2, LEARNER_GOOD, 20, 60, 5);
    CompareStats b = compare_one(SCHED_SM2, LEARNER_GOOD, 20, 60, 5);
    CHECK(a.reviews == b.reviews && a.forgotten == b.forgotten && a.final_retention == b.final_retention,
          "results are repeatable");

    /* a fixed schedule has a known workload: one review every k days for each card */
    CompareStats f3 = compare_one(SCHED_FIXED3, LEARNER_GOOD, 20, 90, 3);
    CHECK(f3.reviews == 20 * 30, "every-3-days: 30 reviews per card over 90 days");
    CompareStats f7 = compare_one(SCHED_FIXED7, LEARNER_GOOD, 20, 91, 3);
    CHECK(f7.reviews == 20 * 13, "every-7-days: 13 reviews per card over 91 days");

    /* SM-2 spaces reviews out, so a good learner needs far fewer than every 3 days */
    CompareStats sm = compare_one(SCHED_SM2, LEARNER_GOOD, 20, 90, 3);
    CHECK(sm.reviews < f3.reviews, "SM-2 needs fewer reviews than every 3 days for a good learner");
    CHECK(sm.reviews > 20, "SM-2 still reviews each card more than once");

    /* all numbers stay in range for every scheduler and learner */
    int ok = 1;
    for (int s = 0; s < SCHED_COUNT; s++)
        for (int t = 0; t < 3; t++) {
            CompareStats r = compare_one((SchedulerKind)s, (LearnerType)t, 10, 30, 2);
            if (r.forget_rate < 0 || r.forget_rate > 1 || r.final_retention < 0 || r.final_retention > 1 ||
                r.reviews < 0 || r.forgotten > r.reviews) ok = 0;
        }
    CHECK(ok, "rates and counts stay in range for every scheduler and learner");

    /* odd sizes do not crash */
    CompareStats e1 = compare_one(SCHED_SM2, LEARNER_HARD, 0, 0, 0);
    CHECK(e1.reviews >= 0, "zero sizes are clamped");
    CompareStats e2 = compare_one(SCHED_SM2, LEARNER_ERRATIC, 100000, 100000, 1);
    CHECK(e2.reviews >= 0, "huge sizes are clamped");

    CHECK(strcmp(compare_sched_name(SCHED_SM2), "SM-2") == 0, "scheduler names");

    /* the report writes both files with the right number of rows */
    remove("test_cmp_a.csv"); remove("test_cmp_b.csv");
    compare_run(5, 30, 2, "test_cmp_a.csv", "test_cmp_b.csv");
    int lines_a = 0, lines_b = 0, ch;
    FILE *f = fopen("test_cmp_a.csv", "r");
    if (f) { while ((ch = fgetc(f)) != EOF) if (ch == '\n') lines_a++; fclose(f); }
    f = fopen("test_cmp_b.csv", "r");
    if (f) { while ((ch = fgetc(f)) != EOF) if (ch == '\n') lines_b++; fclose(f); }
    CHECK(lines_a == 1 + 9, "summary csv has a header and 9 rows");
    CHECK(lines_b == 1 + 9 * 30, "daily csv has a header and 9 x 30 rows");
    remove("test_cmp_a.csv"); remove("test_cmp_b.csv");

    if (fails) printf("%d compare test(s) FAILED\n", fails); else printf("All compare tests passed\n");
    return fails != 0;
}
