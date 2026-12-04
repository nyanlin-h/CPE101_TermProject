/*
 * File    : sm2.h
 * Project : Spaced Repetition Knowledge Engine (SM-2) in C - Group 21
 * Author  : kaweerat
 * Student ID: 69070503478
 * Purpose : SM-2 scheduling engine (no input/output code)
 */
#ifndef SM2_H
#define SM2_H

#include "card.h"   /* struct Card: repetitions, interval, ease_factor, due_day, lapses */

#define SM2_MIN_EF      1.3
#define SM2_DEFAULT_EF  2.5

/* คำนวณค่า EF ใหม่จากค่า EF เดิมและคะแนน q (0-5) */
double sm2_next_ef(double ef, int q);

/* อัปเดตการ์ดหลังทบทวน: repetitions, interval, ease_factor, due_day, lapses
 * q ต้องอยู่ระหว่าง 0-5, today = day index ปัจจุบัน
 * คืน 0 ถ้าสำเร็จ, -1 ถ้า card เป็น NULL หรือ q ไม่ถูกต้อง */
int sm2_update(Card *card, int q, int today);

#endif
