/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Fernández Hernández, Hugo LOGIN 1: hugo.fernandez.hernandez
 * AUTHOR 2: Devesa Fernández, Víctor LOGIN 2: v.devesa
 * GROUP: 4.1
 * DATE: 02 / 05 / 25
 */

#ifndef CONSOLE_LIST_H
#define CONSOLE_LIST_H
#define LNULL NULL
#include "types.h"
#include "bid_stack.h"
#include <stdbool.h>

typedef struct tItemL {
 tUserId seller;
 tConsoleId consoleId;
 tConsoleBrand consoleBrand;
 tConsolePrice consolePrice;
 tBidCounter bidCounter;
 tStack bidStack;
} tItemL;

typedef struct tNode *tPosL;
struct tNode {
 tItemL data;
 tPosL next;
};
typedef tPosL tList;

void createEmptyList(tList* L);
/* Objetivo: Crea una lista vacía.
 * Entrada: Una lista
 * Salida: Una lista vacía
 * Post-Condición: La lista queda inicializada y no contiene elementos
 */

bool isEmptyList(tList L);
/* Objetivo: Determina si la lista está vacía.
 * Entrada: Una lista
 * Salida: Un booleano
 */

tPosL first(tList L);
/* Objetivo: Devuelve la posición del primer elemento de la lista.
 * Entrada: Una lista
 * Salida: Una posición de esa lista.
 * Pre-Condición: La lista no está vacía.
 */

tPosL last(tList L);
/* Objetivo: Devuelve la posición del último elemento de la lista.
 * Entrada: Una lista.
 * Salida: Una posición de esa lista.
 * Pre-Condición: La lista no está vacía.
 */

tPosL next(tPosL p, tList L);
/* Objetivo: Devuelve la posición en la lista del elemento siguiente al de la posición indicada (o LNULL si la posición no tiene siguiente).
 * Entrada: Una lista y una posición de esa lista
 * Salida: La posición inmediatamente posterior a la dada
 * Pre-Condición: La posición indicada es una posición válida en la lista.
 */

tPosL previous (tPosL p, tList L);
/* Objetivo: Devuelve la posición en la lista del elemento anterior al de la posición indicada (o LNULL si la posición no tiene anterior).
 * Entrada: Una lista y una posicion de esa lista
 * Salida: La posición inmediatamente anterior.
 * Pre-Condición: La posición indicada es una posición válida en la lista.
 */

bool insertItem (tItemL d, tList* L);
/* Objetivo: Inserta un elemento en la lista de forma ordenada por el campo consoleId. Devuelve un valor true si el elemento fue insertado; false en caso contrario.
 * Entrada: Un elemento, una posición y una lista
 * Salida: La lista modificada y un booleano
 * Pre-Condición: La posición indicada es una posición válida en la lista o bien nula (LNULL).
 * Post-Condición: PostCD: Las posiciones de los elementos de la lista posteriores a la del elemento insertado pueden haber variado.
 */

void deleteAtPosition (tPosL p, tList* L);
/* Objetivo: Elimina de la lista el elemento que ocupa la posición
 * Entrada: Una posición y una lista
 * Salida: La lista modificada
 * Pre-Condición: La posición indicada es una posición válida en la lista y la consola en dicha posición tiene una pila de pujas vacía.
 * PostCD: Las posiciones de los elementos de la lista posteriores a la de la posición eliminada pueden haber variado.
 */

tItemL getItem (tPosL p, tList L);
/* Objetivo: Devuelve el contenido del elemento que ocupa la posición indicada.
 * Entrada: Una posicion y una lista
 * Salida: Un elemento de la lista
 * Pre-Condición: La posición indicada es una posición válida en la lista.
 */

void updateItem (tItemL d, tPosL p, tList* L);
/* Objetivo: Modifica el contenido del elemento situado en la posición indicada.
 * Entrada: Una posición, una posición y una lista
 * Salida: La lista modificada
 * Pre-Condición: La posición indicada es una posición válida en la lista.
 * Post-Condición: El orden de los elementos de la lista no se ve modificado.
 */

tPosL findItem (tConsoleId Id, tList L);
/* Objetivo: Devuelve la posición del primer elemento de la lista cuyo identificador de consola se corresponda con el indicado (o LNULL si no existe tal elemento).
 * Entrada: El id de la consola y la lista
 * Salida: Una posición
 */


#endif
