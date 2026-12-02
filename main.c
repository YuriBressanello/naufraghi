#include <stdio.h>

int contatore_universale = 1;

//MENU PRESENTATION

int menu(int scelta){

    printf("Menu principale:\n"
            "1. Nuova partita\n"
            "2. Crediti\n"
            "3. Esci\n"
            "Selezione una delle opzioni del menu [1-3]: ");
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

    return scelta;

}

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

int main(){
/*
    //Implementing the logic of the scelta
    int scelta = menu(scelta);
    if (scelta == 1)
        return 0;
        //func --> new game
    else if (scelta == 2)
        return 0;
        //func --> credits
    else if (scelta == 3)
        return 0;
    else if (scelta == 4)
        //func --> cheats
        return 0;

    struct naufrago naufrago1 = crea_naufrago();
    printf("Il naufrago ha nome %d e punti_salute %d\n", naufrago1.nome, naufrago1.punti_salute);

    struct magazzino_accampamento magazzino = crea_magazzino();
    printf("Il magazzino ha cibo: %d, acqua: %d, legna %d, corda %d\n", magazzino.cibo, magazzino.acqua, magazzino.legna, magazzino.corda);
*/

    return 0;

}
