/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Fernández Hernández, Hugo LOGIN 1: hugo.fernandez.hernandez
 * AUTHOR 2: Devesa Fernández, Víctor LOGIN 2: v.devesa
 * GROUP: 4.1
 * DATE: 02 / 05 / 25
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
