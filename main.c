#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>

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


int menu_accampamento(int giorni, magazzino* mgzn){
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
    int scelta_giornaliera;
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

void sera(void){
    giorni_trascorsi += 1;
}

void spedizione(void){
    printf("OK");
}

void stampa_mappa_visibile(char matrix[][9], int visibilita[][9]){

    //0 --> ?, 1 --> rivelata ma non visitata, 2 --> scoperta
    printf("  0 1 2 3 4 5 6 7 8\n");
    for(int i = 0; i < 9; i++){
        printf("%d ", i);
        for(int c = 0; c < 9; c++){
            if(visibilita[i][c] == 0)
                printf("%c", '?');
            else if(visibilita[i][c] == 1)
                printf("%c", matrix[i][c]);
            else {
                if(matrix[i][c] == '-')
                    printf("%c", '=');
                else
                    printf("%c", toupper(matrix[i][c]));
            }
            if(c!=8)
                printf(" ");
        }
        printf("\n");
    }

}


void mappa(char matrix[][9], int visibilita[][9]){
    matrix[4][4] = '@';
    //1-2 foresta
    //3 palude
    //4 collina
    //5 sorgente
    //6 sentiero
    char terreni [] = {' ', 'f', 'f', 'p', 'c', 'o', '-'}; //indice 0 usato per allineare i risultati del dado con matrix[i][c] = terreni[lancio dado], dalla scelta del dado non uscirà mai 0
    for(int i = 0; i < 9; i++){
        for(int c = 0; c < 9; c++){
            if(i==0 || i==8 || c==0 || c==8){
                matrix[i][c] = 'b';
            }
            else if(i!=4 || c!=4){
                int lancio_dado = rand() % 6 + 1;
                matrix[i][c] = terreni[lancio_dado];
            }
        }
    }

    //LUOGHI SPECIALI
    //r --> relitto, l --> faro, g --> grotta, t --> tana
    bool luogo_speciale = true;
    int riga = rand()%9; //0-9
    int colonna = rand()%2 * 8; // 1 o 8
    matrix[riga][colonna] = 'r';

    do{
        int riga = rand()%9;
        int colonna = rand()%2 * 8;
        if(matrix[riga][colonna]!='r'){
            matrix[riga][colonna] = 'l';
            luogo_speciale = false;
        }
    }while(luogo_speciale);

    luogo_speciale = true;

    do{
        int riga = rand()%7 + 1;
        int colonna = rand()%7 + 1;
        if(abs(riga-4) + abs(colonna-4) >= 3){
            matrix[riga][colonna] = 'g';
            luogo_speciale = false;
        }
    }while(luogo_speciale);

    luogo_speciale = true;

    do{
        int riga = rand()%7 + 1;
        int colonna = rand()%7 + 1;
        if(abs(riga-4) + abs(colonna-4) >= 3 && matrix[riga][colonna]!='g'){
            matrix[riga][colonna] = 't';
            luogo_speciale = false;
        }
    }while(luogo_speciale);

    //cerchiamo sorgente
    bool trova_sorgente = false;
    for(int i = 0; i < 9; i++)
        for(int c = 0; c < 9; c++)
            if(matrix[i][c] == 'o')
                trova_sorgente = true;

    if(!trova_sorgente){
        do{
            riga = rand()%7 + 1;
            colonna = rand()%7 + 1;
            if(matrix[riga][colonna] != 'g' && matrix[riga][colonna] != 't' && matrix[riga][colonna] != '@'){
                matrix[riga][colonna] = 'o';
                trova_sorgente = false;
            } else trova_sorgente = true;
        }while(trova_sorgente);
    }
        
    stampa_mappa_visibile(matrix, visibilita);
}

void rivela_sentiero(char matrix[][9], int visibilita[][9], int riga, int colonna){
    if(riga > 8 || colonna > 8 || riga < 0 || colonna < 0) return; //sforo i bordi della mappa
    if(matrix[riga][colonna] != '-') return; //se non è un sentiero esci
    if(visibilita[riga][colonna] != 0) return; //se questa casella è già stata rivelata/visitata esci

    visibilita[riga][colonna] = 1;

    rivela_sentiero(matrix, visibilita, riga+1, colonna); //giu
    rivela_sentiero(matrix, visibilita, riga-1, colonna); //su
    rivela_sentiero(matrix, visibilita, riga, colonna+1); //destra
    rivela_sentiero(matrix, visibilita, riga, colonna-1); //sinistra
}

void partita(void){
    int giorni = giorni_trascorsi;
    magazzino* mgzn = crea_magazzino();
    char matrix [9][9];
    int visibilita[9][9] = {0};
    visibilita[4][4] = 2;
    mappa(matrix, visibilita);
    naufrago* head = NULL;
    for(int i = 0; i < 4; i++){
        naufrago* nuovo = crea_naufrago();
        head = aggiungi_naufrago(head, nuovo);
    }
    int scelta_giornaliera = menu_accampamento(giorni, mgzn);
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
    
    srand(time(NULL)); //mi serve per tutti i tiri dei dadi
    if(scelta == 1){
        partita();      
    } else if(scelta == 2){
        return 0;
    } else {
        return 0;
    }

    return 0;

}
