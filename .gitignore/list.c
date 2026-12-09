#include <stdlib.h>
#include <stdbool.h>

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

typedef struct magazzino{
    int cibo;
    int acqua;
    int legno;
    int corda;
    bool oggetto;
}magazzino;

magazzino* crea_magazzino(void){ //di tipo magazzino* così nel main ho
                                 //magazzino* m = crea_magazzino()
                                 //mi passa l'indirizzo di m creato nell'heap così ho già un puntatore ed è più comodo se dovessi passarlo ad altre funzioni, passo m e non &m basta che poi lo dereferenzio con ->
    magazzino* m = malloc(sizeof(magazzino)); 
    if(m==NULL) return NULL;
    m->cibo = 8;
    m->acqua = 8;
    m->legno = 0;
    m->corda = 0;
    m->oggetto = 0;
    return m;
}

int main(){

    

    return 0;

}
