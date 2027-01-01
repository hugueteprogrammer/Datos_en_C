/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Fernández Hernández, Hugo LOGIN 1: hugo.fernandez.hernandez
 * AUTHOR 2: Devesa Fernández, Víctor LOGIN 2: v.devesa
 * GROUP: 4.1
 * DATE: 02 / 05 / 25
 */

#include "console_list.h"

#include <stdlib.h>
#include <string.h>

void createEmptyList(tList* L){
  *L = LNULL;
}

bool isEmptyList(tList L){
  return (L == LNULL); //Si la lista está vacía, la primera posición (L) no existe
}

tPosL first(tList L){
  return L; //L siempre es la primera posición de la lista, incluso si está vacía
}

tPosL last(tList L){
  tPosL p;
  if (L == LNULL) { //Lista vacía
    return LNULL;
  }
  for(p=L; p->next!=LNULL;p=p->next); //Vamos actualizando valor de p desde la primera hasta la última posición en la que next será LNULL
  return p;
}

tPosL next(tPosL p, tList L) {
  if (L == LNULL || p == LNULL) {
    return LNULL; // No hay siguiente si la lista está vacía o si la posición no es válida
  }
  return p->next;
}

tPosL previous(tPosL p, tList L) {
  tPosL q;
  if(p==L || L==NULL) { //Si la lísta está vacía o p coincide con la primera posición no hay posición previa
    return NULL;
  }
  for(q=L; q->next!=LNULL && q->next!=p;q=q->next); //Vamos actualizando el valor de q desde la primera posición hasta que
  return q;                                         //la siguiente posición a q sea p o hasta llegar al final de la lísta
}

bool insertItem(tItemL d, tList* L) {
  tPosL p, q, prev = LNULL;
  q = malloc(sizeof(struct tNode));
  if (q == LNULL) { //si no hay memoria, devolver false
    return false;
  }
  q->data = d;
  q->next = LNULL;
  //Si la lista está vacía, insertamos el primer elemento
  if (*L == LNULL) {
    *L = q;
    return true;
  }
  //Buscamos la posición correcta para mantener ordenado por consoleId
  for (p = *L; p != LNULL && strcmp(p->data.consoleId, d.consoleId) < 0; prev = p, p = p->next);
  if (prev == LNULL) {
    //Insertar al inicio
    q->next = *L;
    *L = q;
  } else {
    //Insertar en medio o al final
    prev->next = q;
    q->next = p;
  }
  return true;
}
void deleteAtPosition (tPosL p, tList* L) {
  tPosL q;

  if(p==*L) { //La posición que queremos borrar es la primera de la lista
    *L=(*L)->next;//Actualizamos L para que apunte a la segunda posición
  }
  else if (p->next==LNULL) { //La posición que queremos borrar es la última de la lista
    for (q=*L; q->next!=p;q=q->next);//Llevamos q hasta la penultima posición
    q->next=LNULL;//Hacemos que la penultima posición apunte a LNULL, convirtiendola en la última
  }
  else { //Queremos borrar una posición en medio de la lista
    //Se hace una copia de p en q para despues liberar p y eliminarlo
    q=p->next;
    p->data=q->data; //Hacemos una copia de los valores de p next (q) en p
    p->next=q->next; //Hacemos que ahora p apunte al next de p next(q)
    p=q;//Para que funcione el free del final
  } //En este caso el nodo que vamos a eliminar es p next pero a efectos prácticos es como eliminar p ya que p ahora es una copia exacta de p next
  free(p);
}
tItemL getItem(tPosL p, tList L) {
  return p->data;
}
void updateItem (tItemL d, tPosL p, tList* L) {
  if (p != LNULL) { //mientras no sea una posicion no válida, se podrá actualizar
    p->data = d;
  }
}
tPosL findItem (tConsoleId Id, tList L) {
  tPosL p;

  for (p = L; p != LNULL; p = p->next) { //Vamos actualizando la posición de p desde la primera de la lista hasta el final
    if (strcmp(p->data.consoleId, Id) == 0) { //Comparamos el item de la posición con el buscado usando strcmp ya que estamos comparando strings
      return p; //Si el item almacenado en la posición coincide con el que estamos buscando devolvemos la posición
    }
  }
  return LNULL; //Si hemos salido del bucle sin encontrar el item que buscabamos devolvemos LNULL ya que el item no existe en la lista
}