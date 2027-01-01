/*
 * AUTHOR 1: Victor Devesa Fernández
 * AUTHOR 2: Hugo Fernández Hernández 
 */

#include <stdio.h>
#include <string.h>
#ifdef DYNAMIC_LIST
#include "dynamic_list.h"
#endif
#ifdef STATIC_LIST
#include "static_list.h"
#endif

void print_list(tList list) {
    tPosL pos;
    tItemL item;

    printf("(");
    if (!isEmptyList(list)) {
        pos = first(list);
        while (pos != LNULL) {
            item = getItem(pos, list);
            printf(" %s price %.2f", item.consoleId, item.consolePrice);
            pos = next(pos, list);
        }
    }
    printf(" )\n");
}

int main() {
    tList list;
    tPosL pos;
    tItemL item1, item2;

    /* init */
    item1.consoleBrand = nintendo;
    strcpy(item1.seller, "user1");
    item1.consolePrice = 100;


    /* create */
    createEmptyList(&list);
    print_list(list);


    /* insert */
    strcpy(item1.consoleId, "c3");
    insertItem(item1, &list);
    print_list(list);

    strcpy(item1.consoleId, "c1");
    insertItem(item1, &list);
    print_list(list);

    strcpy(item1.consoleId, "c5");
    insertItem(item1, &list);
    print_list(list);

    strcpy(item1.consoleId, "c2");
    insertItem(item1, &list);
    print_list(list);

    strcpy(item1.consoleId, "c4");
    insertItem(item1, &list);
    print_list(list);


    /* find */
    pos = findItem("c33", list);
    if (pos == LNULL) {
        printf("c33 Not found\n");
    }

    pos = findItem("c3", list);
    item2 = getItem(pos, list);
    printf("%s\n", item2.consoleId);


    /* update */
    item2.consolePrice = 500;
    updateItem(item2, pos, &list);
    item2 = getItem(pos, list);
    printf("%s\n", item2.consoleId);
    print_list(list);


    /* remove */
    deleteAtPosition(next(first(list),list), &list);
    print_list(list);

    deleteAtPosition(previous(last(list),list), &list);
    print_list(list);

    deleteAtPosition(first(list),&list);
    print_list(list);

    deleteAtPosition(last(list),&list);
    print_list(list);

    deleteAtPosition(first(list),&list);
    print_list(list);

    insertItem(item1, &list);
    print_list(list);

}