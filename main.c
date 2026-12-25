#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "gioco.h"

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
