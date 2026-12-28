#ifndef GIOCO_H
#define GIOCO_H

#include "strutture.h"

int menu_accampamento(int giorni, magazzino* mgzn);
void sera(void);
naufrago* risolvi_casella(naufrago* head, naufrago* scelto, char matrix[][9], int visibilita[][9], int riga, int colonna, magazzino* mgzn);
naufrago* spedizione(naufrago* head, char matrix[][9], int visibilita[][9], magazzino *mgzn);
void partita(void);

#endif
