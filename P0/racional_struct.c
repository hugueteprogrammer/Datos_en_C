#include "racional_struct.h"

Racional createRacional(int num, int den) {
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
Racional sum(Racional r1, Racional r2) {
    Racional s;
    s.num= r1.num * r2.den + r1.den * r2.num;
    s.den = r1.den * r2.den;
    return s;
}