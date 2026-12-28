#ifndef GIOCO_H
#define GIOCO_H

#include "strutture.h"

void menu_principale(void);
int menu_accampamento(int giorni, magazzino* mgzn);
naufrago* sera(naufrago* head, magazzino* mgzn);
naufrago* risolvi_casella(naufrago* head, naufrago* scelto, char matrix[][9], int visibilita[][9], int riga, int colonna, magazzino* mgzn);
naufrago* spedizione(naufrago* head, char matrix[][9], int visibilita[][9], magazzino *mgzn);
void partita(void);

#endif
