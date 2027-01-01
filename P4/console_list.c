#include "console_list.h"
#include <string.h>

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

bool insertItem (tItemL d, tList* L) {
 tPosL p;

 if (L->lastPos == MAX-1) {
  return false;
 }
 else {
  if (isEmptyList(*L)||strcmp(d.consoleId, L->data[L->lastPos].consoleId)>0) {
   L->lastPos++;
   L->data[L->lastPos] = d;
  }
  else {
   L->lastPos++;
   for (p=L->lastPos; p > 0 && strcmp(d.consoleId,L->data[p-1].consoleId)<0;p--) {
    L->data[p] = L->data[p-1];
   }
   L->data[p] = d;
  }
  return true;
 }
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

tPosL findItem (tConsoleId Id, tList L) {
 tPosL p;
 if (L.lastPos == LNULL) {
  return LNULL;
 }
 if (strcmp(Id, L.data[0].consoleId)<0 || strcmp(Id, L.data[L.lastPos].consoleId)>0){
  return LNULL;
 }
 for (p=0; (p <= L.lastPos) && (strcmp(L.data[p].consoleId, Id)<0); p++);
 if (p <= L.lastPos && strcmp(L.data[p].consoleId, Id)==0) {
  return p;
 }
 return LNULL;
}