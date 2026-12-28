#ifndef SQUADRA_H
#define SQUADRA_H
#include "strutture.h"

extern int contatore_universale; //dice che da qualche altra parte questa variabile è già creata

naufrago* crea_naufrago(void);
naufrago* aggiungi_naufrago(naufrago* head, naufrago* nuovo);
magazzino* crea_magazzino(void);
void stampa_squadra(naufrago* head);
naufrago* trova_naufrago(naufrago* head, int n);
naufrago* rimuovi_naufrago(naufrago* head, int n);

#endif
