# Small Language Model

This project is a C++ command-line program that simulates a bigram (and optional trigram with backoff) language model for autocomplete-style text generation using a two-file cricket training corpus totaling approximately 2,000 words (`corpus1.txt` and `corpus2.txt`, meeting the 1,500-word requirement). Given a user prompt, it counts adjacent word groups, uses `rand()` with temperature weighting to add randomness, generates the next 50 words, and optionally saves the output to a `.txt` file without relying on external AI or neural network libraries.

It shows how word-prediction and autocomplete behavior can be built from scratch using core C++ concepts—classes, functions, multi-file organization, frequency counting, search/sort logic, randomness, and file output—making the mechanics behind simple language models concrete and easy to understand without black-box libraries.

## Team & Division of Labor

- **Wasit (Person 1 — Corpus 1, Basic Entry Point & Docs):** `corpus1.txt` (~1,000 words, basics and beginning of cricket), starter `main.cpp` (seeding `rand()`, corpus loading check, and core entry flow), and `README.md`.
- **Yiran / Person 2 (Corpus 2 & Core LM Engine):** `corpus2.txt` (~1,000 words, detailed cricket mechanics), `LanguageModel.h`, and `LanguageModel.cpp` (bigram/trigram counting with backoff, search/sort analytics, and temperature weighting with edge-case guards).
- **Usman / Person 3 (Menus, Comparison, Export & Build):** `MenuUI.h`, `MenuUI.cpp`, remaining `main.cpp` integration, and build setup (interactive CLI menu, input validation and stream cleanup, side-by-side comparison view, and `.txt` export).

*(Swap Yiran/Usman's exact labels if one of them takes the other role.)*

## Training Corpora

- `corpus1.txt` (~1,000 words): Covers what cricket is, why people play it, basic roles (bowler, batter, fielder, captain), formats, practice habits, and informal/street cricket.
- `corpus2.txt` (~1,000 words): Covers detailed match mechanics—fast, swing, and spin bowling, shot types, partnerships, fielding positions, run chases, final-over tactics, and pitch adaptation.

## How to Compile & Run

Once all source files are in the same directory:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp LanguageModel.cpp MenuUI.cpp -o slm
./slm
