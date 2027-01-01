/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 3
 * AUTHOR 1: ***************************** LOGIN 1: **********
 * AUTHOR 2: ***************************** LOGIN 2: **********
 * GROUP: *.*
 * DATE: ** / ** / **
 */

#include "static_list.h"

#include <string.h>

void createEmptyList(tList *L) {
    L->lastPos = LNULL;
}

bool isEmptyList(tList L) {
    return L.lastPos == LNULL;
}

tPosL first(tList L) {
    return 0;
}

tPosL last(tList L) {
    return L.lastPos;
}

tPosL next(tPosL p, tList L) {
    if (p==L.lastPos) {
        return LNULL;
    }
    else {
        return ++p;
    }
}

tPosL previous (tPosL p, tList L) {
    return --p;
}

bool insertItem (tItemL d, tList* L) {
    tPosL p;

    if (L->lastPos == MAX-1) {
        return false;
    }
    else {
        if (isEmptyList(*L)||strcmp(d.consoleId, L->data[L->lastPos].consoleId)>0) {
            L->lastPos++;
            L->data[L->lastPos] = d;
        }
        else {
            L->lastPos++;
            for (p=L->lastPos; p > 0 && strcmp(d.consoleId,L->data[p-1].consoleId)<0;p--) {
                L->data[p] = L->data[p-1];
            }
            L->data[p] = d;
        }
        return true;
    }
}

void deleteAtPosition (tPosL p, tList* L) {
    tPosL q;
    for (q=p; q<L->lastPos; q++) {
        L->data[q] = L->data[q+1];
    }
    L->lastPos--;
}

tItemL getItem (tPosL p, tList L) {
    return L.data[p];
}

void updateItem (tItemL d, tPosL p, tList* L) {
    L->data[p] = d;
}

tPosL findItem (tConsoleId Id, tList L) {
    tPosL p;
    if (L.lastPos == LNULL) {
        return LNULL;
    }
    if (strcmp(Id, L.data[0].consoleId)<0 || strcmp(Id, L.data[L.lastPos].consoleId)>0){
        return LNULL;
    }
    for (p=0; (p <= L.lastPos) && (strcmp(L.data[p].consoleId, Id)<0); p++);
    if (p <= L.lastPos && strcmp(L.data[p].consoleId, Id)==0) {
        return p;
    }
    return LNULL;
}
