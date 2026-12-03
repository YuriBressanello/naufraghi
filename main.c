#include <stdio.h>

int contatore_universale = 1;
int giorno_iniziale = 1;

struct naufrago{

    int nome;
    int punti_salute;

};

struct magazzino_accampamento{
    
    int cibo;
    int acqua;
    int legna;
    int corda;

};

struct naufrago crea_naufrago(void){
    struct naufrago naufragoX;
    naufragoX.nome = contatore_universale++;
    naufragoX.punti_salute = 0;
    
    return naufragoX;

}

struct magazzino_accampamento crea_magazzino(void){
    
    struct magazzino_accampamento magazzino;
    magazzino.cibo = 8;
    magazzino.acqua = 8;
    magazzino.legna = 0;
    magazzino.corda = 0;

    return magazzino;

}

int menu_partita(int giorni, int scelta_giornaliera, struct magazzino_accampamento magazzino){
    printf("Giorno %d su 30 | Naufraghi vivi %d | Cibo %d | Acqua %d | Legna %d | Corda %d\n", giorni, 4, magazzino.cibo, magazzino.acqua, magazzino.legna, magazzino.corda);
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

void partita(void){
    struct magazzino_accampamento magazzino = crea_magazzino();
    int giorni = giorno_iniziale;
    giorno_iniziale += 1;
    int scelta_generale = 0;
    int scelta_giornaliera = menu_partita(giorni, scelta_generale, magazzino);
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
