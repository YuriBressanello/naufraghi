#include <stdio.h>

//MENU PRESENTATION

int menu(int choice){

    printf("Menu principale:\n"
            "1. Nuova partita\n"
            "2. Crediti\n"
            "3. Esci\n"
            "Selezione una delle opzioni del menu [1-3]: ");
    do{
        //scanf torna >n con n che sta per numeri di valori passati con successo
        //nel nostro caso torna 1, assegniamo solo un valore
        //torna 0 se non legge valori
        if(scanf("%d", &choice) != 1) //se è diverso da 1 allora c'è qualcosa che non va, avrò assegnato
                                      //un char per sbaglio o qualcos'altro, il problema è che mi sporca il
                                      //buffer perciò devo pulirlo con questa istruzione
            while((getchar()) != '\n'); //questa istruzione, dall'inizio alla fine legge i caratteri del buffer e
                                        //gli toglie compreso '\n'
                                        //usarlo dopo scanf aiuta il developer a pulire il buffer ed avere 
                                        //input pulito
        if ((choice < 1 || choice > 3)){
            printf("Le opzioni sono da 1 a 3\n");
            printf("1. Nuova partita\n"
                    "2. Crediti\n"
                    "3. Esci\n"
                    "Selezione una delle opzioni del menu[1-3]: ");
        }
    }while(choice < 1 || choice > 3);

    return choice;

}

int main(){

    //Implementing the logic of the choice
    int choice = menu(choice);
    if (choice == 1)
        return 0;
        //func --> new game
    else if (choice == 2)
        return 0;
        //func --> credits
    else if (choice == 3)
        return 0;
    else if (choice == 4)
        //func --> cheats
        return 0;

    return 0;

}
