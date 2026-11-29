/*
 * Project: Memory Match - Number Pair Matching Game
 * Course:  FOCP-I (C Programming) Mini Project
 * Concepts: 2D Arrays, Functions, Nested Loops, Searching, Pointers, Randomization
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 4
#define MAX_COLS 6

/* Function Prototypes */
void clearScreen(void);
void clearInputBuffer(void);
void waitForEnter(void);
int getValidatedInt(const char *prompt, int min, int max);
void getDifficultyGrid(int choice, int *rows, int *cols);
void getCellSelection(const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols, int *selRow, int *selCol, const char *cardLabel);
void showRules(void);
void initializeBoard(int board[MAX_ROWS][MAX_COLS], int revealed[MAX_ROWS][MAX_COLS], int rows, int cols);
void shuffleBoard(int board[MAX_ROWS][MAX_COLS], int rows, int cols);
void showInitialPreview(const int board[MAX_ROWS][MAX_COLS], int revealed[MAX_ROWS][MAX_COLS], int rows, int cols);
void resetUnmatchedCards(int revealed[MAX_ROWS][MAX_COLS], int r1, int c1, int r2, int c2);
void displayBoard(const int board[MAX_ROWS][MAX_COLS], const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols);
void displayStatusHeader(int moves, int foundPairs, int totalPairs);
int countMatchedPairs(const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols);
int calculateScore(int totalPairs, int moves);
void displayVictorySummary(const int board[MAX_ROWS][MAX_COLS], const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols, int totalPairs, int moves, int *bestScore);
void playGame(int rows, int cols, int *bestScore);

int main(void) {
    int choice = 0;
    int rows = 0, cols = 0;
    int bestScore = 0;

    /* Seed the random number generator once at program startup */
    srand((unsigned int)time(NULL));

    while (1) {
        clearScreen();
        printf("============================================\n");
        printf("        MEMORY MATCH - NUMBER EDITION       \n");
        printf("============================================\n");
        printf("  1. Easy Mode    (2x4 Grid -  4 Pairs)\n");
        printf("  2. Medium Mode  (4x4 Grid -  8 Pairs)\n");
        printf("  3. Hard Mode    (4x6 Grid - 12 Pairs)\n");
        printf("  4. How to Play & Scoring Rules\n");
        printf("  5. Exit\n");
        printf("============================================\n");
        if (bestScore > 0) {
            printf("  Session High Score: %d / 1000\n", bestScore);
            printf("============================================\n");
        }

        choice = getValidatedInt("Enter your choice (1-5): ", 1, 5);

        if (choice >= 1 && choice <= 3) {
            getDifficultyGrid(choice, &rows, &cols);
            playGame(rows, cols, &bestScore);
        } else if (choice == 4) {
            showRules();
        } else {
            printf("\nThank you for playing Memory Match. Goodbye!\n");
            return 0;
        }
    }

    return 0;
}

/* Clears the terminal screen and scrollback buffer across Windows, Mac, and Linux */
void clearScreen(void) {
#ifdef _WIN32
    int status = system("cls");
    (void)status;
#else
    printf("\033[3J\033[2J\033[H");
    fflush(stdout);
#endif
}

/* Displays game instructions and scoring criteria */
void showRules(void) {
    clearScreen();
    printf("--------------------------------------------\n");
    printf("                HOW TO PLAY                 \n");
    printf("--------------------------------------------\n");
    printf("1. At the start of each round, you get a one-time\n");
    printf("   preview of the entire board. Memorize it!\n");
    printf("2. Tiles then flip face-down as '*' symbols.\n");
    printf("3. Each turn, select two hidden cells by entering\n");
    printf("   their Row and Column coordinates.\n");
    printf("4. Matching pairs stay face-up; mismatched pairs\n");
    printf("   flip back over after you press Enter.\n");
    printf("5. Scoring & Ranks:\n");
    printf("   - Base Score : 1000 points (perfect memory)\n");
    printf("   - Penalty    : -40 points per extra move\n");
    printf("   - 85%+ Accuracy earns 'Grandmaster Memory'\n");
    printf("--------------------------------------------\n");
    waitForEnter();
}

/* Clears leftover characters from standard input after invalid or partial reads */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining characters */
    }
}

/* Pauses execution until the user presses Enter */
void waitForEnter(void) {
    printf("\nPress Enter to continue...");
    clearInputBuffer();
}

