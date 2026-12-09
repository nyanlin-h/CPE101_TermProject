# What was added (version 3)

## Check against the project proposal

| Proposal item | Before | Now |
|---|---|---|
| SM-2 scheduling (interval, repetitions, EF) | Done | Done |
| Dynamic deck, no fixed capacity | Done | Done |
| Due-card filter and priority sort | Done | Done |
| Binary save/load with header, checksum and backup | Done | Done |
| Interactive review sessions | Done | Done, redesigned |
| **Importing study decks** | Function existed but no way to use it | **Menu option 5, with duplicate detection** |
| **Basic deck CRUD** | Add only | **List and delete added** |
| **Save after each session** | Only on quit | **Saved after every review session, add, delete and import** |
| Date simulation utilities | Done (skip days) | Done |
| Simulated learners (high-retention, struggling, erratic) | Done | Done, clearer output |
| Edge-case tests | SM-2 and storage only | **Added deck, queue, log, import and ui tests** |
| Memory-leak verification | Manual | Every test and every scripted session runs under AddressSanitizer with no findings |

Not part of the proposal and still optional: own merge sort with benchmark.

## Scheduler comparison (new)
- New `compare.c/h`, reached from menu option 8, then 4
- Compares SM-2 with a fixed 3-day and a fixed 7-day schedule for the good, struggling and erratic learners
- Uses its own hidden memory model, independent of the scheduler, so SM-2 is not favoured by construction
- Repeatable: fixed random seeds, average of 10 trials
- Writes `comparison.csv` (summary) and `comparison_daily.csv` (reviews per day) for graphs
- Tested in `tests/test_compare.c`

Default run (30 cards, 90 days):

| Learner | Scheduler | Reviews per card | Retention on last day |
|---|---|---|---|
| Good | SM-2 | 11 | 84% |
| Good | Every 3 days | 30 | 100% |
| Good | Every 7 days | 13 | 63% |
| Struggling | SM-2 | 31 | 70% |
| Struggling | Every 3 days | 30 | 36% |
| Struggling | Every 7 days | 13 | 2% |
| Erratic | SM-2 | 17 | 79% |
| Erratic | Every 3 days | 30 | 94% |
| Erratic | Every 7 days | 13 | 25% |

SM-2 does not beat every schedule on every measure: reviewing every 3 days keeps retention
higher for learners who remember well, but costs far more reviews. SM-2 is clearly better than
the 7-day schedule at a similar workload, and for the struggling learner it is better than both.

## Polished terminal
- New `ui.c/h`: boxes, colours, progress bars, wrapped text, UTF-8 and Thai aware widths
- Screens redesigned: menu with due count, review with progress bar, session summary,
  card list table, statistics with bars, simulator tables
- Colours and clearing only in a real terminal; `NO_COLOR`, `SRS_COLOR`, `SRS_ASCII` switches
- Plain ASCII output when piped, so recordings and grading scripts stay readable

## Changed files
- New: `ui.c/h`, `import.c/h` (now with duplicate detection), `build.bat`, tests for deck, queue, log, import, ui
- Rewritten: `cli.c`, `stats.c`, `sim.c` output
- Edited: `cli.h` (`cli_menu` now takes the deck path, new `cli_notice`), `main.c`, `Makefile`
- Unchanged from the previous fix: `card.h`, `sm2.c/h`, `storage.c/h`, `deck.c/h`, `queue.c/h`, `log.c/h`

## Not tested here
The Windows-specific code in `ui.c` (turning on colour support, UTF-8 output) could not be
compiled or run in the build environment used for testing. If box characters look wrong on
Windows, use `SRS_ASCII=1`; if colours show as `[32m`, use `NO_COLOR=1`.
