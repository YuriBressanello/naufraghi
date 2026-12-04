#include <stdio.h>
#include <stdlib.h>

int contatore_universale = 0;

typedef struct{

    int nome;
    int punti_salute;

}naufrago;

typedef struct{
    
    int cibo;
    int acqua;
    int legna;
    int corda;

}magazzino_accampamento;

naufrago crea_naufrago(void){
    naufrago naufragoX;
    naufragoX.nome = contatore_universale++;
    naufragoX.punti_salute = 10;
    
    return naufragoX;

}

magazzino_accampamento crea_magazzino(void){
    
    magazzino_accampamento magazzino;
    magazzino.cibo = 8;
    magazzino.acqua = 8;
    magazzino.legna = 0;
    magazzino.corda = 0;

    return magazzino;

}

typedef struct{
    naufrago* naufraghi; //vector_naufraghi conterrà un array di naufraghi
    size_t size; //dimensione attuale del vector
    size_t capacity; //massimo numero di elementi che il vector può contenere
}vector_naufraghi;

vector_naufraghi* create_vector(){
    vector_naufraghi* vector = malloc(sizeof(vector_naufraghi));
    //alloco all'heap lo spazio di vector_naufraghi(la dimensione della struct)
    vector->naufraghi = NULL; //array vuoto
    vector->size = 0;
    vector->capacity = 0;
    return vector;
}

void push_back(vector_naufraghi* vector, naufrago naufragoX){
    if(vector->naufraghi == NULL){
        vector->naufraghi = malloc(sizeof(naufrago)); //se l'array è vuoto, aggiungo spazio sufficiente all'heap per inserire un nuovo naufrago
        vector->capacity = 1;
    } else if (vector->size >= vector->capacity){ //se il size == capacità
        vector->capacity *= 2; //raddoppio per una questione di comodità, così ho altro spazio "vuoto" nel caso incontrassi altri naufraghi
                               //avrei anche potuto fare +=1 ma ogni volta che l'array è pieno e devo aggiungere un naufrago, se ne incontro un altro dovrei riallocare
                               //--> livello di complessità maggiore
        vector->naufraghi = realloc(vector->naufraghi, vector->capacity * sizeof(naufrago)); //rialloco la memoria, i dati che già avevo gli mantengo, e alloco sufficiente
                                                                                             //memoria per colmare lo spazio della capacità con sizeof(naufrago)
    }
    vector->naufraghi[vector->size] = naufragoX; //inserisco il naufrago all'interno dell'array alla posizione size
    vector->size++;
}

void pop_back(vector_naufraghi* vector){
    if(vector->size > 0)
        vector->size--;
}

int main(){

    naufrago naufrago1 = crea_naufrago();
    naufrago naufrago2 = crea_naufrago();
    naufrago naufrago3 = crea_naufrago();
    naufrago naufrago4 = crea_naufrago();

    vector_naufraghi* vector = create_vector();
    push_back(vector, naufrago1);
    push_back(vector, naufrago2);
    push_back(vector, naufrago3);
    push_back(vector, naufrago4);

    for(size_t i = 0; i < vector->size; i++)
        printf("Naufrago %d, punti salute %d\n", vector->naufraghi[i].nome, vector->naufraghi[i].punti_salute);

    //vector è solo un puntatore, non un array, perciò con -> accedo ai suoi elementi
    //avrebbe potuto avere più posizioni se in create_vector() avrei allocato malloc(n * sizeof(vector_naufraghi), ma ne ho allocata solo 1 quindi ho solo 1 posizione
    return 0;

}
