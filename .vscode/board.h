#ifndef BOARD_H
#define BOARD_H

#define ROWS 6
#define COLS 7

// TABLERO GLOBAL: 6FILAS X 7COLUMNAS
extern char board[ROWS][COLS];

// INICUALIZA EL TABLERO CON ESPACIONS VACIOS
void initBoard();

// IMPRIME EL TABLERO EN PANTALLA
void printBoard();

// Deja caer una ficha en la columna 'col' con el simbolo 'symbol'.
// col es de 0 a 6
// Devuelve 1 si se pudo colocar, 0 si la columna esta llena o invalida
int dropPiece(int col, char symbol);

// Devuelve 1 si el tablero esta lleno, 0 si todavia hay espacios. 
int isFull();

#endif // BOARD_H