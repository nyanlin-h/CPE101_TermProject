#include <stdio.h>
#include <string.h>
#include "../src/log.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)
#define PATH "test_log_tmp.csv"

static int read_lines(char lines[][128], int max) {
    FILE *f = fopen(PATH, "r");
    int n = 0;
    if (!f) return -1;
    while (n < max && fgets(lines[n], 128, f)) { lines[n][strcspn(lines[n], "\r\n")] = '\0'; n++; }
    fclose(f);
    return n;
}

int main(void) {
    remove(PATH);
    Card c = {0};
    c.id = 7; c.repetitions = 2; c.interval = 6; c.ease_factor = 2.36f; c.lapses = 1;

    CHECK(log_review(PATH, 5, &c, 4) == 0, "first log call succeeds");
    c.id = 8; c.repetitions = 0; c.interval = 1; c.ease_factor = 2.5f; c.lapses = 2;
    CHECK(log_review(PATH, 6, &c, 1) == 0, "second log call succeeds");

    char lines[8][128];
    int n = read_lines(lines, 8);
    CHECK(n == 3, "file has a header and two rows");
    if (n == 3) {
        CHECK(strcmp(lines[0], "day,card_id,q,repetitions,interval,ease_factor,lapses") == 0, "header is correct");
        CHECK(strcmp(lines[1], "5,7,4,2,6,2.36,1") == 0, "first row is correct");
        CHECK(strcmp(lines[2], "6,8,1,0,1,2.50,2") == 0, "second row is correct");
    }

    CHECK(log_review("no_such_folder/x.csv", 1, &c, 3) == -1, "unwritable path returns -1");
    CHECK(log_review(NULL, 1, &c, 3) == -1, "NULL path returns -1");
    CHECK(log_review(PATH, 1, NULL, 3) == -1, "NULL card returns -1");

    remove(PATH);
    if (fails) printf("%d log test(s) FAILED\n", fails); else printf("All log tests passed\n");
    return fails != 0;
}
