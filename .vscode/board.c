#include <stdio.h>
#include "board.h"

// ANSI color codes
#define COLOR_RED "\x1b[31m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_RESET "\x1b[0m"

char board[ROWS][COLS];

void initBoard() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = ' ';
        }
    }
}

void printBoard() {
    for (int r = 0; r < ROWS; r++) {
        printf("|");
        for (int c = 0; c < COLS; c++) {
            // Print colored symbols: X = red, O = yellow, empty as space
            if (board[r][c] == 'X') {
                // Keep a leading space so every cell has the same width
                printf(" %s%c%s|", COLOR_RED, board[r][c], COLOR_RESET);
            } else if (board[r][c] == 'O') {
                // Keep a leading space so every cell has the same width
                printf(" %s%c%s|", COLOR_YELLOW, board[r][c], COLOR_RESET);
            } else {
                printf(" %c|", board[r][c]);
            }
        }
        printf("\n");
    }
    for (int c = 0; c < COLS; c++) {
        printf("----");
    }
    printf("-\n");

    printf(" ");
    for (int c = 0; c < COLS; c++) {
        printf(" %d ", c + 1);
    }
    printf("\n\n");
}
int dropPiece(int col, char symbol) {
    // VALIDACIÓN 1: Convertir de 1-7 a 0-6
    col = col - 1;
    
    // VALIDACIÓN 2: Verificar rango válido
    if (col < 0 || col >= COLS) {
        printf("Error: la columna debe estar entre 1 y %d.\n", COLS);
        return 0;
    }
    
    // VALIDACIÓN 3: Verificar que el símbolo sea válido
    if (symbol != 'X' && symbol != 'O') {
        printf("Error: símbolo inválido.\n");
        return 0;
    }

    // BUSCAR: Desde la última fila hacia arriba
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == ' ') {
            board[r][col] = symbol;
            return 1; // Colocado exitosamente
        }
    }
    
    // Si no encontramos espacio, la columna está llena
    printf("Error: la columna %d ya está llena.\n", col + 1);
    return 0;
}
int isFull() {
    for (int c = 0; c < COLS; c++) {
        if (board[0][c] == ' ') {
            return 0; // Hay al menos un espacio libre en la fila superior
        }
    }
    return 1; // El tablero esta lleno
}