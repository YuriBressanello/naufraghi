#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gioco.h"
#include "squadra.h"
#include "mappa.h"

int giorni_trascorsi = 1;

void menu_principale(void){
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
        return;
    } else {
        return;
    }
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

naufrago* sera(naufrago* head, magazzino* mgzn){
    printf("SERA\n");
    naufrago* appoggio = head;
    while(appoggio != NULL){
        naufrago* successivo = appoggio->next;
        if(mgzn->cibo > 0){
            mgzn->cibo -= 1; 
        } else {
            printf("Manca cibo, il naufrago %d perde 2 punti salute\n", appoggio->nome);
            appoggio->punti_salute -= 2;
        }
        if(mgzn->acqua > 0){
            mgzn->acqua -= 1; 
        } else {
            printf("Manca acqua, il naufrago %d perde 2 punti salute\n", appoggio->nome);
            appoggio->punti_salute -= 2;
        }
        if(appoggio->punti_salute <= 0){
            printf("Il naufrago %d è morto per mancanza di risorse vitali (cibo o acqua)\n", appoggio->nome);
            head = rimuovi_naufrago(head, appoggio->nome);
        }
        appoggio = successivo;
    }
    if(head == NULL){
        printf("GAME OVER\n Nessuno è sopravvissuto all'isola\n");
        menu_principale();
    } else if (giorni_trascorsi == 30){ //&& missione faro non completata
        printf("E' arrivata la stagione degli uragani, la natura ha fatto il suo corso...\n");
    }
    //CHI DI DOVERE APPLICHERA' EFFETTI SERALI
    giorni_trascorsi += 1;
    return head;
}

