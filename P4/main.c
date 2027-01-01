#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "console_list.h"
#define MAX_BUFFER 255

/*Objetivo: Vaciar una pila de pujas
 *Entrada: Un item de una lista
 *Salida: El mismo item con la pila de pujas vacías
 *PreCD: la lista está inicializada
 */
void vaciarPila(tItemL *d) {
    while (!isEmptyStack(d->bidStack)) {
        pop(&d->bidStack); //borramos pujas de la lista hasta que la pila esté vacía
    }
}
//como console_brand es un enum y se nos pide que se pase a char, lo hacemos con estas dos funciones
/* Objetivo: Obtener un enum a partir del char param3.
 * Entrada: un elemento tipo char.
 * Salida: un elemento tipo enum.
 * PreCD: 'param3' es una cadena de caracteres válida.
 */
tConsoleBrand cambioparam(char *param3) { //primero se ve el valor de param3 para introducirlo en el valor de tipo tConsoleBrand
    if (strcmp(param3, "nintendo") == 0) {
        return nintendo;
    }
    return sega;
}
/* Objetivo: Obtener un char a partir del enum creado en la función cambioparam.
 * Entrada: un elemento tipo enum
 * Salida: un elemento tipo char
 */
char* cambiobrand(tConsoleBrand console_brand) { //luego el valor de console brand se cambia de enum a char mediante esta función
    if (console_brand == nintendo) {
        return "nintendo";
    }
    return "sega";
}
/* Objetivo: Alta de una nueva consola.
 * Entrada: los ids de las consolas, sus vendedores, la marca, su precio y la lista que los contiene.
 * PreCD: la lista está inicializada
 */