/* Reads and validates an integer within [min, max] */
int getValidatedInt(const char *prompt, int min, int max) {
    int value;
    int status;

    while (1) {
        printf("%s", prompt);
        status = scanf("%d", &value);

        if (status != 1) {
            printf("  [Error] Invalid input. Please enter a numeric value.\n");
            clearInputBuffer();
        } else if (value < min || value > max) {
            printf("  [Error] Out of range. Enter a number between %d and %d.\n", min, max);
            clearInputBuffer();
        } else {
            clearInputBuffer();
            return value;
        }
    }
}

/* Maps menu difficulty choice (1-3) to grid dimensions using pointers */
void getDifficultyGrid(int choice, int *rows, int *cols) {
    switch (choice) {
        case 1:
            *rows = 2;
            *cols = 4;
            break;
        case 2:
            *rows = 4;
            *cols = 4;
            break;
        case 3:
        default:
            *rows = 4;
            *cols = 6;
            break;
    }
}

/* Prompts the player for a valid, currently unrevealed cell coordinate */
void getCellSelection(const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols, int *selRow, int *selCol, const char *cardLabel) {
    char promptBuf[64];

    while (1) {
        printf("\nSelect %s:\n", cardLabel);
        snprintf(promptBuf, sizeof(promptBuf), "  Row (1-%d): ", rows);
        int r = getValidatedInt(promptBuf, 1, rows) - 1;

        snprintf(promptBuf, sizeof(promptBuf), "  Col (1-%d): ", cols);
        int c = getValidatedInt(promptBuf, 1, cols) - 1;

        if (revealed[r][c] != 0) {
            printf("  [Invalid] Cell (R%d, C%d) is already revealed or matched. Pick another cell.\n", r + 1, c + 1);
        } else {
            *selRow = r;
            *selCol = c;
            return;
        }
    }
}




/* Populates the 2D board with sequential pairs and resets the visibility mask */
void initializeBoard(int board[MAX_ROWS][MAX_COLS], int revealed[MAX_ROWS][MAX_COLS], int rows, int cols) {
    int pairValue = 1;
    int count = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = pairValue;
            revealed[i][j] = 0; /* 0 = hidden, 1 = temporary flip, 2 = matched */
            count++;

            if (count % 2 == 0) {
                pairValue++;
            }
        }
    }
}

/* Randomly shuffles the 2D board using the Fisher-Yates algorithm */
void shuffleBoard(int board[MAX_ROWS][MAX_COLS], int rows, int cols) {
    int totalCells = rows * cols;

    for (int i = totalCells - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        /* Convert 1D indices to 2D row-major coordinates */
        int r1 = i / cols;
        int c1 = i % cols;
        int r2 = j / cols;
        int c2 = j % cols;

        int temp = board[r1][c1];
        board[r1][c1] = board[r2][c2];
        board[r2][c2] = temp;
    }
}

/* Briefly reveals all tiles before Turn 1 so the player can memorize positions */
void showInitialPreview(const int board[MAX_ROWS][MAX_COLS], int revealed[MAX_ROWS][MAX_COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            revealed[i][j] = 1;
        }
    }

    clearScreen();
    printf("============================================\n");
    printf("   MEMORIZE THE BOARD! (One-Time Preview)   \n");
    printf("============================================\n");
    displayBoard(board, revealed, rows, cols);
    printf("\nStudy the number positions carefully before hiding.");
    waitForEnter();

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            revealed[i][j] = 0;
        }
    }
}

/* Flips two non-matching cards back to the hidden state */
void resetUnmatchedCards(int revealed[MAX_ROWS][MAX_COLS], int r1, int c1, int r2, int c2) {
    revealed[r1][c1] = 0;
    revealed[r2][c2] = 0;
}


/* Renders the current game board with aligned row/column headers */
void displayBoard(const int board[MAX_ROWS][MAX_COLS], const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols) {
    printf("\n     ");
    for (int j = 0; j < cols; j++) {
        printf("  C%d  ", j + 1);
    }
    printf("\n     ");
    for (int j = 0; j < cols; j++) {
        printf("------");
    }
    printf("-\n");

    for (int i = 0; i < rows; i++) {
        printf(" R%d |", i + 1);
        for (int j = 0; j < cols; j++) {
            if (revealed[i][j] == 0) {
                printf("  *  |");
            } else {
                printf(" %2d  |", board[i][j]);
            }
        }
        printf("\n     ");
        for (int j = 0; j < cols; j++) {
            printf("------");
        }
        printf("-\n");
    }
}

