#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gioco.h"
#include "squadra.h"
#include "mappa.h"

int giorni_trascorsi = 1;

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

void spedizione(naufrago* head, char matrix[][9], int visibilita[][9]){
    printf("Scegli un naufrago, ne devi scegliere uno con almeno 3 punti salute, queste sono le statistiche:\n");
    stampa_squadra(head);
    printf("Scegli in base al nome (numero da 1 a %d): ", contatore_universale-1);
    int risposta;
    do{
        if(scanf("%d", &risposta) != 1){
            while(getchar()!='\n');
            printf("Inserire un numero da 1 a %d per il naufrago voluto!\n", contatore_universale-1);
            risposta = 0; //così il ciclo è obbligato a ripetersi
        }
        if(risposta < 1 || risposta > contatore_universale-1)
            printf("Scegli in base al nome (numero da 1 a %d): ", contatore_universale-1);    

        else{
            naufrago* scelto = trova_naufrago(head, risposta);
            if(scelto == NULL || scelto->punti_salute<3){
                printf("Spiacenti ma il naufrago appena scelto non ha sufficiente salute per eseguire la spedizione, sceglierne un altro\n");
                risposta = 0;
                printf("Scegli in base al nome (numero da 1 a %d): ", contatore_universale-1);
            }
        }
    }while(risposta < 1 || risposta > contatore_universale-1);

    naufrago* scelto = trova_naufrago(head, risposta);
    int riga = 4;
    int colonna = 4;
    int countW = 1;
    int countA = 1;
    int countS = 1;
    int countD = 1;
    for(int i = 1; i < 9; i++){
        printf("Selezionare una direzione di marcia: ");
        char direzione = 0;
        if(scanf(" %c", &direzione) != 1){ //salto uno spazio per non leggere valori sporchi dal buffer
            while(getchar() != '\n');
            printf("Le direzioni possono essere:\n"
                    "W --> su\n"
                    "A --> sinistra\n"
                    "S --> giu\n"
                    "D --> destra\n");
        } else if(direzione == 'w'){
            if(riga-1 == -1){
                printf("Sei uscito dalla mappa! Selezionare un'altra via\n");
                i -= 1;
            } else {
                printf("Mappa dell'isola - Giorno %d | Passi: %d | Naufrago %d (%d vita)\n", giorni_trascorsi, i, scelto->nome, scelto->punti_salute);
                if(matrix[riga-1][colonna] == '-'){
                    rivela_sentiero(matrix, visibilita, riga-1, colonna);
                    printf("Hai visitato un sentiero, ti viene rivelato il percorso\n");
                }
                visibilita[riga-1][colonna] = 2;
                riga -= 1;
                countW += 1;
                stampa_mappa_visibile(matrix, visibilita, riga, colonna);
            }
        } else if(direzione == 'a'){
            if(colonna-1 == -1){
                printf("Sei uscito dalla mappa! Selezionare un'altra via\n");
                i -= 1;
            } else {    
                printf("Mappa dell'isola - Giorno %d | Passi: %d | Naufrago %d (%d vita)\n", giorni_trascorsi, i, scelto->nome, scelto->punti_salute);
                if(matrix[riga][colonna-1] == '-'){
                    rivela_sentiero(matrix, visibilita, riga, colonna-1);
                    printf("Hai visitato un sentiero, ti viene rivelato il percorso\n");
                }
                visibilita[riga][colonna-1] = 2;
                colonna -= 1;
                countA += 1;
                stampa_mappa_visibile(matrix, visibilita, riga, colonna);
            }
        } else if(direzione == 's'){
            if(riga+1 == 9){
                printf("Sei uscito dalla mappa! Selezionare un'altra via\n");
                i -= 1;
            } else {
                printf("Mappa dell'isola - Giorno %d | Passi: %d | Naufrago %d (%d vita)\n", giorni_trascorsi, i, scelto->nome, scelto->punti_salute);
                if(matrix[riga+1][colonna] == '-'){
                    rivela_sentiero(matrix, visibilita, riga+1, colonna);
                    printf("Hai visitato un sentiero, ti viene rivelato il percorso\n");
                }
                visibilita[riga+1][colonna] = 2;
                riga += 1;
                countS += 1;
                stampa_mappa_visibile(matrix, visibilita, riga, colonna);
            }
        } else if(direzione == 'd'){
            if(colonna+1 == 9){
                printf("Sei uscito dalla mappa! Selezionare un'altra via\n");
                i -= 1;
            } else {
                printf("Mappa dell'isola - Giorno %d | Passi: %d | Naufrago %d (%d vita)\n", giorni_trascorsi, i, scelto->nome, scelto->punti_salute);
                if(matrix[riga][colonna+1] == '-'){
                    rivela_sentiero(matrix, visibilita, riga, colonna+1);
                    printf("Hai visitato un sentiero, ti viene rivelato il percorso\n");
                }
                visibilita[riga][colonna+1] = 2;
                colonna += 1;
                countD += 1;
                stampa_mappa_visibile(matrix, visibilita, riga, colonna);
            }
        } else if(direzione == 'r'){
            stampa_mappa_visibile(matrix, visibilita, -1, -1);
            printf("Ritorni all'accampamento\n");
            break;
        } else {
            printf("Le direzioni possono essere:\n"
                    "W --> su\n"
                    "A --> sinistra\n"
                    "S --> giu\n"
                    "D --> destra\n");
            i -= 1;
            while(getchar() != '\n');
        }
    }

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
        spedizione(head, matrix, visibilita);
        sera();
    } else if (scelta_giornaliera == 2){

    } else if (scelta_giornaliera == 3){

    } else if (scelta_giornaliera == 4){

    } else if (scelta_giornaliera == 5){

    } else if (scelta_giornaliera == 6){

    }
}