void new(tConsoleId Id, tUserId seller, tConsoleBrand consoleBrand, tConsolePrice consolePrice, tList *l){
    tPosL p = findItem(Id, *l);//Buscamos si en la lista ya existe una consola con ese Id

    if (p==LNULL) { //En caso de que no exista una consola con ese "id" procedemos
        tItemL d;
        d.bidCounter=0;//Nadie ha pujado por la consola aún
        strcpy(d.seller, seller);//A continuación rellenamos los datos del nuevo Item con lo que nos ha sido aportado por el usuario
        d.consoleBrand=consoleBrand;
        d.consolePrice=consolePrice;
        strcpy(d.consoleId,Id);
        createEmptyStack(&d.bidStack); //creamos una nueva pila vacía
        if (insertItem(d, l)){//Insertamos el nuevo Item
            printf("* New: console %s seller %s brand %s price %.2f \n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);
        }
        else {
            printf("+ Error: New not possible \n");
        }
    }
    else {//En caso de que ya exista una consola con ese "id" devolvemos error
        printf("+ Error: New not possible \n");
    }
}
/* Objetivo: Baja de una consola.
 * Entrada: los ids y la lista que los contiene
 * PreCD: la lista está inicializada
 */
void delete(tConsoleId Id, tList *l){
    tPosL p = findItem(Id, *l);//Buscamos la posición del item que el usuario quiere borrar
    if (p!=LNULL) {//El item existe en la lista
        tItemL d = getItem(p, *l);//Conseguimos el item para rellenar los datos del mensaje
        printf("* Delete: console %s seller %s brand %s price %.2f bids %i \n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        vaciarPila(&d);//Vaciamos la pila de pujas de la consola
        deleteAtPosition(p, l);//Borramos el item de la lista
    }
    else {//El item no existe en la lista
        printf("+ Error: Delete not possible \n");
    }
}
/* Objetivo: Puja por una determinada consola
 * Entrada: los ids de las consolas, su vendedor, su precio y la lista que las contiene
 * PreCD: la lista está inicializada
 */
void bid(tConsoleId Id, tUserId seller, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);//Buscamos el item por el que el usuario quiere pujar
    if (p!=LNULL) {//Si el item que buscamos existe en la lista procedemos
        tItemL d = getItem(p, *l);
        if (consolePrice>d.consolePrice && strcmp(d.seller,seller)!=0) { //para que se pueda hacer una puja, el precio de esta ha de ser mayor que el que tenía
            tItemS newBid;//A continuación rellenamos los datos del nuevo Item con lo que nos ha sido aportado por el usuario
            strcpy(newBid.bidder, seller);
            newBid.consolePrice = consolePrice;
            if(push(newBid, &d.bidStack)) {// Agregamos la puja a la pila
                d.bidCounter++; //y se suma una puja actualizando después el item
                updateItem(d, p, l);//y actualizamos la lista
                printf("* Bid: console %s bidder %s brand %s price %.2f bids %i\n", d.consoleId, peek(d.bidStack).bidder, cambiobrand(d.consoleBrand), consolePrice, d.bidCounter);
            }
            else {
                printf("+ Error: Bid not possible \n");//La puja no se ha podido realizar, ya que el contador de pujas está lleno
            }
        }
        else {
            printf("+ Error: Bid not possible \n");//En caso de que la nueva puja sea menor a la anterior
        }
    }
    else {
        printf("+ Error: Bid not possible \n");//En caso de que no se encuentre el item en la lista
    }
}
/* Objetivo: Se asigna el ganador de la puja por una consola
 * Entrada: El "id" de la consola y la lista que la contiene
 * PreCD: la lista está inicializada
 */
void award(tConsoleId Id, tList *l) {
    tPosL p = findItem(Id, *l);//Consigo la posición de la consola con el "id" que recibe la función
    if(p==LNULL) {//Comprobamos si la consola existe en la lista o si la pila de pujas de la consola está vacía
        printf("+ Error: Award not possible\n");//En caso de que la consola no exista en la lista devolvemos Error
    }
    else {
        tItemL d = getItem(p,*l);//Consigo la consola
        if (d.bidCounter==0) {
            printf("+ Error: Award not possible\n"); //En caso de que no se hayan hecho pujas, se saca Error.
        }
        else {
            tItemS b = peek(d.bidStack);//Conseguimos el primer elemento de la pila de pujas
            printf("* Award: console %s bidder %s brand %s price %.2f\n", Id, b.bidder,cambiobrand(d.consoleBrand),b.consolePrice);
            vaciarPila(&d);//Vaciamos la pila de pujas de la consola
            deleteAtPosition(p, l);//Borramos la consola de la lista
        }
    }
}
/* Objetivo: Se eliminan las pujas de aquellas consolas con un número de pujas excesivo.
 * Entrada: una lista
 * PreCD: la lista está inicializada
 */
void InvalidateBids(tList *l) {
    if(!isEmptyList(*l)) {//Si la lista no está vacía procedemos con el funcionamiento normal de la función
        int cnt = 0, sum = 0, iteraciones = 0; //cnt cuenta las consolas totales, sum la suma de pujas e iteraciones el número de pujas invalidadas
        float media = 0;
        tPosL p = first(*l);//Posición en la que iniciamos el bucle
        while(p!=LNULL) {
            cnt ++;
            sum += getItem(p,*l).bidCounter;//Accedemos al elemento en la posición p y añadimos su cantidad de pujas a la suma
            p = next(p,*l);
        }
        media = (float)sum/(float)cnt;//Asignamos el valor de la media
        p = first(*l);//Volvemos a definir "p" como el primero de la lista
        while(p!=LNULL) {
            tItemL d = getItem(p,*l); //Obtenemos la consola que ocupa la posición en la que estamos en el bucle
            if((float)d.bidCounter>2*media) {
                printf("* InvalidateBids: console %s seller %s brand %s price %.2f bids %d average bids %.2f\n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter, media);
                vaciarPila(&d);//Vaciamos la pila de pujas de la consola
                d.bidCounter = 0;//Ponemos el contador de pujas a 0
                updateItem(d, p, l);//Actualizamos la consola después de borrar la pila
                iteraciones ++;
            }
            p = next(p,*l);//después de actualizar, se avanza en la lista
        }
        if(iteraciones==0) {//Si no se ha borrado ninguna pila
            printf("+ Error: InvalidateBids not possible\n");
        }
    }
    else {//Si la lista está vacía
        printf("+ Error: InvalidateBids not possible\n");
    }
}
/* Objetivo: Elimina las consolas sin pujas.
 * Entrada: una lista
 * PreCD: la lista está inicializada
 */
void Remove(tList *l) {
    if (!isEmptyList(*l)) {
        tPosL p =first(*l);
        int iteraciones = 0; //creamos una variable para controlar si se ha borrado o no
        while(p!=LNULL) {//Recorremos la lista entera desde el primer elemento
            tItemL consola = getItem(p,*l); //creamos una variable para guardar los items
            if(consola.bidCounter==0) {//Si el numero de pujas en la consola es 0 la borramos de la lista
                printf("Removing console %s seller %s brand %s price %.2f bids %d\n", consola.consoleId, consola.seller, cambiobrand(consola.consoleBrand), consola.consolePrice, consola.bidCounter);
                vaciarPila(&consola);//Vaciamos la pila de pujas de la consola
                deleteAtPosition(p, l);//Borramos la consola de la lista
                iteraciones ++;
            }
            p = next(p, *l); //Avanzamos en la lista
        }
        if(iteraciones==0) {//En caso de que no se halla borrado ninguna consola
            printf("+ Error: Remove not possible\n");
        }
    }
    else {
        printf("+ Error: Remove not possible\n");
    }
}
/* Objetivo: Eliminar de la parte superior de la pila de pujas todas aquellas pujas del usuario indicado hasta encontrar una puja de un usuario distinto.
 * Si una pila queda vacía como resultado de realizar este borrado, entonces también deberemos eliminar dicha consola de la lista.
 * Sin embargo, si la pila estaba ya vacía inicialmente, no haremos nada con esa consola.
 * Entrada: La lista y el usuario
 * Salida: La lista modificada
 */
void withdrawAll(tUserId Id,tList *l) {
    int sum = 0, borradas = 0, iteraciones = 0;
    if (!isEmptyList(*l)) {
        tPosL p = first(*l);
        while(p!=LNULL) {
            int bidsRemoved = 0;
            tItemL d = getItem(p,*l);
            while(!isEmptyStack(d.bidStack) && strcmp(peek(d.bidStack).bidder,Id)==0) {
                pop(&d.bidStack);
                bidsRemoved++;
            }
            if (bidsRemoved>0) {
                sum += bidsRemoved;
                iteraciones ++;
                if (!isEmptyStack(d.bidStack)) {
                    printf("Console %s: %i bids withdrawn\n", d.consoleId, bidsRemoved);
                    d.bidCounter = d.bidCounter - bidsRemoved;
                    updateItem(d, p, l);
                }
                else {
                    printf("Console %s: %i bids withdrawn (deleted)\n", d.consoleId, bidsRemoved);
                    deleteAtPosition(p, l);
                    borradas++;
                }
            }
            p = next(p,*l);
        }
        printf("\nBidder %s: %d bids withdrawn in %d consoles (%d deleted)\n", Id, sum, iteraciones, borradas);
    }
    else {
        printf("+ Error: WithdrawAll not possible\n");
    }
}
/* Objetivo: Listado de las consolas y sus datos.
 * Entrada: una lista
 * PreCD: la lista está inicializada
 */
void stats(tList *l) {
    tPosL p; //inicializamos las variables que controlan cuantas consolas de cada tipo hay, el precio total y su media.
    int nintendoCount = 0, segaCount = 0;
    float nintendoTotal = 0, segaTotal = 0;
    float averagenintendo = 0, averagesega = 0;
    float bestIncrease = 0; //otra variable para guardar la mayor subida
    bool best = false; //y otra para guardar si se ha encontrado la mejor puja
    tItemL bestItem; //creamos un array para ordenar los items de la lista

    if (!isEmptyList(*l)) {//si la lista no está vacía, procedemos
        for (p = first(*l); p != LNULL; p = next(p, *l)) {
            tItemL d = getItem(p, *l);
            printf("Console %s seller %s brand %s price %.2f", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);
            if (d.bidCounter > 0 && !isEmptyStack(d.bidStack) && d.consolePrice != 0) {
                tItemS topBid = peek(d.bidStack);
                printf(" bids %i top bidder %s\n",d.bidCounter, topBid.bidder);
                float increase = ((topBid.consolePrice - d.consolePrice) / d.consolePrice) * 100;
                if (increase > bestIncrease) {//se van comparando los índices y las subidas hasta encontrar la mejor.
                    bestItem = d;
                    bestIncrease = increase;
                    best = true;
                }
            }
            else {
                printf(". No bids\n");
            }
            if (d.consoleBrand == nintendo) { //aquí se cuentan las veces que aparecen consolas nintendo y su precio
                nintendoCount++;
                nintendoTotal += d.consolePrice;
            }
            else { //aquí lo mismo que en el if anterior pero con las de sega
                segaCount++;
                segaTotal += d.consolePrice;
            }
        }
        if (nintendoCount == 0 || nintendoTotal == 0) { //se hace esto para evitar que salga un valor infinito o nulo
            averagenintendo = 0;
        }
        else {
            averagenintendo = nintendoTotal / (float)nintendoCount;//se cambia el tipo de nintendoCount de int a float
        }
        if (segaCount == 0 || segaTotal == 0) { //se hace esto para evitar que salga un valor infinito o nulo
            averagesega = 0;
        }
        else {
            averagesega = segaTotal / (float)segaCount; //se cambia el tipo de segaCount de int a float
        }
        printf("\nBrand     Consoles    Price  Average\n");
        printf("Nintendo  %8d %8.2f %8.2f\n", nintendoCount, nintendoTotal, averagenintendo);
        printf("Sega      %8d %8.2f %8.2f\n", segaCount, segaTotal, averagesega);

        if (best == true && !isEmptyStack(bestItem.bidStack)) {//si se ha encontrado un indice se saca por pantalla lo pedido siempre y cuando la pila no sea vacía.
                tItemS topBid = peek(bestItem.bidStack);
                float increase = (topBid.consolePrice - bestItem.consolePrice) / bestItem.consolePrice * 100;
                printf("Top bid: console %s seller %s brand %s price %.2f bidder %s top price %.2f increase %.2f%%\n",bestItem.consoleId, bestItem.seller, cambiobrand(bestItem.consoleBrand), bestItem.consolePrice, topBid.bidder, topBid.consolePrice, increase);
        }
        else { //en caso de no encontrarse un indice, se devuelve error
            printf("Top bid not possible\n");
        }
    }
    else { //en caso de que la lista este vacía, se devuelve error
        printf("+ Error: Stats not possible\n");
    }
}
void processCommand(char *commandNumber, char command, char *param1, char *param2, char *param3, char *param4, tList *l) {
printf("********************\n");
    switch (command) {
        case 'N':
            printf("%s %c: console %s seller %s brand %s price %s\n", commandNumber, command, param1, param2, param3, param4);
            new(param1, param2, cambioparam(param3), atof(param4), l); //hay que cambiar el tipo de param4 de char a float, para ello usamos atof
            break;
        case 'D':
            printf("%s %c: console %s\n", commandNumber, command, param1);
            delete(param1, l);
            break;
        case 'B':
            printf("%s %c: console %s bidder %s price %s\n", commandNumber, command, param1, param2, param3);
            bid(param1, param2, atof(param3), l); //hay que cambiar el tipo de param3 de char a float, para ello usamos atof
            break;
        case 'A':
            printf("%s %c: console %s\n", commandNumber, command, param1);
            award(param1, l);
            break;
        case 'W':
            printf("%s %c: bidder %s\n", commandNumber, command, param1);
            withdrawAll(param1, l);
            break;
        case 'R':
            printf("%s %c\n", commandNumber, command);
            Remove(l);
            break;
        case 'S':
            printf("%s %c\n", commandNumber, command);
            stats(l);
            break;
        case 'I':
            printf("%s %c\n", commandNumber, command);
            InvalidateBids(l);
            break;
        default:
            printf("* Error: Command not found \n");
            break;
    }
}
void readTasks(char *filename) {
    tList l;
    createEmptyList(&l);
    FILE *f = NULL;
    char *commandNumber, *command, *param1, *param2, *param3, *param4;
    const char delimiters[] = " \n\r";
    char buffer[MAX_BUFFER];

    f = fopen(filename, "r");

    if (f != NULL) {
        while (fgets(buffer, MAX_BUFFER, f)) {
            commandNumber = strtok(buffer, delimiters);
            command = strtok(NULL, delimiters);
            param1 = strtok(NULL, delimiters);
            param2 = strtok(NULL, delimiters);
            param3 = strtok(NULL, delimiters);
            param4 = strtok(NULL, delimiters);

            processCommand(commandNumber, command[0], param1, param2, param3, param4, &l);
        }
        fclose(f);

    } else {
        printf("Cannot open file %s.\n", filename);
    }
}
int main(int nargs, char **args) {
    char *file_name = "new.txt";

    if (nargs > 1) {
        file_name = args[1];
    } else {
        #ifdef INPUT_FILE
        file_name = INPUT_FILE;
        #endif
    }

    readTasks(file_name);

    return 0;
}