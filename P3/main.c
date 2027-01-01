/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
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

tConsoleBrand cambioparam(char *param3) {
    if (strcmp(param3, "nintendo") == 0) {
        return nintendo;
    }
    return sega;
}

char* cambiobrand(tConsoleBrand console_brand) {
    if (console_brand == nintendo) {
        return "nintendo";
    }
    return "sega";
}

void new(tConsoleId Id, tUserId seller, tConsoleBrand consoleBrand, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p == LNULL) {
        tItemL d;
        d.bidCounter = 0;
        strcpy(d.seller, seller);
        d.consoleBrand = consoleBrand;
        d.consolePrice = consolePrice;
        strcpy(d.consoleId, Id);

        if (insertItem(d, l)) {
            printf("* New: console %s seller %s brand %s price %.2f\n",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);
        } else {
            printf("+ Error: New not possible\n");
        }
    } else {
        printf("+ Error: New not possible\n");
    }
}

void delete(tConsoleId Id, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        printf("* Delete: console %s seller %s brand %s price %.2f bids %i\n",
               d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        deleteAtPosition(p, l);
    } else {
        printf("+ Error: Delete not possible\n");
    }
}

void bid(tConsoleId Id, tUserId bidder, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        if (strcmp(bidder, d.seller) != 0 && consolePrice > d.consolePrice) {
            d.consolePrice = consolePrice;
            d.bidCounter++;
            updateItem(d, p, l);
            printf("* Bid: console %s seller %s brand %s price %.2f bids %i\n",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        } else {
            printf("+ Error: Bid not possible\n");
        }
    } else {
        printf("+ Error: Bid not possible\n");
    }
}

void stats(tList l) {
    tPosL p;
    int nintendoCount = 0, segaCount = 0;
    float nintendoTotal = 0, segaTotal = 0;
    float averagenintendo = 0, averagesega = 0;

    if (!isEmptyList(l)) {
        for (p = first(l); p != LNULL; p = next(p, l)) {
            tItemL d = getItem(p, l);
            printf("Console %s seller %s brand %s price %.2f bids %i\n",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);

            if (d.consoleBrand == nintendo) {
                nintendoCount++;
                nintendoTotal += d.consolePrice;
            } else {
                segaCount++;
                segaTotal += d.consolePrice;
            }
        }

        if (nintendoCount > 0) {
            averagenintendo = nintendoTotal / (float)nintendoCount;
        }
        if (segaCount > 0) {
            averagesega = segaTotal / (float)segaCount;
        }

        printf("\nBrand     Consoles    Price  Average\n");
        printf("Nintendo  %8d %8.2f %8.2f\n", nintendoCount, nintendoTotal, averagenintendo);
        printf("Sega      %8d %8.2f %8.2f\n", segaCount, segaTotal, averagesega);
    } else {
        printf("+ Error: Stats not possible\n");
    }
}

void processCommand(char *commandNumber, char command, char *param1, char *param2, char *param3, char *param4, tList *l) {
    printf("********************\n");
    switch (command) {
        case 'N':
            printf("%s %c: console %s seller %s brand %s price %s\n", commandNumber, command, param1, param2, param3, param4);
            new(param1, param2, cambioparam(param3), atof(param4), l);
            break;
        case 'D':
            printf("%s %c: console %s\n", commandNumber, command, param1);
            delete(param1, l);
            break;
        case 'B':
            printf("%s %c: console %s bidder %s price %s\n", commandNumber, command, param1, param2, param3);
            bid(param1, param2, atof(param3), l);
            break;
        case 'S':
            printf("%s %c\n", commandNumber, command);
            stats(*l);
            break;
        default:
            printf("* Error: Command not found\n");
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
            if (commandNumber == NULL || command == NULL) {
                continue;
            }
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

    while (!isEmptyList(l)) {
        deleteAtPosition(first(l), &l);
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