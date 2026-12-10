#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int contatore_universale = 1;
int giorni_trascorsi = 1;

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
    if(appoggio == NULL) return nuovo;
    while(appoggio->next!=NULL){
        appoggio = appoggio->next;
    }
    appoggio->next = nuovo;
    return head;
}

typedef struct magazzino{
    int cibo;
    int acqua;
    int legna;
    int corda;
    bool oggetto;
}magazzino;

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


int menu_partita(int giorni, int scelta_giornaliera, magazzino* mgzn){
    printf("Giorno %d su 30 | Naufraghi vivi %d | Cibo %d | Acqua %d | Legna %d | Corda %d\n", giorni, 4, mgzn->cibo, mgzn->acqua, mgzn->legna, mgzn->corda);
    printf("Oggetti chiave trovati: ");
    printf("Menu dell'accampamento:\n"
        "1. Intraprendi una spedizione\n"
        "2. Raccogli risorse nelle vicinanze\n"
        "3. Riposa\n"
        "4. Magazzino e squadra\n"
        "5. Laboratorio\n"
        "6. Esci\n"
        "Seleziona una delle opzioni del menu [1-6]: ");
    do{
        if(scanf("%d", &scelta_giornaliera) != 1)
            while(getchar() != '\n');
        if ((scelta_giornaliera < 1 || scelta_giornaliera > 6)){
            printf("Le opzioni sono da 1 a 6\n");
            printf("Menu dell'accampamento:\n"
                    "1. Intraprendi una spedizione\n"
                    "2. Raccogli risorse nelle vicinanze\n"
                    "3. Riposa\n"
                    "4. Magazzino e squadra\n"
                    "5. Laboratorio\n"
                    "6. Esci\n"
                    "Seleziona una delle opzioni del menu [1-6]: ");
        }
    }while(scelta_giornaliera < 1 || scelta_giornaliera > 6);

    return scelta_giornaliera;

}

void sera(){
    giorni_trascorsi += 1;
}

void spedizione();

void partita(void){
    int giorni = giorni_trascorsi;
    magazzino* mgzn = crea_magazzino();
    int scelta_generale = 0;
    int scelta_giornaliera = menu_partita(giorni, scelta_generale, mgzn);
    if(scelta_giornaliera == 1){
        spedizione();
        sera();
    } else if (scelta_giornaliera == 2){

    } else if (scelta_giornaliera == 3){

    } else if (scelta_giornaliera == 4){

    } else if (scelta_giornaliera == 5){

    } else if (scelta_giornaliera == 6){

    }
}

int main(){

    //MENU PRINCIPALE
    printf("Menu principale:\n"
            "1. Nuova partita\n"
            "2. Crediti\n"
            "3. Esci\n"
            "Selezione una delle opzioni del menu [1-3]: ");
    int scelta;
    do{
        if(scanf("%d", &scelta) != 1)
            while(getchar() != '\n');
        if ((scelta < 1 || scelta > 3)){
            printf("Le opzioni sono da 1 a 3\n");
            printf("1. Nuova partita\n"
                    "2. Crediti\n"
                    "3. Esci\n"
                    "Selezione una delle opzioni del menu[1-3]: ");
        }
    }while(scelta < 1 || scelta > 3);
    
    if(scelta == 1){
        partita();      
    } else if(scelta == 2){
        return 0;
    } else {
        return 0;
    }

    return 0;

}
