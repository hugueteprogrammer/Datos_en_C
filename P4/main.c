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

void vaciarPila(tItemL *d) {
    while (!isEmptyStack(d->bidStack)) {
        pop(&d->bidStack);
    }
}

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

void delete(tConsoleId Id, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        printf("* Delete: console %s seller %s brand %s price %.2f bids %i\n",
               d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice, d.bidCounter);
        vaciarPila(&d);
        deleteAtPosition(p, l);
    } else {
        printf("+ Error: Delete not possible\n");
    }
}

void bid(tConsoleId Id, tUserId bidder, tConsolePrice consolePrice, tList *l) {
    tPosL p = findItem(Id, *l);

    if (p != LNULL) {
        tItemL d = getItem(p, *l);
        tConsolePrice currentPrice = isEmptyStack(d.bidStack) ? d.consolePrice : peek(d.bidStack).consolePrice;

        if (consolePrice > currentPrice && strcmp(d.seller, bidder) != 0) {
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
            vaciarPila(&d);
            deleteAtPosition(p, l);
        }
    }
}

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
                vaciarPila(&d);
                d.bidCounter = 0;
                updateItem(d, p, l);
                iteraciones++;
            }
            p = next(p, *l);
        }

        if (iteraciones == 0) {
            printf("+ Error: InvalidateBids not possible\n");
        }
    } else {
        printf("+ Error: InvalidateBids not possible\n");
    }
}

void Remove(tList *l) {
    if (!isEmptyList(*l)) {
        tPosL p = first(*l);
        int iteraciones = 0;

        while (p != LNULL) {
            tItemL consola = getItem(p, *l);
            if (consola.bidCounter == 0) {
                tPosL prev = previous(p, *l);
                printf("Removing console %s seller %s brand %s price %.2f bids %d\n",
                       consola.consoleId, consola.seller, cambiobrand(consola.consoleBrand), consola.consolePrice, consola.bidCounter);
                vaciarPila(&consola);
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
    } else {
        printf("+ Error: Remove not possible\n");
    }
}

void withdrawAll(tUserId Id, tList *l) {
    int sum = 0, borradas = 0, iteraciones = 0;

    if (!isEmptyList(*l)) {
        tPosL p = first(*l);
        while (p != LNULL) {
            int bidsRemoved = 0;
            tItemL d = getItem(p, *l);

            while (!isEmptyStack(d.bidStack) && strcmp(peek(d.bidStack).bidder, Id) == 0) {
                pop(&d.bidStack);
                bidsRemoved++;
            }

            if (bidsRemoved > 0) {
                sum += bidsRemoved;
                iteraciones++;
                if (!isEmptyStack(d.bidStack)) {
                    printf("Console %s: %i bids withdrawn\n", d.consoleId, bidsRemoved);
                    d.bidCounter = d.bidCounter - bidsRemoved;
                    updateItem(d, p, l);
                    p = next(p, *l);
                } else {
                    tPosL prev = previous(p, *l);
                    printf("Console %s: %i bids withdrawn (deleted)\n", d.consoleId, bidsRemoved);
                    deleteAtPosition(p, l);
                    borradas++;
                    p = (prev == LNULL) ? first(*l) : next(prev, *l);
                }
            } else {
                p = next(p, *l);
            }
        }
        printf("\nBidder %s: %d bids withdrawn in %d consoles (%d deleted)\n", Id, sum, iteraciones, borradas);
    } else {
        printf("+ Error: WithdrawAll not possible\n");
    }
}

void stats(tList *l) {
    tPosL p;
    int nintendoCount = 0, segaCount = 0;
    float nintendoTotal = 0, segaTotal = 0;
    float averagenintendo = 0, averagesega = 0;
    float bestIncrease = 0;
    bool best = false;
    tItemL bestItem;

    if (!isEmptyList(*l)) {
        for (p = first(*l); p != LNULL; p = next(p, *l)) {
            tItemL d = getItem(p, *l);
            printf("Console %s seller %s brand %s price %.2f",
                   d.consoleId, d.seller, cambiobrand(d.consoleBrand), d.consolePrice);

            if (d.bidCounter > 0 && !isEmptyStack(d.bidStack) && d.consolePrice != 0) {
                tItemS topBid = peek(d.bidStack);
                printf(" bids %i top bidder %s\n", d.bidCounter, topBid.bidder);
                float increase = ((topBid.consolePrice - d.consolePrice) / d.consolePrice) * 100;
                if (increase > bestIncrease) {
                    bestItem = d;
                    bestIncrease = increase;
                    best = true;
                }
            } else {
                printf(". No bids\n");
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

        if (best && !isEmptyStack(bestItem.bidStack)) {
            tItemS topBid = peek(bestItem.bidStack);
            float increase = ((topBid.consolePrice - bestItem.consolePrice) / bestItem.consolePrice) * 100;
            printf("Top bid: console %s seller %s brand %s price %.2f bidder %s top price %.2f increase %.2f%%\n",
                   bestItem.consoleId, bestItem.seller, cambiobrand(bestItem.consoleBrand), bestItem.consolePrice, topBid.bidder, topBid.consolePrice, increase);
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