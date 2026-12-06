// Parinwat Buarungsri
// 69070503483
// CPE101 project - main

#include <stdio.h>
#include <time.h>
#include "cli.h"

#define DECK_FILE "deck.dat"

int main() {
    Deck *d = storage_load(DECK_FILE);
    if (!d) {
        printf("No deck file (or bad file), starting new deck.\n");
        d = deck_create();
        if (!d) return 1;
    }

    int today = (int)(time(NULL) / 86400); // day index

    cli_menu(d, &today);

    if (storage_save(d, DECK_FILE) != 0)
        printf("Warning: save failed!\n");
    else
        printf("Saved. Bye!\n");

    deck_free(d);
    return 0;
}
