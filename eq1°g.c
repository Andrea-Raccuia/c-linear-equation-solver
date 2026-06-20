#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h> //librerie

char* operatori1 = NULL;
char* incognite1 = NULL;
char* elementi_noti1 = NULL;
char* operatori2 = NULL;
char* incognite2 = NULL;
char* elementi_noti2 = NULL; //variabili globali


void push_back(char** array, char c) { //funzione push_back, prende in input una stringa in reference e un char c, non ha output
    int lung_attuale = (*array != NULL) ? strlen(*array) : 0; //calcola la lunghezza della stringa, se è vuota è 0, altrimenti la misura con strlen
    char* ptr = (char*) realloc(*array, lung_attuale + 2); //alloca in memoria l'array ptr con realloc, così da riempirlo di tutti gli elementi di array
    if (ptr == NULL) return; //verifica se ptr è stato fatto
    ptr[lung_attuale] = c; //viene aggiunto l'elemento c
    ptr[lung_attuale + 1] = '\0'; //viene aggiunto il carattere che dice che quel array è una stringa
    *array = ptr; //array diventa uguale a ptr
}

int tip(char* string) { //funzione che dice il tipo della stringa data in input attraverso un numero intero (es. operatore o incognita)
    if ((string[0] == '+' || string[0] == '-' || string[0] == '/' || string[0] == '*') && strlen(string) == 1) return 0; //verifica se è un operatore
    for (int i = 0; string[i] != '\0'; i++) if (string[i] == 'x') return 1; //verifica se è una incognita
    return 2; //altrimenti è elemento noto
}

char** split(char* stringa, char car_sep, int* n) { //funzione che divide una stringa in più pezzi divisi da un carattere separatore 
    if (stringa == NULL) return NULL; //se è vuota, ritorna NULL
    int length = strlen(stringa); //prende la lunghezza della stringa
    int count = 0;
    char** res = NULL; //dichiara un array di array
    int i = 0;
    while (i < length) { //ciclo per prendere ogni carattere della stringa
        while (i < length && stringa[i] == car_sep) i++; //se si incontra uno o più caratteri separatori vai avanti
        if (i >= length) break; //se viene passato il limite, termina il ciclo
        char* parte = NULL; //dichiara un array
        while (i < length && stringa[i] != car_sep) { //per ogni elemento che non è un carattere separatore
            push_back(&parte, stringa[i]); //mettilo in parte
            i++;
        }
        res = (char**) realloc(res, (count + 1) * sizeof(char*));
        res[count++] = parte; //con realloc aggiungi l'array a res
    }
    *n = count; //n sarà la dimensione dell'array di array
    return res; //ritorna l'array splittato
}

int** metti(char** array, int lung, int l) { //funzione per inserire ogni pezzo al suo posto
    int** coordinate = (int**) malloc(lung * sizeof(int*)); //viene creato l'array coordinate, verrà usato per avere le coordinate di ogni pezzo, fondamentale per le future operazioni
    for (int i = 0; i < lung; i++) { //per ogni array in array
        int cat = tip(array[i]); //prendi il tipo di stringa
        char** destinazione; //crea l'array destinazione
        coordinate[i] = (int*) malloc(3 * sizeof(int)); 
        coordinate[i][0] = cat;
        coordinate[i][1] = l; //a coordinate vengono messe le coordinate del pezzo: tipo e lato

        if (l == 0) { //se il lato è destra ci saranno determinate destinazioni in base al tipo di dato
            if (cat == 0) destinazione = &operatori1;
            else if (cat == 1) destinazione = &incognite1;
            else destinazione = &elementi_noti1; 
        } else { //altrimenti ci saranno quelle per sinistra
            if (cat == 0) destinazione = &operatori2;
            else if (cat == 1) destinazione = &incognite2;
            else destinazione = &elementi_noti2;
        }

        for (int j = 0; array[i][j] != '\0'; j++) { //metti i pezzi nella loro destinazione
            push_back(destinazione, array[i][j]);
        }
        push_back(destinazione, ' '); //aggiungi carattere separatore
        coordinate[i][2] = i; //aggiungi l'ultima coordinata
    }
    return coordinate; //la funzione restituisce le coordinate
}

