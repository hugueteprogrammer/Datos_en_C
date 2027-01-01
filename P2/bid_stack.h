/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#ifndef BID_STACK_H
#define BID_STACK_H
#include "types.h"
#include <stdbool.h>
#define SMAX 25
#define SNULL -1

typedef int tPosS;

typedef struct {
 tUserId bidder;
 tConsolePrice consolePrice;
}tItemS;

typedef struct {
 tItemS data[SMAX];
 tPosS top;
}tStack;

void createEmptyStack (tStack *stack);
//Crea una pila vacía.
//PostCD: la pila no tiene elementos.

bool push (tItemS d, tStack *stack);
//Inserta un elemento en la cima de la pila. Devuelve un valor true si el elemento fue apilado; false en caso contrario.
//PreCD: La pila está inicializada.

void pop (tStack *stack);
//Elimina de la pila el elemento situado en la cima.
//PreCD: La pila no está vacía y está inicializada.

tItemS peek (tStack stack);
//Recupera el elemento de la cima de la pila sin eliminarlo.
//PreCD: La pila no está vacía y está inicializada.

bool isEmptyStack (tStack stack);
//Determina si una pila está vacía o no y está inicializada.


#endif
