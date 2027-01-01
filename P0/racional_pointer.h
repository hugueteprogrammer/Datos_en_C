/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#ifndef RACIONAL_POINTER_H
#define RACIONAL_POINTER_H

typedef struct Data* Racional;
struct Data {
    int num;
    int den;
};

Racional createRacional(int num, int den);
int numerador(Racional r);
int denominador(Racional r);
Racional suma(Racional r1, Racional r2);
void deleteRacional(Racional r);

#endif // RACIONAL_POINTER_H