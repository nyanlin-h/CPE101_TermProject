#include <stdio.h>
#include <math.h>
#include "../src/sm2.h"

/* Hand-computed expectations from the proposal's SM-2 rules. Owner: Salle. */
static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } } while (0)
static int feq(float a, float b) { return fabsf(a - b) < 0.001f; }
static Card fresh(void) { Card c = {0}; c.ease_factor = 2.5f; return c; }

int main(void) {
    Card c = fresh();
    int expect[4] = {1, 6, 15, 38};
    for (int i = 0; i < 4; i++) {
        sm2_update(&c, 4, 0);
        CHECK(c.interval == expect[i], "q=4 x4 gives intervals 1,6,15,38");
    }
    CHECK(feq(c.ease_factor, 2.5f), "q=4 leaves EF unchanged");

    c = fresh(); sm2_update(&c, 5, 0);
    CHECK(feq(c.ease_factor, 2.6f), "q=5 raises EF by 0.10");

    c = fresh(); sm2_update(&c, 3, 0);
    CHECK(feq(c.ease_factor, 2.36f), "q=3 lowers EF by 0.14");

    c = fresh(); sm2_update(&c, 4, 0); sm2_update(&c, 4, 1); sm2_update(&c, 2, 7);
    CHECK(c.repetitions == 0 && c.interval == 1 && c.lapses == 1, "lapse resets n and I");
    CHECK(c.due_day == 8, "lapse is due tomorrow");

    c = fresh();
    for (int i = 0; i < 30; i++) sm2_update(&c, 3, 0);
    CHECK(c.ease_factor >= 1.3f - 0.001f, "EF floor is 1.3");

    if (fails) printf("%d test(s) FAILED\n", fails); else printf("All SM-2 tests passed\n");
    return fails != 0;
}
