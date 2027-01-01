/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "console_list.h"

#define MAX_BUFFER 255

tConsoleBrand cambioparam(char *param3) {
    if (strcmp(param3, "nintendo") == 0) {
        return nintendo;
    } else if (strcmp(param3, "sega") == 0) {
        return sega;
    } else {
        printf("Parametro invalido, se marca sega por defecto\n");
        return sega;
    }
}

char* cambiobrand(tConsoleBrand console_brand) {
    if (console_brand == nintendo) {
        return "nintendo";
    }
    return "sega";
}

/* Objetivo: Alta de una nueva consola.
 * Entrada: los ids de las consolas, sus vendedores, la marca, su precio y la lista que los contiene.
 */
void new(tConsoleId Id, tUserId seller, tConsoleBrand consoleBrand, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p == LNULL) {
        tItemL d;
        d.bidCounter = 0;
        strcpy(d.seller, seller);
        d.consoleBrand = consoleBrand;
        d.consolePrice = consolePrice;
        strcpy(d.consoleId, Id);
        createEmptyStack(&d.bidStack);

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

/* Objetivo: Baja de una consola.
 * Entrada: los ids y la lista que los contiene
 */
void delete(tConsoleId Id, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        printf("* Delete: console %s seller %s brand %s price %.2f bids %i\n",
               d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        while (!isEmptyStack(d.bidStack)) {
            pop(&d.bidStack);
        }
        deleteAtPosition(p, l);
    } else {
        printf("+ Error: Delete not possible\n");
    }
}

/* Objetivo: Puja por una determinada consola
 * Entrada: los ids de las consolas, el pujador, su precio y la lista que las contiene
 */
void bid(tConsoleId Id, tUserId bidder, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        tConsolePrice currentPrice = isEmptyStack(d.bidStack) ? d.consolePrice : peek(d.bidStack).consolePrice;

        if (strcmp(bidder, d.seller) != 0 && consolePrice > currentPrice) {
            tItemS newBid;
            strcpy(newBid.bidder, bidder);
            newBid.consolePrice = consolePrice;

            if (push(newBid, &d.bidStack)) {
                d.bidCounter++;
                updateItem(d, p, l);
                printf("* Bid: console %s bidder %s brand %s price %.2f bids %i\n",
                       d.consoleId, peek(d.bidStack).bidder, cambiobrand(d.consoleBrand), consolePrice, d.bidCounter);
            } else {
                printf("+ Error: Bid not possible\n");
            }
        } else {
            printf("+ Error: Bid not possible\n");
        }
    } else {
        printf("+ Error: Bid not possible\n");
    }
}

/* Objetivo: Se asigna el ganador de la puja por una consola
 * Entrada: El id de la consola y la lista que la contiene
 */
void award(tConsoleId Id, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p == LNULL) {
        printf("+ Error: Award not possible\n");
    } else {
        tItemL d = getItem(p, *l);
        if (d.bidCounter == 0 || isEmptyStack(d.bidStack)) {
            printf("+ Error: Award not possible\n");
        } else {
            tItemS b = peek(d.bidStack);
            printf("* Award: console %s bidder %s brand %s price %.2f\n",
                   Id, b.bidder, cambiobrand(d.consoleBrand), b.consolePrice);
            while (!isEmptyStack(d.bidStack)) {
                pop(&d.bidStack);
            }
            deleteAtPosition(p, l);
        }
    }
}

/* Objetivo: Se eliminan las pujas de aquellas consolas con un número de pujas excesivo.
 * Entrada: una lista
 */
void InvalidateBids(tList *l) {
    if (!isEmptyList(*l)) {
        int cnt = 0, sum = 0, iteraciones = 0;
        float media = 0;
        tPosL p = first(*l);

        while (p != LNULL) {
            cnt++;
            sum += getItem(p, *l).bidCounter;
            p = next(p, *l);
        }
        media = (float)sum / (float)cnt;

        p = first(*l);
        while (p != LNULL) {
            tItemL d = getItem(p, *l);
            if ((float)d.bidCounter > 2 * media) {
                printf("* InvalidateBids: console %s seller %s brand %s price %.2f bids %d average bids %.2f\n",
                       d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter, media);
                while (!isEmptyStack(d.bidStack)) {
                    pop(&d.bidStack);
                }
                d.bidCounter = 0;
                updateItem(d, p, l);
                iteraciones++;
            }
            p = next(p, *l);
        }

        if (iteraciones == 0) {
            printf("+ Error: Invalidate bids not possible\n");
        }
    } else {
        printf("+ Error: Invalidate bids not possible\n");
    }
}

/* Objetivo: Elimina las consolas sin pujas.
 * Entrada: una lista
 */
void Remove(tList *l) {
    tPosL p = first(*l);
    int iteraciones = 0;

    while (p != LNULL) {
        tItemL consola = getItem(p, *l);
        if (consola.bidCounter == 0) {
            tPosL prev = previous(p, *l);
            printf("Removing console %s seller %s brand %s price %.2f bids %d\n",
                   consola.consoleId, consola.seller, cambiobrand(consola.consoleBrand), consola.consolePrice, consola.bidCounter);
            while (!isEmptyStack(consola.bidStack)) {
                pop(&consola.bidStack);
            }
            deleteAtPosition(p, l);
            iteraciones++;
            p = (prev == LNULL) ? first(*l) : next(prev, *l);
        } else {
            p = next(p, *l);
        }
    }

    if (iteraciones == 0) {
        printf("+ Error: Remove not possible\n");
    }
}

/* Objetivo: Listado de las consolas y sus datos.
 * Entrada: una lista
 */
void stats(tList *l) {
    tPosL p, bestPos = LNULL;
    int nintendoCount = 0, segaCount = 0;
    float nintendoTotal = 0, segaTotal = 0;
    float averagenintendo = 0, averagesega = 0;
    float bestIncrease = 0;

    if (!isEmptyList(*l)) {
        for (p = first(*l); p != LNULL; p = next(p, *l)) {
            tItemL d = getItem(p, *l);
            printf("Console %s seller %s brand %s price %.2f",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);

            if (d.bidCounter == 0) {
                printf(". No bids\n");
            } else {
                tItemS topBid = peek(d.bidStack);
                printf(" bids %i top bidder %s\n", d.bidCounter, topBid.bidder);

                if (d.consolePrice != 0) {
                    float increase = ((topBid.consolePrice - d.consolePrice) / d.consolePrice) * 100;
                    if (increase > bestIncrease) {
                        bestIncrease = increase;
                        bestPos = p;
                    }
                }
            }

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

        if (bestPos != LNULL) {
            tItemL d = getItem(bestPos, *l);
            tItemS topBid = peek(d.bidStack);
            printf("Top bid: console %s seller %s brand %s price %.2f bidder %s top price %.2f increase %.2f%%\n",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, topBid.bidder, topBid.consolePrice, bestIncrease);
        } else {
            printf("Top bid not possible\n");
        }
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
        case 'A':
            printf("%s %c: console %s\n", commandNumber, command, param1);
            award(param1, l);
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