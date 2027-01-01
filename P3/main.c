/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 3
 * AUTHOR 1: ***************************** LOGIN 1: **********
 * AUTHOR 2: ***************************** LOGIN 2: **********
 * GROUP: *.*
 * DATE: ** / ** / **
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

#define MAX_BUFFER 255

#ifdef DYNAMIC_LIST
#include "dynamic_list.h"
#endif
#ifdef STATIC_LIST
#include "static_list.h"
#endif

//como console_brand es un enum y se nos pide que se pase a char, lo hacemos con estas dos funciones
tConsoleBrand cambioparam(char *param3) { //primero se ve el valor de param3 para introducirlo en el valor de tipo tConsoleBrand
    if (strcmp(param3, "nintendo") == 0) {
        return nintendo;
    }
    return sega;
}
char* cambiobrand(tConsoleBrand console_brand) { //luego el valor de console brand se cambia de enum a char mediante esta funcion
    if (console_brand == nintendo) {
        return "nintendo";
    }
    return "sega";
}
void new(tConsoleId Id, tUserId seller, tConsoleBrand consoleBrand, tConsolePrice consolePrice, tList *l){
    tPosL p = findItem(Id, *l);//Buscamos si en la lista ya exite una consola con ese Id

    if (p==LNULL) {//En caso de que no exista una consola con ese Id procedemos
        tItemL d;
        d.bidCounter=0;//Nadie ha pujado por la consola aún
        strcpy(d.seller, seller);//A continuación rellenamos los datos del nuevo Item con lo que nos ha sido aportado por el usuario
        d.consoleBrand=consoleBrand;
        d.consolePrice=consolePrice;
        strcpy(d.consoleId,Id);
        if (insertItem(d, l)) {
            //Insertamos el nuevo Item al final de la lista
            printf("* New: console %s seller %s brand %s price %.2f \n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);
        }
        else {
            printf("+ Error: New not possible \n");
        }
    }
    else {//En caso de que ya exista una consola con ese Id devolvemos error
        printf("+ Error: New not possible \n");
    }
}
void delete(tConsoleId Id, tList *l){
    tPosL p = findItem(Id, *l);//Buscamos la posición del item que el usuario quiere borrar

    if (p!=LNULL) {//El item existe en la lista
        tItemL d = getItem(p, *l);//Conseguimos el item para rellenar los datos del mensaje
        printf("* Delete: console %s seller %s brand %s price %.2f bids %i \n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        deleteAtPosition(p, l);//Borramos el item de la lista
    }
    else {//El item no exite en la lista
        printf("+ Error: Delete not possible \n");
    }
}
void bid(tConsoleId Id, tUserId seller, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);//Buscamos el item por el que el usuario quiere pujar
    if (p!=LNULL) {//El item que buscamos existe en la lista
        tItemL d = getItem(p, *l);
        if (consolePrice>d.consolePrice) { //para que se pueda hacer una puja, el precio de esta ha de ser mayor que el que tenia
            strcpy(seller, d.seller); //el seller no cambia
            d.consolePrice = consolePrice; //se actualiza el precio
            d.bidCounter++; //y se suma una puja actualizando despues el item
            updateItem(d, p, l);
            printf("* Bid: console %s seller %s brand %s price %.2f bids %i\n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        }
        else {
            printf("+ Error: Bid not possible \n");//En caso de que la nueva puja sea menor a la anterior
        }
    }
    else {
        printf("+ Error: Bid not possible \n");//En caso de que no se encuentre el item en la lista
    }
}
void stats(tList l) {
    tPosL p; //inicializamos las variables
    int nintendoCount = 0, segaCount = 0;
    float nintendoTotal = 0, segaTotal = 0;
    float averagenintendo = 0, averagesega = 0;
    tItemL Array[MAX_BUFFER]; //creamos un array para ordenar los items de la lista
    int cnt = 0;

    if (!isEmptyList(l)){
        for (p = first(l); p != LNULL; p = next(p, l)) {
            Array[cnt++] = getItem(p, l); //en cada posición del array se mete un elemento de la lista
        }
        // ordenamos por id de consola de menor a mayor
        for (int i = 0; i < cnt - 1; i++) {
            for (int j = i + 1; j < cnt; j++) {
                if (strcmp(Array[i].consoleId, Array[j].consoleId) > 0) {
                    tItemL temp = Array[i];
                    Array[i] = Array[j];
                    Array[j] = temp;
                }
            }
        }
        // imprimimos los datos ya ordenados
        for (int i = 0; i < cnt; i++) {
            tItemL d = Array[i];
            printf("Console %s seller %s brand %s price %.2f bids %i \n", d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
            if (d.consoleBrand == nintendo) { //aqui se cuentan las veces que aparecen consolas nintendo y su precio
                nintendoCount++;
                nintendoTotal += d.consolePrice;
            } else { // aqui lo mismo que en el if anteior pero con las de sega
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
        case 'S':
            printf("%s %c\n", commandNumber, command);
            stats(*l);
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






