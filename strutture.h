#ifndef STRUTTURE_H
#define STRUTTURE_H

#include <stdbool.h>

typedef struct naufrago{
    int nome;
    int punti_salute;
    struct naufrago* next;
}naufrago;

typedef struct magazzino{
    int cibo;
    int acqua;
    int legna;
    int corda;
    bool oggetto;
}magazzino;


#endif
