/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include "racional_struct.h"
#include <stdio.h>
#include <stdlib.h>

Racional createRacional(int num, int den) {
    if (den == 0) {
        fprintf(stderr, "Error: el denominador no puede ser 0.\n");
        exit(EXIT_FAILURE);
    }
    Racional temp;
    temp.num = num;
    temp.den = den;
    return temp;
}

int numerador(Racional r) {
    return r.num;
}

int denominador(Racional r) {
    return r.den;
}

Racional suma(Racional r1, Racional r2) {
    Racional s;
    s.num = r1.num * r2.den + r1.den * r2.num;
    s.den = r1.den * r2.den;
    return s;
}

void deleteRacional(Racional r) {
    (void)r; // No requiere liberación dinámica; evita warning de parámetro sin usar
}