float estrai_coefficiente(char* s) { //funzione che estrae dall'incognita il numero
    if (strcmp(s, "x") == 0) return 1.0;
    if (strcmp(s, "-x") == 0) return -1.0;
    return atof(s); 
}

int main() { 
    char equazione[100]; //si mette come tetto massimo 100 caratteri
    printf("========================================\n");
    printf("   RISOLUTORE DI EQUAZIONI LINEARI\n");
    printf("========================================\n");
    printf("Inserisci l'equazione (es: 2x + 5 = 10 - 3x): "); 

    if (fgets(equazione, sizeof(equazione), stdin) == NULL) return 1;
    equazione[strcspn(equazione, "\n")] = 0;  //si prende l'equazione dall'utente

    int n_parti = 0;
    char** parti = split(equazione, '=', &n_parti); //si divide l'equazione tra membri a destra e membri a sinistra
    if (n_parti < 2) {
        printf("\n[Errore]: Manca il segno '='.\n");
        return 1;
    } //se manca l'uguale return con messaggio di errore

    int n_term1 = 0, n_term2 = 0; 
    char** termini1 = split(parti[0], ' ', &n_term1);
    char** termini2 = split(parti[1], ' ', &n_term2); //ogni parte viene spittata in base al carattere separatore spazio
    
    int** coord1 = metti(termini1, n_term1, 0);
    int** coord2 = metti(termini2, n_term2, 1); //vengono prese le coordinate
    
    float sx_x = 0, sx_n = 0;
    float dx_x = 0, dx_n = 0;

    // Calcolo lato sinistro
    for (int i = 0; i < n_term1; i++) {
        int tipo = tip(termini1[i]);
        if (tipo == 0) continue; // Salta gli operatori
        
        float valore = (tipo == 1) ? estrai_coefficiente(termini1[i]) : atof(termini1[i]); //se è un'incognita estrae il coefficiente, se è un elemento noto fà il semplice cast
        if (i > 0 && strcmp(termini1[i-1], "-") == 0) valore = -valore; //se c'è un meno rende il numero negativo
        
        if (tipo == 1) sx_x += valore; //se è una incognita viene aggiunta a sx_x
        else sx_n += valore; //se è un elemento noto viene aggiunto a sx_n
    }

    // Calcolo lato destro, stessa cosa, ma dall'altro lato
    for (int i = 0; i < n_term2; i++) {
        int tipo = tip(termini2[i]);
        if (tipo == 0) continue;
        
        float valore = (tipo == 1) ? estrai_coefficiente(termini2[i]) : atof(termini2[i]);
        if (i > 0 && strcmp(termini2[i-1], "-") == 0) valore = -valore;
        
        if (tipo == 1) dx_x += valore;
        else dx_n += valore;
    }

    float coeff_x = sx_x - dx_x;
    float termine_noto = dx_n - sx_n;

    printf("\n--- RISULTATO ---\n");
    if (coeff_x != 0) { //se ci sono incognite
        printf("Equazione: %.2fx = %.2f\n", coeff_x, termine_noto);
        printf("x = %.2f\n", termine_noto / coeff_x); //stampa soluzione
    } else { //altrimenti
        if (termine_noto == 0) printf("L'equazione e' indeterminata.\n"); //o è indeterminata
        else printf("L'equazione e' impossibile.\n"); //o è impossibile
    }
    printf("-----------------\n");

    for(int i = 0; i < n_term1; i++) { free(termini1[i]); free(coord1[i]); }
    for(int i = 0; i < n_term2; i++) { free(termini2[i]); free(coord2[i]); }
    free(termini1); free(termini2);
    free(coord1); free(coord2);
    for(int i = 0; i < n_parti; i++) free(parti[i]);
    free(parti);
    free(operatori1); free(incognite1); free(elementi_noti1);
    free(operatori2); free(incognite2); free(elementi_noti2); //libera dalla ram tutto quello che è stato allocato

    return 0;
}