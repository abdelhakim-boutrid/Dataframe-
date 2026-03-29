#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frameFill.h"

void frameFill(Frame* frame){

    // Affichage du menu de remplissage
    printf("============--CDataFrame--============\n");
    printf("Sélectionnez une action de remplissage : \n\n");
    printf("1 - Ajouter une colonne\n");
    printf("2 - Ajouter une ligne\n");
    printf("0 - Retourner au menu\n");
    printf("======================================\n");

    int choice;
    scanf("%d", &choice);

    switch(choice){

        case 1 :

            frameFillAddColumn(frame);
            break;
        
        case 2 :

            frameFillAddRow(frame);
            break;

        case 0 : // Retour au menu principal

            break;

        default :

            printf("\nChoix invalide.\n");
            break;
    }
}

void frameFillAddRow(Frame* frame) {

    // Vérifie qu'il existe au moins une colonne
    if (frame->nbCol == 0) {

        printf("Aucune colonne dans le dataframe. Veuillez en ajouter d'abord.\n");
        return;
    }

    int value;

    // Remplit chaque colonne avec une valeur entrée par l'utilisateur
    for (int i = 0; i < frame->nbCol; i++) {

        printf("Entrez une valeur pour la colonne '%s' (ligne %d) : ", frame->column[i]->title, frame->nbRow + 1);
        scanf("%d", &value);

        // Vérifie la cohérence du nombre de lignes dans la colonne
        if (frame->column[i]->logicLength != frame->nbRow) {

            printf("Erreur : la colonne '%s' n’est pas alignée avec le nombre de lignes du frame.\n", frame->column[i]->title);
            return;
        }

        columnInsertValue(frame->column[i], value);
    }

    frame->nbRow++;
}

void frameFillAddColumn(Frame* frame) {

    char title[STRING_SIZE];
    printf("Entrez le nom de la nouvelle colonne : ");
    scanf("%s", title);

    // Crée une nouvelle colonne avec le titre donné
    Column* newCol = columnCreate(title);

    // Initialise la nouvelle colonne avec des 0 pour chaque ligne existante
    for (int i = 0; i < frame->nbRow; i++) {

        columnInsertValue(newCol, 0);
    }

    // Allocation/reallocation du tableau de colonnes
    if (frame->column == NULL) {

        frame->column = malloc(sizeof(Column*));

        if (frame->column == NULL) {

            printf("Erreur d'allocation mémoire\n");
            exit(EXIT_FAILURE);
        }

    } else {

        Column** temp = realloc(frame->column, (frame->nbCol + 1) * sizeof(Column*));

        if (temp == NULL) {

            printf("Erreur d'allocation mémoire\n");
            exit(EXIT_FAILURE);
        }

        frame->column = temp;
    }

    // Ajoute la nouvelle colonne au tableau
    frame->column[frame->nbCol] = newCol;
    frame->nbCol++;
}


// FONCTIONS D'AJOUT DE LIGNES ET COLONNES EN DUR

void frameFillHardcoded(Frame* frame, char* title, int* values, int length) { // Permet d'insérer un tableau de valeurs dans une colonne nouvellement créée

    if (length != frame->nbRow && frame->nbRow != 0) {
        printf("Erreur : la longueur des données ne correspond pas au nombre de lignes du frame.\n");
        return;
    }

    Column* newCol = columnCreate(title);

    // Si le frame est vide (pas de lignes), on initialise le nombre de lignes
    if (frame->nbRow == 0) {
        frame->nbRow = length;
    }

    for (int i = 0; i < length; i++) {
        columnInsertValue(newCol, values[i]);
    }

    if (frame->column == NULL) {
        frame->column = malloc(sizeof(Column*));
        if (frame->column == NULL) {
            printf("Erreur d'allocation mémoire\n");
            exit(EXIT_FAILURE);
        }
    } else {
        Column** temp = realloc(frame->column, (frame->nbCol + 1) * sizeof(Column*));
        if (temp == NULL) {
            printf("Erreur d'allocation mémoire\n");
            exit(EXIT_FAILURE);
        }
        frame->column = temp;
    }

    frame->column[frame->nbCol] = newCol;
    frame->nbCol++;
}