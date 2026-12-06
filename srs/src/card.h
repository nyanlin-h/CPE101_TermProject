#ifndef CARD_H
#define CARD_H
/* FROZEN INTERFACE - only the header owner should edit. Announce changes. */
#define TEXT_LEN 256

typedef struct {
    int   id;
    char  prompt[TEXT_LEN];
    char  answer[TEXT_LEN];
    int   repetitions;   /* n: consecutive successful reviews */
    int   interval;      /* I: days until next review */
    float ease_factor;   /* EF: starts at 2.5, floor 1.3 */
    int   due_day;       /* day index of next review */
    int   lapses;        /* number of times q < 3 */
    int   reviews;       /* total number of reviews (any q) */
} Card;

typedef struct {
    Card *cards;
    int   count;
    int   capacity;
    int   next_id;
} Deck;

#endif
