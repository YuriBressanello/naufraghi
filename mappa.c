#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include "mappa.h"

void stampa_mappa_visibile(char matrix[][9], int visibilita[][9], int riga, int colonna){

    //0 --> ?, 1 --> rivelata ma non visitata, 2 --> scoperta
    printf("  0 1 2 3 4 5 6 7 8\n");
    for(int i = 0; i < 9; i++){
        printf("%d ", i);
        for(int c = 0; c < 9; c++){
            if(i == riga && c == colonna){
                printf("#");
            }else if(visibilita[i][c] == 0)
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
        
    stampa_mappa_visibile(matrix, visibilita, 4, 4);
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
