/*
 * File    : test_sm2.c
 * Author  : kaweerat
 * Student ID: 69070503478
 * Purpose : unit tests for the SM-2 engine
 */
#include <stdio.h>
#include <math.h>
#include "../src/sm2.h"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
#define NEAR(a, b) (fabs((a) - (b)) < 1e-5)

static Card fresh(void)
{
    Card c = {0};
    c.ease_factor = SM2_DEFAULT_EF;
    return c;
}

int main(void)
{
    /* q=4 สี่ครั้ง -> 1, 6, 15, 38 และ EF คงที่ 2.5 */
    Card c = fresh();
    int expect[4] = {1, 6, 15, 38};
    for (int i = 0; i < 4; i++) {
        sm2_update(&c, 4, 0);
        CHECK(c.interval == expect[i]);
        CHECK(NEAR(c.ease_factor, 2.5));
    }

    /* q=5 -> +0.10, q=3 -> -0.14 */
    c = fresh(); sm2_update(&c, 5, 0); CHECK(NEAR(c.ease_factor, 2.6));
    c = fresh(); sm2_update(&c, 3, 0); CHECK(NEAR(c.ease_factor, 2.36));

    /* q<3 -> reset, EF คงเดิม, lapses เพิ่ม */
    c = fresh(); sm2_update(&c, 4, 0); sm2_update(&c, 4, 1);
    sm2_update(&c, 2, 7);
    CHECK(c.repetitions == 0 && c.interval == 1 && c.lapses == 1);
    CHECK(NEAR(c.ease_factor, 2.5));
    CHECK(c.due_day == 8);

    /* EF ไม่ต่ำกว่า 1.3 */
    c = fresh();
    for (int i = 0; i < 30; i++) sm2_update(&c, 3, 0);
    CHECK(c.ease_factor >= 1.3f);

    /* float EF: 10 x 2.7f ต้องได้ 27 ไม่ใช่ 28 */
    c = fresh(); c.repetitions = 2; c.interval = 10; c.ease_factor = 2.7f;
    sm2_update(&c, 4, 0); CHECK(c.interval == 27);

    /* input ผิด */
    CHECK(sm2_update(NULL, 4, 0) == -1);
    CHECK(sm2_update(&c, 6, 0) == -1);
    CHECK(sm2_update(&c, -1, 0) == -1);

    printf(fails ? "%d test(s) failed\n" : "All SM-2 tests passed\n", fails);
    return fails != 0;
}