/* Displays current move count and a visual ASCII completion progress bar */
void displayStatusHeader(int moves, int foundPairs, int totalPairs) {
    int barWidth = 20;
    int filled = (totalPairs > 0) ? (foundPairs * barWidth) / totalPairs : 0;

    printf("--------------------------------------------\n");
    printf(" Progress: [");
    for (int i = 0; i < barWidth; i++) {
        if (i < filled) {
            printf("#");
        } else {
            printf("-");
        }
    }
    printf("] %d/%d Pairs\n", foundPairs, totalPairs);
    printf(" Moves Taken: %d\n", moves);
    printf("--------------------------------------------");
}

/* Searches the 2D mask array to count how many pairs have been permanently matched */
int countMatchedPairs(const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols) {
    int matchedCells = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (revealed[i][j] == 2) {
                matchedCells++;
            }
        }
    }

    return matchedCells / 2;
}




/* Computes final score out of 1000 based on move efficiency */
int calculateScore(int totalPairs, int moves) {
    int extraMoves = moves - totalPairs;
    if (extraMoves <= 0) {
        return 1000;
    }

    int score = 1000 - (extraMoves * 40);
    return (score < 100) ? 100 : score;
}

/* Displays post-game statistics, memory rank, and updates session high score */
void displayVictorySummary(const int board[MAX_ROWS][MAX_COLS], const int revealed[MAX_ROWS][MAX_COLS], int rows, int cols, int totalPairs, int moves, int *bestScore) {
    int finalScore = calculateScore(totalPairs, moves);
    int accuracy = (moves > 0) ? (totalPairs * 100) / moves : 100;
    const char *rank;

    if (finalScore > *bestScore) {
        *bestScore = finalScore;
    }

    if (accuracy >= 85) {
        rank = "Grandmaster Memory";
    } else if (accuracy >= 65) {
        rank = "Sharp Strategist";
    } else if (accuracy >= 45) {
        rank = "Steady Solver";
    } else {
        rank = "Memory Trainee";
    }

    clearScreen();
    printf("============================================\n");
    printf("          CONGRATULATIONS! YOU WON!         \n");
    printf("============================================\n");
    displayBoard(board, revealed, rows, cols);
    printf("\n  Grid Size      : %dx%d (%d Pairs)\n", rows, cols, totalPairs);
    printf("  Total Moves    : %d (Minimum Possible: %d)\n", moves, totalPairs);
    printf("  Move Accuracy  : %d%%\n", accuracy);
    printf("  Memory Rank    : %s\n", rank);
    printf("  Final Score    : %d / 1000\n", finalScore);
    printf("  Session Best   : %d / 1000\n", *bestScore);
    printf("============================================\n");
}

/* Manages a full game session from preview to victory screen */
void playGame(int rows, int cols, int *bestScore) {
    int board[MAX_ROWS][MAX_COLS];
    int revealed[MAX_ROWS][MAX_COLS];
    int totalPairs = (rows * cols) / 2;
    int moves = 0;
    int playAgain = 1;

    while (playAgain == 1) {
        initializeBoard(board, revealed, rows, cols);
        shuffleBoard(board, rows, cols);
        showInitialPreview(board, revealed, rows, cols);
        moves = 0;

        while (countMatchedPairs(revealed, rows, cols) < totalPairs) {
            int r1 = 0, c1 = 0;
            int r2 = 0, c2 = 0;
            int found = countMatchedPairs(revealed, rows, cols);

            clearScreen();
            displayStatusHeader(moves, found, totalPairs);
            displayBoard(board, revealed, rows, cols);

            /* First card selection */
            getCellSelection(revealed, rows, cols, &r1, &c1, "First Card");
            revealed[r1][c1] = 1;

            clearScreen();
            displayStatusHeader(moves, found, totalPairs);
            displayBoard(board, revealed, rows, cols);

            /* Second card selection */
            getCellSelection(revealed, rows, cols, &r2, &c2, "Second Card");
            revealed[r2][c2] = 1;
            moves++;

            clearScreen();
            displayStatusHeader(moves, found, totalPairs);
            displayBoard(board, revealed, rows, cols);

            /* Evaluate match */
            if (board[r1][c1] == board[r2][c2]) {
                printf("\n>>> MATCH FOUND! Number %d paired! <<<\n", board[r1][c1]);
                revealed[r1][c1] = 2;
                revealed[r2][c2] = 2;
                waitForEnter();
            } else {
                printf("\n>>> NO MATCH! (%d and %d) Memorize their positions. <<<\n",
                       board[r1][c1], board[r2][c2]);
                waitForEnter();
                resetUnmatchedCards(revealed, r1, c1, r2, c2);
            }
        }

        displayVictorySummary(board, revealed, rows, cols, totalPairs, moves, bestScore);
        playAgain = getValidatedInt("\nPlay this mode again? (1 = Yes, 0 = Main Menu): ", 0, 1);
    }
}
