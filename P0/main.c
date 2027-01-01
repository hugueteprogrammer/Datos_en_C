/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include <stdio.h>
#include "racional_pointer.h"
//#include "racional_struct.h"

int main(void) {
    Racional r1, r2, r3, r4, s;

    r1 = createRacional(2, 3);
    r2 = createRacional(5, 7);
    r3 = createRacional(7, 3);
    r4 = createRacional(5, 4);

    s = suma(r1, r2);
    printf("La suma de r1 y r2 es: %d/%d\n", numerador(s), denominador(s));
    deleteRacional(s); // Se libera antes de sobrescribir s

    s = suma(r3, r4);
    printf("La suma de r3 y r4 es: %d/%d\n", numerador(s), denominador(s));
    deleteRacional(s);

    deleteRacional(r1);
    deleteRacional(r2);
    deleteRacional(r3);
    deleteRacional(r4);

    return 0;
}