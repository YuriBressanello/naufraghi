#ifndef MAPPA_H
#define MAPPA_H

void mappa(char matrix[][9], int visibilita[][9]);
void stampa_mappa_visibile(char matrix[][9], int visibilita[][9], int riga, int colonna);
void rivela_sentiero(char matrix[][9], int visibilita[][9], int riga, int colonna);

#endif
