// Parinwat Buarungsri
// 69070503483
// CPE101 project - main

#include <stdio.h>
#include <time.h>
#include "cli.h"
#include "deck.h"
#include "storage.h"

#define DECK_FILE "deck.dat"

int main(void) {
    Deck *d = deck_create();
    if (!d) return 1;

    // deck_load leaves d untouched (empty) if it fails
    if (deck_load(d, DECK_FILE) != STORAGE_OK)
        printf("No deck file (or bad file), starting new deck.\n");

    int today = (int)(time(NULL) / 86400); // day index

    cli_menu(d, &today);

    if (deck_save(d, DECK_FILE) != STORAGE_OK)
        printf("Warning: save failed!\n");
    else
        printf("Saved. Bye!\n");

    deck_free(d);
    return 0;
}
