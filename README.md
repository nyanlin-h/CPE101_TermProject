# Spaced Repetition Knowledge Engine (SM-2) in C

Build: `make` | Test: `make test` | Clean: `make clean`



| Person | Files |
|---|---|
| Leeshin | card.h, deck.c/h, main.c, Makefile |
| PP | sm2.c/h, simulator |
| Jack | queue.c/h, storage.c/h |
| Nyan | CLI loop, log.c/h, stats |
| Salle | tests/, evidence, slides |

`make test` fails until `sm2_update` is implemented - intentional (tests first).
