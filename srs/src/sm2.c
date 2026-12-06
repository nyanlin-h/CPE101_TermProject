/*
 * File    : sm2.c
 * Project : Spaced Repetition Knowledge Engine (SM-2) in C - Group 21
 * Author  : kaweerat
 * Student ID: 69070503478
 * Purpose : SM-2 scheduling engine (no input/output code)
 */
#include <math.h>
#include <stddef.h>
#include "sm2.h"

double sm2_next_ef(double ef, int q)
{
    double d = 5.0 - q;
    double next = ef + (0.1 - d * (0.08 + d * 0.02));
    return (next < SM2_MIN_EF) ? SM2_MIN_EF : next;
}

int sm2_update(Card *card, int q, int today)
{
    if (card == NULL || q < 0 || q > 5)
        return -1;

    card->reviews++;

    if (q < 3) {
        /* Recall lapse: เริ่มใหม่ ไม่เปลี่ยน EF */
        card->repetitions = 0;
        card->interval    = 1;
        card->lapses++;
    } else {
        int n = card->repetitions;
        if (n == 0)
            card->interval = 1;
        else if (n == 1)
            card->interval = 6;
        else /* ใช้ EF เดิมคำนวณ interval ก่อนปรับ EF
              * ease_factor เป็น float จึงแปลงเป็น double ก่อนคูณ
              * และลบ 1e-4 กันความคลาดเคลื่อนของ float ตอน ceil */
            card->interval = (int)ceil((double)card->interval * (double)card->ease_factor - 1e-4);

        card->repetitions = n + 1;
        card->ease_factor = (float)sm2_next_ef((double)card->ease_factor, q);
    }

    card->due_day = today + card->interval;
    return 0;
}
