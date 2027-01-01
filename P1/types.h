/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * AUTHOR 1: Victor Devesa Fernández LOGIN 1: v.devesa
 * AUTHOR 2: Hugo Fernández Hernández LOGIN 2: hugo.fernandez.hernandez
 * GROUP: 4.1
 * DATE: 21 / 03 / 25
 */

#ifndef PRO2_2024_P1_TYPES_H
#define PRO2_2024_P1_TYPES_H

#define NAME_LENGTH_LIMIT 10

typedef char tUserId[NAME_LENGTH_LIMIT];
typedef char tConsoleId[NAME_LENGTH_LIMIT];
typedef enum {nintendo, sega} tConsoleBrand;
typedef float tConsolePrice;
typedef int tBidCounter;

typedef struct tItemL {
    tUserId seller;
    tConsoleId consoleId;
    tConsoleBrand consoleBrand;
    tConsolePrice consolePrice;
    tBidCounter bidCounter;
} tItemL;


#endif

