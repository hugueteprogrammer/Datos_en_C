/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include "racional_pointer.h"
#include <stdio.h>
#include <stdlib.h>

// Crea un número racional en memoria dinámica
Racional createRacional(int num, int den) {
    if (den == 0) {
        fprintf(stderr, "Error: el denominador no puede ser 0.\n");
        exit(EXIT_FAILURE);
    }
    Racional temp = malloc(sizeof(*temp));
    if (temp == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }
    temp->num = num;
    temp->den = den;
    return temp;
}

// Devuelven el numerador y el denominador de un número racional
int numerador(Racional r) {
    return r->num;
}

int denominador(Racional r) {
    return r->den;
}

// Devuelve la suma de dos números racionales
Racional suma(Racional r1, Racional r2) {
    Racional s = malloc(sizeof(*s));
    if (s == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }
    s->num = r1->num * r2->den + r1->den * r2->num;
    s->den = r1->den * r2->den;
    return s;
}

// Libera la memoria asociada al número racional
void deleteRacional(Racional r) {
    free(r);
}