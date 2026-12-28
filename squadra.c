#include <stdio.h>
#include <stdlib.h>
#include "squadra.h"

int contatore_universale = 1;

naufrago* crea_naufrago(void){
    naufrago* n = malloc(sizeof(naufrago));
    if(n==NULL) return NULL;
    n->nome = contatore_universale;
    contatore_universale += 1;
    n->punti_salute = 10;
    n->next = NULL;
    return n;
}

naufrago* aggiungi_naufrago(naufrago* head, naufrago* nuovo){
    naufrago* appoggio = head;
    if(appoggio == NULL) return nuovo;
    while(appoggio->next!=NULL){
        appoggio = appoggio->next;
    }
    appoggio->next = nuovo;
    return head;
}

magazzino* crea_magazzino(void){
    magazzino* m = malloc(sizeof(magazzino)); 
    if(m==NULL) return NULL;
    m->cibo = 8;
    m->acqua = 8;
    m->legna = 0;
    m->corda = 0;
    m->oggetto = 0;
    return m;
}

void stampa_squadra(naufrago* head){
    while(head!=NULL){
        printf("Naufrago %d; punti salute %d\n", head->nome, head->punti_salute);
        head = head->next;
    }
}

naufrago* trova_naufrago(naufrago* head, int n){
    naufrago* curr = head;
    while(curr != NULL){
        if(curr->nome == n)
            return curr;
        else
            curr = curr->next;
    }
    return NULL;
}

naufrago* rimuovi_naufrago(naufrago* head, int n){
    if(head == NULL)
        return NULL;
    if(head->nome == n){ //se il naufrago da rimuovere è il primo
        naufrago* new_head = head->next;
        free(head);
        return new_head;
    }
    naufrago* prev = head;
    naufrago* curr = head->next;
    
    while(curr!=NULL){ //nel caso il naufrago sia in mezzo alla lista
        if(curr->nome==n){
            prev->next = curr->next;
            free(curr);
            return head;
        }
        prev = curr;
        curr = curr->next;
    }
}