naufrago* risolvi_casella(naufrago* head, naufrago* scelto, char matrix[][9], int visibilita[][9], int riga, int colonna, magazzino* mgzn){
    if(matrix[riga][colonna] == 'f'){
        int dado = rand()%6 + 1;
        switch (dado) {
            case 1:
                printf("Hai trovato degli alberi da frutto, guadagni 2 di cibo\n");
                mgzn->cibo += 2;
                break;
            case 2:
                printf("Hai trovato dei tronchi caduti, guadagni 3 di legna\n");
                mgzn->legna += 3;
                break;
            case 3: { //dentro questo switch dichiaro variabili quindi mi ci vuole le graffe sennò mi danno errore di compilazione
                printf("Hai trovato delle scimmie ladre, sfida la sorte lanciando una moneta\n");
                int moneta = rand()%2; // 0 -> testa, 1 -> croce
                if(moneta == 1 && (mgzn->cibo >= 2)){
                    printf("Perso, ti hanno rubato 2 di cibo\n");
                    mgzn->cibo -= 2;
                    break;
                } else {
                    printf("Sono scappate\n");
                    break;
                }
                    }
            case 4: {
                printf("Hai incontrato un cinghiale!\n");
                int lancio = 0;
                do{
                    lancio = rand()%6 + 1;
                    if(lancio <= 3){
                        printf("Attacco non sufficiente (%d <= colpo fatale: 3), il cinghiale ti infligge 2 di danno\n", lancio);
                        scelto->punti_salute -= 2;
                        if(scelto->punti_salute <= 0){
                            printf("Naufrago %d morto =(\n", scelto->nome);
                            rimuovi_naufrago(head, scelto->nome);
                            return head;
                        } else {
                            printf("Punti salute rimasti del naufrago: %d\n", scelto->punti_salute);
                        }
                    }else if(lancio > 3){
                        printf("Il cinghiale è stato sconfitto (%d > 3), guadagni 4 di cibo\n", lancio);
                        mgzn->cibo += 4;
                    }
                }while(lancio <= 3);
                break;
                    }
            case 5: {
                printf("Hai incontrato un serpente!\n");
                int lancio = 0;
                do{
                    lancio = rand()%6 + 1;
                    if(lancio <= 3){
                        printf("Attacco non sufficiente (%d <= colpo fatale: 3), il serpente ti infligge 3 di danno\n", lancio);
                        scelto->punti_salute -= 3;
                        if(scelto->punti_salute <= 0){
                            printf("Naufrago %d morto =(\n", scelto->nome);
                            head = rimuovi_naufrago(head, scelto->nome);
                            return head;
                        } else {
                            printf("Punti salute rimasti del naufrago: %d\n", scelto->punti_salute);
                        }
                    }else if(lancio > 3){
                        printf("Il serpente è stato sconfitto (%d > 3)\n", lancio);
                    }
                }while(lancio <= 3);
                break;
                    }
            case 6:
                printf("Hai trovato dei rovi spinosi, ti infliggono 2 di danno ma guadagni 1 di legna\n");
                scelto->punti_salute -= 2;
                if(scelto->punti_salute <= 0){
                    printf("Naufrago %d morto, non riesce a portare la legna al magazzino\n", scelto->nome);
                    head = rimuovi_naufrago(head, scelto->nome);
                    return head;
                } else {
                    mgzn->legna += 1;
                    break;
                }
        }
    } else if(matrix[riga][colonna] == 'p'){
        int dado = rand()%6 + 1;
        if(dado == 1 || dado == 2){
            printf("Hai incontrato delle sanguisughe, ti hanno inflitto 2 di danno\n");
            scelto->punti_salute -= 2;
            if(scelto->punti_salute <= 0){
                printf("Naufrago %d morto =(\n", scelto->nome);
                head = rimuovi_naufrago(head, scelto->nome);
                return head;
            } 
        }else {
            printf("Dalla palude guadagni 1 di cibo\n");
            mgzn->cibo += 1;
        }
    } else if(matrix[riga][colonna] == 'c'){
        printf("Hai trovato una collina! Ora vedi tutte le caselle adiacenti ad essa\n");
        for (int r = riga - 1; r <= riga + 1; r++) {
            for (int c = colonna - 1; c <= colonna + 1; c++) {
                //da riga/colonna -1 a riga/colonna +1 prendo il quadrato della collina
                if (r >= 0 && r <= 8 && c >= 0 && c <= 8) { //non esco dai bordi
                    if (visibilita[r][c] == 0) {
                        visibilita[r][c] = 1;
                    }
                }
            }
        }
    } else if(matrix[riga][colonna] == 'o'){
        if(visibilita[riga][colonna] == 2){
            printf("Sei arrivato ad una sorgente già scoperta, hai guadagnato 2 di acqua!\n");
            mgzn->acqua += 2;
        } else {
            printf("Hai trovato una sorgente! Hai guadagnato 4 di acqua\n");
            mgzn->acqua += 4;
        }
    } else if(matrix[riga][colonna] == 'b'){
        int dado = rand()%6 + 1;
        switch (dado){
            case 1:
                printf("Hai trovato conchiglie e sabbia, non succede nulla di particolarmente strano\n");
                break;
            case 2:
                printf("Hai trovato granchi, guadagni 2 di cibo\n");
                mgzn->cibo += 2;
                break;
            case 3:
                printf("Hai trovato del legname spiaggiato, guadagni 3 di legna\n");
                mgzn->legna += 3;
                break;
            case 4:
                printf("Hai trovato un barile galleggiante, guadagni 1 corda e 1 di cibo\n");
                mgzn->corda += 1;
                mgzn->cibo += 1;
                break;
            case 5: {
                int danno = rand()%6 + 1;
                scelto->punti_salute -= danno;
                if(scelto->punti_salute <= 0){
                    printf("Hai incontrato degli scogli taglienti ed il naufrago %d è morto", scelto->nome);
                    head = rimuovi_naufrago(head, scelto->nome);
                    return head;
                } else {
                    printf("Punti salute rimasti del naufrago: %d", scelto->punti_salute);
                    break;
                }
                    }
            case 6:
                printf("WOOOOO, hai incontrato un nuovo naufrago, il team si allarga!");
                naufrago* nuovo = crea_naufrago();
                head = aggiungi_naufrago(head, nuovo);
                break;
        }
    }
    return head; //termina qua perchè sentiero lo gestisco in spedizione();
}

naufrago* spedizione(naufrago* head, char matrix[][9], int visibilita[][9], magazzino* mgzn){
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
    int nome_scelto = scelto->nome;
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
                head = risolvi_casella(head, scelto, matrix, visibilita, riga-1, colonna, mgzn);
                if(trova_naufrago(head, nome_scelto) == NULL) break; //controllo se il naufrago in spedizione è morto o no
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
                head = risolvi_casella(head, scelto, matrix, visibilita, riga, colonna-1, mgzn);
                if(trova_naufrago(head, nome_scelto) == NULL) break;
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
                head = risolvi_casella(head, scelto, matrix, visibilita, riga+1, colonna, mgzn);
                if(trova_naufrago(head, nome_scelto) == NULL) break;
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
                head = risolvi_casella(head, scelto, matrix, visibilita, riga, colonna+1, mgzn);
                if(trova_naufrago(head, nome_scelto) == NULL) break;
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
    return head;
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
        head = spedizione(head, matrix, visibilita, mgzn);
        head = sera(head, mgzn);
    } else if (scelta_giornaliera == 2){

    } else if (scelta_giornaliera == 3){

    } else if (scelta_giornaliera == 4){

    } else if (scelta_giornaliera == 5){

    } else if (scelta_giornaliera == 6){

    }
}
