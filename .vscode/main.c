#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"
#include "game.h"

// Runs the game loop and offers replay; re-initializes board on each new game.
void resetGame(void) {
    char player1 = 'X';
    char player2 = 'O';
    int currentPlayer;
    char currentSymbol;
    int column;
    int result;
    char playAgain = 'n';
    int mode = 1; // 1 = PvP, 2 = PvNPC

    do {
        // Seleccionar modo antes de iniciar la partida
        while (1) {
            printf("Seleccione modo: 1 - Player vs Player, 2 - Player vs NPC: ");
            int mres = scanf("%d", &mode);
            // limpiar buffer
            while (getchar() != '\n');
            if (mres == 1 && (mode == 1 || mode == 2)) break;
            printf("Entrada invalida. Ingrese 1 o 2.\n");
        }

        initBoard();
        printBoard();
        currentPlayer = 1;

        while (1) {
            currentSymbol = (currentPlayer == 1) ? player1 : player2;

            // Si estamos en modo NPC y es el turno del jugador 2 (O), la CPU elige columna
            if (mode == 2 && currentPlayer == 2) {
                column = getBestMove();
                if (column == -1) {
                    // tablero lleno (deberia haberse detectado antes)
                    printf("No hay movimientos disponibles.\n");
                    break;
                }
                printf("NPC elige la columna %d\n", column);
                result = dropPiece(column, currentSymbol);
                // result should be 1 because getRandomMove avoids full columns
            } else {
                printf("Jugador %d (%c), ingrese la columna (1-7) para dejar caer su ficha: ", currentPlayer, currentSymbol);

                // VALIDACIÓN 1: Verificar que la entrada sea un número válido
                int scanResult = scanf("%d", &column);
                if (scanResult != 1) {
                    // La entrada no fue un número válido (ej: letras, caracteres especiales)
                    printf("Error: debe ingresar un número válido.\n\n");
                    // Limpiar el buffer de entrada
                    while (getchar() != '\n');
                    continue;
                }

                // VALIDACIÓN 2: Verificar que el número esté en rango (1-7)
                if (column < 1 || column > 7) {
                    printf("Error: la columna debe estar entre 1 y 7. Ingresó: %d\n\n", column);
                    continue;
                }

                result = dropPiece(column, currentSymbol);
                if (!result) {
                    printf("Error: la columna %d ya está llena. Intente otra.\n\n", column);
                    continue;
                }
            }

            printBoard();

            if (checkWin(currentSymbol)) {
                printf("Jugador %d (%c) gana!\n", currentPlayer, currentSymbol);
                break;
            }

            if (isFull()) {
                printf("El tablero esta lleno. Es un empate!\n");
                break;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }

        // Preguntar si quieren jugar otra vez
        printf("\n¿Jugar de nuevo? (s/n): ");
        if (scanf(" %c", &playAgain) != 1) {
            playAgain = 'n';
        }
        while (getchar() != '\n');

    } while (playAgain == 's' || playAgain == 'S' || playAgain == 'y' || playAgain == 'Y');
}

int main() {
    // seed RNG for NPC moves
    srand((unsigned int)time(NULL));
    resetGame();
    return 0;
}
