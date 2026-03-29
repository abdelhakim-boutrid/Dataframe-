#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frameModify.h"

// Menu principal des modifications
void frameModify(Frame* frame){

    if (frameIsEmpty(frame) == 1) {

        return;
    }

    printf("============--CDataFrame--============\n");
    printf("Sélectionnez une action de modification : \n\n");
    printf("1 - Supprimer une colonne\n");
    printf("2 - Supprimer une ligne\n");
    printf("3 - Renommer une colonne\n");
    printf("4 - Remplacer une valeur\n");
    printf("0 - Retourner au menu\n");
    printf("======================================\n");

    int choice;
    scanf("%d", &choice);

    switch(choice){

        case 1 :

            frameModifyRemoveColumn(frame);
            break;
        
        case 2 :

            frameModifyRemoveRow(frame);
            break;

        case 3 :

            frameModifyRenameColumn(frame);
            break;

        case 4 :

            frameModifyChangeValue(frame);
            break;

        case 0 : // Retour au menu principal

            break;
        
        default :

            printf("\nChoix invalide.\n");
            break;
    }
}

// Supprimer une colonne : libère la colonne, décale le tableau, met à jour nbCol
void frameModifyRemoveColumn(Frame* frame){

    int idx;
    printf("Entrez l'indice de la colonne à supprimer (1 à %d) : ", frame->nbCol);
    scanf("%d", &idx);

    if (idx < 1 || idx > frame->nbCol) {

        printf("Indice invalide.\n");
        return;
    }

    // Libération mémoire de la colonne à supprimer
    columnDelete(frame->column[idx - 1]);

    // Décalage des colonnes suivantes
    for (int i = idx - 1; i < frame->nbCol - 1; i++) {

        frame->column[i] = frame->column[i + 1];
    }

    frame->nbCol--;

    // Réallocation mémoire pour frame->column
    if (frame->nbCol > 0) {

        Column** temp = realloc(frame->column, frame->nbCol * sizeof(Column*));

        if (temp == NULL) {

            printf("Erreur d'allocation mémoire lors de la suppression.\n");
            exit(EXIT_FAILURE);
        }

        frame->column = temp;

    } else {

        free(frame->column);
        frame->column = NULL;
    }

    printf("Colonne supprimée avec succès.\n");
}

// Supprimer une ligne : décale les données dans chaque colonne, décrémente nbRow
void frameModifyRemoveRow(Frame* frame){

    int idx;
    printf("Entrez l'indice de la ligne à supprimer (1 à %d) : ", frame->nbRow);
    scanf("%d", &idx);

    if (idx < 1 || idx > frame->nbRow) {

        printf("Indice invalide.\n");
        return;
    }

    // Pour chaque colonne, on décale les valeurs après la ligne supprimée
    for (int c = 0; c < frame->nbCol; c++) {

        for (int r = idx - 1; r < frame->nbRow - 1; r++) {

            frame->column[c]->data[r] = frame->column[c]->data[r + 1];
        }

        frame->column[c]->logicLength--;
    }

    frame->nbRow--;

    printf("Ligne supprimée avec succès.\n");
}

// Renommer une colonne : modifie le titre de la colonne choisie
void frameModifyRenameColumn(Frame* frame){

    int idx;
    char newTitle[STRING_SIZE];
    printf("Entrez l'indice de la colonne à renommer (1 à %d) : ", frame->nbCol);
    scanf("%d", &idx);

    if (idx < 1 || idx > frame->nbCol) {

        printf("Indice invalide.\n");
        return;
    }

    printf("Entrez le nouveau nom pour la colonne '%s' : ", frame->column[idx - 1]->title);
    scanf("%s", newTitle);

    // Remplace le titre en copiant la chaîne (libère ancienne si besoin)
    free(frame->column[idx - 1]->title);

    frame->column[idx - 1]->title = malloc((strlen(newTitle) + 1) * sizeof(char));

    if (frame->column[idx - 1]->title == NULL) {

        printf("Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(frame->column[idx - 1]->title, newTitle);

    printf("Colonne renommée avec succès.\n");
}

// Remplacer une valeur : modifie la valeur à la position (ligne, colonne) donnée
void frameModifyChangeValue(Frame* frame){

    int rowIdx, colIdx, newValue;

    printf("Entrez l'indice de la ligne (1 à %d) : ", frame->nbRow);
    scanf("%d", &rowIdx);

    if (rowIdx < 1 || rowIdx > frame->nbRow) {

        printf("Indice de ligne invalide.\n");
        return;
    }

    printf("Entrez l'indice de la colonne (1 à %d) : ", frame->nbCol);
    scanf("%d", &colIdx);

    if (colIdx < 1 || colIdx > frame->nbCol) {

        printf("Indice de colonne invalide.\n");
        return;
    }

    printf("Entrez la nouvelle valeur : ");
    scanf("%d", &newValue);

    frame->column[colIdx - 1]->data[rowIdx - 1] = newValue;

    printf("Valeur modifiée avec succès.\n");
}