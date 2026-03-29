#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frame.h"

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

// PARTIE 1 (4.2)

Frame* frameCreate(){

    Frame* newFrame = malloc(sizeof(Frame));

    if(newFrame == NULL){

        printf("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }

    newFrame->column = NULL;
    newFrame->nbCol = 0;
    newFrame->nbRow = 0;

    return newFrame;
}

int frameIsEmpty(Frame* frame){

    if (frame == NULL || frame->nbCol == 0 || frame->nbRow == 0) {

        printf("Erreur : Le dataframe est vide.\n");
        return 1;
    }

    return 0;
}

// Fonction de suppression

void frameDelete(Frame* frame){ // CHAQUE malloc doit avoir un free()

    if(frame == NULL){

        return;
    }

    for(int i = 0; i < frame->nbCol; i++){

        if(frame->column[i] != NULL){

            columnDelete(frame->column[i]);
        }
    }

    free(frame->column);
    free(frame);
}