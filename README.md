# Memory Match - Number Pair Matching Game

A console-based memory puzzle game developed in C for the **FOCP-I (C Programming) Mini Project**. Players memorize a brief preview of a shuffled 2D grid, then flip hidden `*` tiles two at a time to uncover all matching number pairs in as few moves as possible.

---

## Team Members & Contributions

| Member | Name & Roll No. | GitHub Username | Assigned Functions | Key Contributions |
| :--- | :--- | :--- | :--- | :--- |
| **Member 1** | `[Tanmay Dikshit - 26CSU054]` | `dtanmay0210` | `main()`, `clearScreen()`, `showRules()` | Menu-driven interface, cross-platform terminal clearing, random seed setup, and game rules display. |
| **Member 2** | `[Lakshay Saini - 26CSU053]` | `LakshaySaini31` | `clearInputBuffer()`, `waitForEnter()`, `getValidatedInt()`, `getDifficultyGrid()`, `getCellSelection()` | Input buffer sanitization, numeric range validation, and pointer-based grid/coordinate selection. |
| **Member 3** | `[Mehak Soni - 26CSU107]` | `[@username3]` | `initializeBoard()`, `shuffleBoard()`, `showInitialPreview()`, `resetUnmatchedCards()` | 2D array pair generation, Fisher-Yates shuffling algorithm, one-time board preview, and card state resets. |
| **Member 4** | `[Vibha Rathore - 26CSU084]` | `vibharathore` | `displayBoard()`, `displayStatusHeader()`, `countMatchedPairs()` | Formatted ASCII grid rendering, live completion progress bar, and 2D array pair-match searching. |
| **Member 5** | `Krrish Yadav - 26CSU069` | `[@username5]` | `calculateScore()`, `displayVictorySummary()`, `playGame()` | Core turn-by-turn gameplay loop, efficiency scoring, accuracy & rank calculation, and session high score tracking. |

---

## Key Features

* **Three Difficulty Modes:**
  * **Easy Mode:** `2x4` Grid (4 Pairs)
  * **Medium Mode:** `4x4` Grid (8 Pairs)
  * **Hard Mode:** `4x6` Grid (12 Pairs)
* **One-Time Memorize Preview:** Reveals all numbers once at the start of every round before flipping tiles face-down.
* **Anti-Scroll Screen Refresh:** Clears the terminal viewport and scrollback buffer on every turn so players cannot scroll up to view previous boards.
* **Live Progress & Move Tracking:** Displays a dynamic ASCII progress bar (`[##########----------]`) alongside current pairs found and total moves taken.
* **Scoring, Accuracy & Memory Ranks:** Awards up to `1000` points based on move efficiency, calculates move accuracy percentage, assigns a performance rank (up to *Grandmaster Memory*), and tracks the session high score.
* **Robust Input Validation:** Safely handles non-numeric characters, out-of-range numbers, and attempts to select already-revealed or matched tiles.

---

## C Programming Concepts Used

* **2D Arrays:** Dual-grid architecture separating hidden values (`board[][]`) from card visibility states (`revealed[][]`).
* **Functions & Modular Design:** 16 focused user-defined functions with clear prototypes and separation of concerns.
* **Pointers:** Pass-by-reference parameters (`*rows`, `*cols`, `*selRow`, `*selCol`, `*bestScore`) to return multiple values and update session state.
* **Nested Loops & Searching:** Grid initialization, formatted console rendering, and linear search across the visibility mask to count matched pairs.
* **Randomization:** System-time seeding (`srand((unsigned int)time(NULL))`) paired with the Fisher-Yates shuffle algorithm.
* **Preprocessor Directives:** Conditional compilation (`#ifdef _WIN32`) for cross-platform terminal clearing on Windows, Linux, and macOS.

---

## Repository Structure

```text
Project_Memory_Match/
├── README.md
├── memory_match.c
├── screenshots/
│   ├── 01_main_menu.png
│   ├── 02_gameplay_turn.png
│   └── 03_victory_score.png
└── docs/
    └── Project_Documentation.pdf
```

---

## How to Compile and Run

### Linux / macOS / Git Bash (GCC)
```bash
gcc -Wall -Wextra -std=c11 memory_match.c -o memory_match
./memory_match
```

### Windows (Command Prompt / PowerShell with MinGW)
```cmd
gcc -Wall -Wextra -std=c11 memory_match.c -o memory_match.exe
memory_match.exe
```

---

## How to Play

1. Launch the program and choose a difficulty level (`1` to `3`) from the main menu.
2. Study the board during the **One-Time Preview**, then press **Enter** to flip all tiles to `*`.
3. On each turn, enter the **Row** and **Column** coordinates for your first card, then your second card.
4. If the two numbers match, they remain face-up on the grid. If they do not match, memorize their positions before pressing **Enter** to flip them back over.
5. Match all pairs in the fewest possible moves to achieve a `1000 / 1000` score.

---

## Screenshots

1. **Main Menu (`<img width="745" height="608" alt="image" src="https://github.com/user-attachments/assets/705d3d7d-31f9-4875-8134-e1c36224884f" />`):** Difficulty selection and session high score display.
2. **Gameplay Turn (`<img width="720" height="690" alt="image" src="https://github.com/user-attachments/assets/34485fdd-3d6c-4f7b-9a12-70f7ac3738db" />
`):** Active game grid showing progress bar, revealed cards, and match feedback.
3. **Victory & Score (`<img width="778" height="513" alt="image" src="https://github.com/user-attachments/assets/b38f916b-7d14-4a79-9643-99cda6374cfb" />
`):** Completed board with total moves, accuracy percentage, memory rank, and final score.# Project_Memory_Match
