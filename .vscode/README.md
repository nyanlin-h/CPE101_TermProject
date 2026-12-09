# Spaced Repetition Knowledge Engine (SM-2) in C

A command-line flashcard program that schedules reviews with the SM-2 algorithm.
Built for CPE 101 - Group 21.

## Build and run

Linux / macOS / WSL (with `make`):

    make            # builds ./srs
    ./srs
    make test       # runs every test
    make check-deck # checks the starter decks

Windows (TDM-GCC / MinGW, no `make` needed):

    build.bat           # builds srs.exe
    .\srs.exe
    build.bat test      # builds and runs every test

Run the program from the project folder so `data/seed_deck.txt` can be found.
Use a real terminal (VS Code terminal, Windows Terminal), not the editor's Output panel.

## Menu

| Option | What it does |
|---|---|
| 1 Review | Shows the cards due today, hardest first, and asks for a 0-5 rating |
| 2 Add cards | Type new questions and answers (duplicates are rejected) |
| 3 List cards | Paged table with ease factor, gap and due date |
| 4 Delete a card | Remove a card by its id |
| 5 Import | Load `question|answer` lines from a text file (default `data/seed_deck.txt`) |
| 6 Statistics | Due count, average EF, recall rate, new/learning/mature, hardest cards |
| 7 Skip days | Move the day counter forward to test the scheduler |
| 8 Simulate / compare | Runs a good, struggling or erratic pretend learner, or compares SM-2 with fixed review schedules (writes `comparison.csv` and `comparison_daily.csv`) |
| 9 Quit | Saves and exits |

The deck is saved to `deck.dat` after every change. Every review is appended to `reviews.csv`.

## Display options

Colours and screen clearing are used only in a real terminal.

| Setting | Effect |
|---|---|
| `NO_COLOR=1` or `SRS_COLOR=0` | Plain text, no colours |
| `SRS_COLOR=1` | Force colours (for example when recording output) |
| `SRS_ASCII=1` | Use plain `+ - |` boxes instead of line-drawing characters |

PowerShell examples: `$env:SRS_ASCII=1` then `.\srs.exe`.

## Files

| Area | Files |
|---|---|
| Cards and deck | `card.h`, `deck.c/h` |
| SM-2 scheduler | `sm2.c/h` |
| Due queue | `queue.c/h` |
| Saving and loading | `storage.c/h` |
| Review history | `log.c/h` |
| Deck import | `import.c/h` |
| Terminal display | `ui.c/h` |
| Menu and screens | `cli.c/h`, `stats.c`, `main.c` |
| Simulator | `sim.c/h` |
| Scheduler comparison | `compare.c/h` |
| Tests | `tests/` (sm2, storage, deck, queue, log, import, ui, compare) |
| Starter decks | `data/seed_deck.txt` (43 cards), `data/demo_cards.txt` (3 cards) |

Rule: only one person edits the header files, and every header change is announced.

## Scheduler comparison

Menu option 8, then 4. For each of the three simulated learners it runs SM-2 and two simple
schedules (review every 3 days, review every 7 days) on 30 cards for 90 days, averaged over
10 trials with fixed random seeds, so the numbers are the same every run.

All schedulers face the same hidden memory model, which does not depend on the scheduler:
each card has a memory stability that grows more when it is reviewed just before it would be
forgotten, and drops when it is forgotten. Measured: reviews done, cards forgotten, and the
average chance of recalling a card on the day after the run (retention).

Simulated learners show how SM-2 behaves in this model, not in real students.
