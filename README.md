# Board Game Score Assistant (Ctrl + Team)

A small program in C that keeps the score for board and card games. Instead of coding every game separately, there is one scoring rule that can be configured: Blackjack, Uno, 7 Wonders and the others are just presets of that rule, and the Custom mode lets you describe your own game.

We made it in a team of four for our software engineering course (third year of the Computer Science degree at the University of Poitiers), using Git with merge requests, CMake and GoogleTest.

French version of the original README: [README.fr.md](README.fr.md)

The project subject (in English): [docs/Board-Game-Assistant-Subject.pdf](docs/Board-Game-Assistant-Subject.pdf)

## What it does

- Choose a game from the list or describe your own one
- Add the players and enter the points round after round
- Undo the last input if someone made a mistake
- See the leaderboard at any time and at the end of the game
- Save a game and resume it later (SQLite)

## The team

- **Marwane El Fadily (me):** the core of the assistant. I wrote `lancerAssistant`, which starts the program and runs the main loop, and the state machine behind it (menu, rule choice, adding players, the game itself, end of game). I also did the leaderboard, with its sorting and its unit tests.
- **Adnane Serrai:** the configurable scoring rule, user input, the Custom mode, the CMake setup and the GitLab pipeline.
- **Samuel Festal:** the game turns and the players.
- **Khaled El Zaatari:** the history with undo, saving and resuming with SQLite, and their tests.

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/assistant_jeu
```

Run the tests:

```bash
ctest --test-dir build --output-on-failure
```

GoogleTest is downloaded automatically the first time if it is not installed. You can skip the tests with `-DASSISTANT_BUILD_TESTS=OFF`.

## Project layout

```
docs/      project subject (PDF)
include/   headers
src/       sources
tests/     unit tests (GoogleTest)
```

The core of the program has no input or output, it is built as a static library used by both the program and the tests.

## About this repository

This is the first version, as we presented it on 27 November 2026. The project was first hosted on our university GitLab, so the whole history is here, with the commit messages in French. The `.gitlab-ci.yml` file comes from there.
