/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * AUTHOR 1: Victor Devesa Fernández LOGIN 1: v.devesa
 * AUTHOR 2: Hugo Fernández Hernández LOGIN 2: hugo.fernandez.hernandez
 * GROUP: 4.1
 * DATE: 21 / 03 / 25
 */
#include <string.h>
#include "static_list.h"

void createEmptyList(tList* L) {
 L->lastPos = LNULL; //Estamos creando una lista que tiene como última posición -1, por tanto, el resto del programa la identificara como una lista vacía
}

bool isEmptyList(tList L) {
 return L.lastPos == LNULL; //Dependiendo de la veracidad de la igualdad la función devolverá 1 (TRUE): vacía o 0 (FALSE): no vacía
}

tPosL first(tList L) {
 if(L.lastPos == LNULL)
  return LNULL; //En caso de que la función haya recibido una lista vacía devolverá LNULL

 return 0; //En caso contrario se devuelve la posición 0 (la primera)
}

tPosL last(tList L) {
 return L.lastPos; //Se devuelve la última posición. En caso de que la lista esté vacía, se devolverá LNULL
}

tPosL next(tPosL p, tList L) {
 if(p==L.lastPos)
  return LNULL; //Si estamos buscando la siguiente posición a la del último elemento de la lista la función devolverá LNULL

 return p+1;
}

tPosL previous (tPosL p, tList L) {
 return p-1; //Se devuelve la posición anterior. Se puede hacer puesto que si estamos en la última posición se devolverá
             //LNULL que está igualado a -1
}

bool insertItem (tItemL d, tPosL p, tList* L) {
 tPosL q;
 if (L -> lastPos == MAX-1) {
  return false; //Si la lista esta llena la función devuelve false, ya que no se pueden añadir más elementos
 }
 L -> lastPos++; //Hacemos espacio para el nuevo item actualizando la última posición
 if (p==LNULL) {
  L -> data[L -> lastPos] = d; //En caso de que se quiera insertar el nuevo item en la última posición de la lista
 }
 else {
  for (q=L -> lastPos; q > p; q--) {
   L -> data[q] = L -> data[q-1]; //Nos colocamos al final de la lista y empezamos a mover los elementos de izquierda a derecha
  }                               //para darle espacio al nuevo item en la posición deseada
  L -> data[p] = d;
 }
  return true; //La función devuelve true porque se ha completado con éxito
}

void deleteAtPosition (tPosL p, tList* L) {
 tPosL q;
 L -> lastPos--; //Actualizamos la última posición de la lista

 for (q=p; q<=L -> lastPos; q++)
  L -> data[q] = L -> data[q+1];  //Vamos actualizando las posiciones de los elementos que estaban a la derecha del item
                                  //eliminado para que ocupen el hueco vacío que ha dejado este
}

tItemL getItem (tPosL p, tList L){
 return L.data[p]; //devolvemos el item en la posición p de la lista L
}

void updateItem (tItemL d, tPosL p, tList* L){
 L -> data[p] = d; //el dato que esté en la posición p es sustituído por d en la lista L
}

tPosL findItem (tConsoleId Id, tList L){
 tPosL p;

 if (L.lastPos == LNULL)
  return LNULL; //Si la lista que recibe la función es una lista vacía, se devuelve la posición LNULL

 for (p=0; p<=L.lastPos && strcmp(L.data[p].consoleId, Id)!=0; p++);  //En este bucle actualizamos la variable p hasta que
                                                                      //coincida con la posición del item buscado
                                                                      //o hasta que llegue al último elemento de la lista

 if (p>L.lastPos)
  return LNULL; //la función devuelve LNULL, ya que el item buscado no existe en la list

 return p; //en caso contrario, el id de la consola en la posición alcanzada en el bucle coincide con
           //el id entregado a la función y la función devuelve p
}