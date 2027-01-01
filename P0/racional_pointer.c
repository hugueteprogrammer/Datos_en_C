#include "racional_pointer.h"
#include <stdlib.h>

//Esta función sirve para crear numero racionales
Racional createRacional(int num, int den) {
    Racional temp;
    temp = malloc(sizeof(*temp));
    temp->num = num;
    temp->den = den;
    return temp;
}
//Las siguientes dos funciones nos devuelven el valor del denominador y del denominador (respectivamente) de un numero racional que le aportemos
int numerador(Racional r) {
    return r->num;
}
int denominador(Racional r) {
    return r->den;
}
//Esta función devuelve la suma de dos números racionales que le aportamos
Racional suma(Racional r1, Racional r2) {
    Racional suma;
    suma = malloc(sizeof(*suma));
    suma->num = r1->num * r2->den + r1->den * r2->num;
    suma->den = r1->den * r2->den;
    return suma;
}