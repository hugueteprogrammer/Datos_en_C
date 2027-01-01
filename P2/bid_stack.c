/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include "bid_stack.h"

void createEmptyStack (tStack *stack) {
 stack -> top = SNULL;//Definimos la posición de la cima de la lista como SNULL
}

bool push (tItemS d, tStack *stack) {
 if(stack -> top == SMAX-1)//La pila está llena
  return false;
 stack -> top++;//Hacemos espacio para el nuevo item
 stack -> data[stack -> top] = d;//Insertamos el item en el nuevo espacio
 return true;
}

void pop (tStack *stack) {
 stack -> top--;//Eliminamos el indice de la cima de la pila
}

tItemS peek (tStack stack) {
 return stack.data[stack.top];//Devolvemos los datos del elemento en la cima de la fila
}

bool isEmptyStack (tStack stack) {
 return stack.top==SNULL;//Devuelve true si la posición de la cima de la lista es SNULL
}
