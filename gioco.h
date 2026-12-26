#ifndef GIOCO_H
#define GIOCO_H

#include "strutture.h"

int menu_accampamento(int giorni, magazzino* mgzn);
void sera(void);
void spedizione(naufrago* head, char matrix[][9], int visibilita[][9]);
void partita(void);

#endif
