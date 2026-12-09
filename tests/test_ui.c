#include <stdio.h>
#include <string.h>
#include "../src/ui.h"

static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

int main(void) {
    CHECK(ui_vlen("hello") == 5, "plain width");
    CHECK(ui_vlen("") == 0, "empty width");
    CHECK(ui_vlen("\033[1;32mhi\033[0m") == 2, "colour codes take no width");
    CHECK(ui_vlen("\xe0\xb8\xaa\xe0\xb8\xa7\xe0\xb8\xb1\xe0\xb8\xaa\xe0\xb8\x94\xe0\xb8\xb5") == 4,
          "Thai marks take no width (6 code points, 4 columns)");
    CHECK(ui_vlen("\xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e") == 6, "wide characters take two columns");

    char out[64];
    ui_truncate("short", 10, out, sizeof out);
    CHECK(strcmp(out, "short") == 0, "short text is unchanged");
    ui_truncate("abcdefghij", 6, out, sizeof out);
    CHECK(strcmp(out, "abc...") == 0, "long text is cut with an ellipsis");
    ui_truncate("abcdef", 6, out, sizeof out);
    CHECK(strcmp(out, "abcdef") == 0, "text exactly at the limit is kept");
    ui_truncate("abcdefghij", 2, out, sizeof out);
    CHECK(ui_vlen(out) <= 3, "tiny limits do not overflow");
    ui_truncate("\xe0\xb8\xaa\xe0\xb8\xa7\xe0\xb8\xb1\xe0\xb8\xaa\xe0\xb8\x94\xe0\xb8\xb5 abcdefghijkl", 8, out, sizeof out);
    CHECK(ui_vlen(out) <= 8, "mixed Thai text fits the limit");

    char bar[256];
    ui_bar_str(bar, sizeof bar, 0.5, 10, "");
    CHECK(ui_vlen(bar) == 10, "bar is exactly the requested width");
    ui_bar_str(bar, sizeof bar, 2.0, 10, "");
    CHECK(ui_vlen(bar) == 10, "bar clamps values above 1");
    ui_bar_str(bar, sizeof bar, -1.0, 10, "");
    CHECK(ui_vlen(bar) == 10, "bar clamps values below 0");

    if (fails) printf("%d ui test(s) FAILED\n", fails); else printf("All ui tests passed\n");
    return fails != 0;
}
