# Spaced Repetition Knowledge Engine (SM-2) in C

Build: `make` | Test: `make test` | Clean: `make clean`

## Rules
- Only the header owner (Leeshin) edits `src/*.h`; announce any change.
- Each person edits only their own files.
- Fixed-size strings, day index (not real timestamps), no printf/scanf inside engine modules.

| Person | Files |
|---|---|
| Leeshin | card.h, deck.c/h, main.c, Makefile |
| PP | sm2.c/h, simulator |
| Jack | queue.c/h, storage.c/h |
| Nyan | CLI loop, log.c/h, stats |
| Salle | tests/, evidence, slides |

`make test` fails until `sm2_update` is implemented - intentional (tests first).
