#ifndef GAME_H
#define GAME_H

// Revisa si el jugador con el simbolo 'symbol' ha ganado.
// Devuelve 1 si ha ganado, 0 si no.
int checkWin(char symbol);

// Devuelve la mejor columna disponible para la CPU (1-7) o -1 si el tablero está lleno
// - Intenta ganar en 1 movimiento
// - Bloquea la victoria del oponente si es necesario
// - Toma el centro si es posible
// - Si nada aplica, elige una columna aleatoria disponible
int getBestMove(void);

#endif // GAME_H