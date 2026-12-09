@echo off
rem Build and test without make (Windows, TDM-GCC / MinGW). Run from the srs folder.
rem   build.bat         builds srs.exe
rem   build.bat test    builds and runs every test
set FLAGS=-std=c99 -Wall -Wextra -g
if "%1"=="test" goto test
gcc %FLAGS% -o srs.exe src\deck.c src\sm2.c src\queue.c src\storage.c src\log.c src\import.c src\ui.c src\compare.c src\cli.c src\sim.c src\stats.c src\main.c -lm
if errorlevel 1 (echo BUILD FAILED) else (echo Built srs.exe - run it with: .\srs.exe)
goto end
:test
gcc %FLAGS% -o test_sm2.exe tests\test_sm2.c src\sm2.c -lm && test_sm2.exe
gcc %FLAGS% -o test_storage.exe tests\test_storage.c src\storage.c && test_storage.exe
gcc %FLAGS% -o test_deck.exe tests\test_deck.c src\deck.c && test_deck.exe
gcc %FLAGS% -o test_queue.exe tests\test_queue.c src\queue.c src\deck.c && test_queue.exe
gcc %FLAGS% -o test_log.exe tests\test_log.c src\log.c && test_log.exe
gcc %FLAGS% -o test_import.exe tests\test_import.c src\import.c src\deck.c && test_import.exe
gcc %FLAGS% -o test_ui.exe tests\test_ui.c src\ui.c && test_ui.exe
gcc %FLAGS% -o test_compare.exe tests\test_compare.c src\compare.c src\deck.c src\sm2.c src\queue.c src\ui.c -lm && test_compare.exe
:end
