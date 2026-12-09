#include <stdlib.h>

int contatore_universale = 1;

typedef struct naufrago{
    int nome;
    int punti_salute;
    struct naufrago* next;
}naufrago;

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
    //appoggio punta allo stesso indirizzo di head, modificando appoggio modifichi anche head
    if(appoggio == NULL) return nuovo; //se la testa è vuota, ritorno il nuovo naufrago
    while(appoggio->next!=NULL){
        appoggio = appoggio->next;
    }
    appoggio->next = nuovo;
    //devo restituire la lista completa, mi serve un puntatore d'appoggio sennò restituirei solo l'ultimo elemento della lista 
    return head;
}

int main(){

    naufrago* head = crea_naufrago();
    

    return 0;

}
