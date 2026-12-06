// Parinwat Buarungsri
// 69070503483
// assumed interfaces from other modules - fix to match the real ones
// (split these into deck.h, sm2.h, queue.h, storage.h, log.h)

#ifndef INTERFACES_ASSUMED_H
#define INTERFACES_ASSUMED_H

// deck.h
typedef struct {
    int id;
    char prompt[256];
    char answer[256];
    int repetitions;     // n
    int interval;        // I (days)
    double ease_factor;  // EF
    int due_day;         // day index
    int lapses;          // times forgot
    int reviews;         // total reviews
} Card;

typedef struct {
    Card *cards;
    int count;
    int capacity;
} Deck;

Deck *deck_create();
int deck_add(Deck *d, const char *prompt, const char *answer); // returns new id
int deck_remove(Deck *d, int id);
Card *deck_find(Deck *d, int id);
void deck_free(Deck *d);

// sm2.h
void sm2_update(Card *c, int q, int today);

// queue.h  (caller frees the returned array, not the cards)
Card **queue_build(Deck *d, int today, int *n);

// storage.h
Deck *storage_load(const char *path);   // NULL if fail
int storage_save(Deck *d, const char *path); // 0 = ok

// log.h
void log_review(const char *path, int today, const Card *c, int q);

#endif
