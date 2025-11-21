#include "board.h"
#include <stdlib.h>

// Check horizontal, vertical, and diagonal
int checkWin(char symbol) {
    // Check horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c <= COLS - 4; c++) {
            if (board[r][c] == symbol && board[r][c + 1] == symbol &&
                board[r][c + 2] == symbol && board[r][c + 3] == symbol) {
                return 1;
            }
        }
    }

    // Check vertical
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r <= ROWS - 4; r++) {
            if (board[r][c] == symbol && board[r + 1][c] == symbol &&
                board[r + 2][c] == symbol && board[r + 3][c] == symbol) {
                return 1;
            }
        }
    }

    // Check diagonal (bottom-left to top-right)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c <= COLS - 4; c++) {
            if (board[r][c] == symbol && board[r - 1][c + 1] == symbol &&
                board[r - 2][c + 2] == symbol && board[r - 3][c + 3] == symbol) {
                return 1;
            }
        }
    }

    // Check diagonal (top-left to bottom-right)
    for (int r = 0; r <= ROWS - 4; r++) {
        for (int c = 0; c <= COLS - 4; c++) {
            if (board[r][c] == symbol && board[r + 1][c + 1] == symbol &&
                board[r + 2][c + 2] == symbol && board[r + 3][c + 3] == symbol) {
                return 1;
            }
        }
    }

    return 0; 
}

// Return the best available column for the CPU (1-7), or -1 if board full.
// Heuristics:
// 1) If CPU can win in one move, play that.
// 2) If opponent can win in one move, block that.
// 3) Take center column if available.
// 4) Otherwise pick a random available column.
int getBestMove(void) {
    if (isFull()) return -1;
    int c, r;
    const char cpu = 'O';
    const char opp = 'X';

    // Helper: find the row index where a piece would land in column 'col' (0-based), or -1 if full
    auto_find_row: ;

    for (c = 0; c < COLS; c++) {
        if (board[0][c] != ' ') continue;
        // find row
        for (r = ROWS - 1; r >= 0; r--) if (board[r][c] == ' ') break;
        if (r < 0) continue;
        // try CPU move
        board[r][c] = cpu;
        int win = checkWin(cpu);
        board[r][c] = ' ';
        if (win) return c + 1;
    }

    // Block opponent's immediate win
    for (c = 0; c < COLS; c++) {
        if (board[0][c] != ' ') continue;
        for (r = ROWS - 1; r >= 0; r--) if (board[r][c] == ' ') break;
        if (r < 0) continue;
        board[r][c] = opp;
        int oppWin = checkWin(opp);
        board[r][c] = ' ';
        if (oppWin) return c + 1;
    }

    // Prefer center column
    int center = COLS / 2; // integer division
    if (board[0][center] == ' ') return center + 1;

    // Fallback: random available column
    int tries = 0;
    while (tries < 100) {
        int pick = rand() % COLS;
        if (board[0][pick] == ' ') return pick + 1;
        tries++;
    }
    // As final fallback, return the first available
    for (c = 0; c < COLS; c++) if (board[0][c] == ' ') return c + 1;
    return -1;
}