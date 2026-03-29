#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "column.h"

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

// PARTIE 1 (4.1)

Column* columnCreate(char* title){

    Column* newColumn = malloc(sizeof(Column));

    if(newColumn == NULL){

        printf("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }

    if(strlen(title)>STRING_SIZE-1){ // Vérification que le titre en paramètre ne dépasse pas la taille max

        printf("Titre trop grand");
        exit(EXIT_FAILURE);
    }

    newColumn->title = malloc((strlen(title)+1)*sizeof(char)); // On alloue de l'espace mémoire pour char* title
    if(newColumn->title == NULL){

        printf("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }

    strcpy(newColumn->title, title); // Rappel : strcpy(destination, origine);

    newColumn->data = NULL;

    newColumn->logicLength = 0;
    newColumn->physicLength = 0;

    return newColumn;
}

int columnInsertValue(Column* col, int value){

    if(col->physicLength - col->logicLength < 1){ // S'il y a moins d'une case disponible

        col->data = realloc(col->data, (col->physicLength + REALOC_SIZE) * sizeof(int));

        if(col->data == NULL){

            printf("Erreur d'allocation mémoire");
            exit(EXIT_FAILURE);
        }

        col->physicLength += REALOC_SIZE;
    }

    col->data[col->logicLength] = value;

    if(col->data[col->logicLength] == value){ // Vérification de l'insertion

        (col->logicLength)++;
        return 1;

    } else{

        return 0; // On incrémente pas si l'insertion échoue
    }
}

void columnDelete(Column* col){

    free(col->data);
    free(col->title);
    free(col);
}

void columnPrint(Column* col){

    for(int i = 0; i < col->logicLength; i++){

        printf("[%d] %d\n", i, *(col->data + i));
    }
}

// PARTIE 1 (4.1) : fonctions supplémentaires

int columnValueOccurences(Column* col, int value){

    int counter = 0;

    for(int i = 0; i < col->logicLength; i++){

        if(*(col->data + i) == value){

            counter++;
        }
    }

    return counter;
}

int columnValueAtPosition(Column* col, int value){

    return *(col->data + value);
}

int columnNbValuesAbove(Column* col, int value){

    int counter = 0;

    for(int i = 0; i < col->logicLength; i++){

        if(*(col->data + i) > value){

            counter++;
        }
    }

    return counter;
}

int columnNbValuesBelow(Column* col, int value){

    int counter = 0;

    for(int i = 0; i < col->logicLength; i++){

        if(*(col->data + i) < value){

            counter++;
        }
    }

    return counter;
}

int columnNbValuesEqual(Column* col, int value){

    int counter = 0;

    for(int i = 0; i < col->logicLength; i++){

        if(*(col->data + i) == value){

            counter++;
        }
    }

    return counter;
}