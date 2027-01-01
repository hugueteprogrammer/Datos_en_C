/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#ifndef RACIONAL_STRUCT_H
#define RACIONAL_STRUCT_H

typedef struct Data Racional;
struct Data {
    int num;
    int den;
};

Racional createRacional(int num, int den);
int numerador(Racional r);
int denominador(Racional r);
Racional suma(Racional r1, Racional r2);
void deleteRacional(Racional r);

#endif // RACIONAL_STRUCT_H