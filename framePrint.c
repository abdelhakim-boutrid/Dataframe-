#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "framePrint.h"
#include "column.h"
#include "frame.h"

// Fonctions d'affichage

void framePrint(Frame* frame){

    if (frameIsEmpty(frame) == 1) {

        return;
    }

    // Affichage du menu principal d'affichage
    printf("============--CDataFrame--============\n");
    printf("Sélectionnez une action d'affichage : \n\n");
    printf("1 - Afficher tout le dataframe\n");
    printf("2 - Afficher une partie des lignes\n");
    printf("3 - Afficher une partie des colonnes\n");
    printf("4 - Accéder à une valeur\n"); // Cherche à une position (i,j) de ligne et de colonne
    printf("0 - Retourner au menu\n");
    printf("======================================\n");

    int choice;
    // Lecture sécurisée du choix utilisateur
    scanf("%d", &choice);

    // Exécution de la fonction choisie
    switch(choice){

        case 1 :

            framePrintAll(frame);  // Affiche tout le dataframe
            break;
        
        case 2 :

            framePrintRows(frame); // Affiche une ligne spécifique
            break;

        case 3 :

            framePrintColumns(frame); // Affiche une colonne spécifique
            break;

        case 4 :

            framePrintSearchValue(frame); // Recherche une valeur dans le dataframe
            break;    

        case 0 : // Retour au menu principal, rien à faire ici

            break;

        default:

            printf("\nChoix invalide.\n");
            break;
    }
}

void framePrintAll(Frame* frame){

    // Affichage des lignes décoratives supérieures
    for (int i = 0; i <= frame->nbCol; i++) {

        printf("=================");
    }

    // Affichage des titres de colonnes avec un indice en première colonne
    printf("\nIndice  | ");

    for (int i = 0; i< frame->nbCol; i++){

        printf("%-16s | ", frame->column[i]->title);
    }

    // Ligne décorative sous les titres
    printf("\n");

    for (int i = 0; i <= frame->nbCol; i++) {

        printf("=================");
    }

    printf("\n");

    // Affichage des valeurs du dataframe ligne par ligne
    for (int i = 0; i < frame->nbRow; i++) {

        printf("%-8d|", i+1); // indice de ligne

        for (int j = 0; j < frame->nbCol; j++) {

            printf(" %-17d|", frame->column[j]->data[i]);
        }

        printf("\n");
    }

    // Ligne décorative en bas du tableau
    for (int i = 0; i <= frame->nbCol; i++) {

        printf("=================");
    }

    printf("\n");
    printf("\n");

}

void framePrintColumns(Frame* frame) {

    if (frame == NULL) {

        printf("Erreur : Frame vide.\n");
        return;
    }

    if (frame->nbCol == 0) {

        printf("Aucune colonne à afficher.\n");
        return;
    }

    int colIndex;
    // Demande à l'utilisateur quelle colonne afficher
    printf("Entrez l'indice de la colonne à afficher (entre 1 et %d) : ", frame->nbCol);

    if (scanf("%d", &colIndex) != 1) {

        printf("Entrée invalide.\n");
        while (getchar() != '\n');
        return;
    }

    // Vérification de la validité de l'indice
    if (colIndex < 1 || colIndex > frame->nbCol) {

        printf("Indice invalide.\n");
        return;
    }

    Column* col = frame->column[colIndex - 1]; // Récupération de la colonne choisie

    // Affichage de l'en-tête de la colonne
    printf("Colonne : %s\n", col->title);
    printf("=======================\n");
    printf("Indice | Valeur\n");
    printf("-----------------------\n");

    // Affichage des données ligne par ligne pour la colonne choisie
    for (int i = 0; i < frame->nbRow; i++) {

        printf("%-7d| %d\n", i + 1, col->data[i]);
    }

    printf("=======================\n");
}


void framePrintRows(Frame* frame) {

    if (frame == NULL) {

        printf("Erreur : Frame vide.\n");
        return;
    }

    if (frame->nbRow == 0) {

        printf("Aucune ligne à afficher.\n");
        return;
    }

    int rowIndex;
    // Demande à l'utilisateur quelle ligne afficher
    printf("Entrez l'indice de la ligne à afficher (entre 1 et %d) : ", frame->nbRow);

    if (scanf("%d", &rowIndex) != 1) {

        printf("Entrée invalide.\n");
        while (getchar() != '\n');
        return;
    }

    // Vérification de la validité de l'indice
    if (rowIndex < 1 || rowIndex > frame->nbRow) {

        printf("Indice invalide.\n");
        return;
    }

    // Affichage de la ligne choisie avec le titre de chaque colonne
    printf("Ligne %d :\n", rowIndex);
    printf("========================================\n");

    for (int i = 0; i < frame->nbCol; i++) {

        printf("%-16s : %d\n", frame->column[i]->title, frame->column[i]->data[rowIndex - 1]);
    }

    printf("========================================\n");
}

void framePrintSearchValue(Frame* frame) {

    if (frame == NULL) {

        printf("Erreur : Frame vide.\n");
        return;
    }

    if (frame->nbRow == 0 || frame->nbCol == 0) {

        printf("Le dataframe est vide.\n");
        return;
    }

    int valeur;
    int trouve = 0;

    // Demande à l'utilisateur la valeur à rechercher
    printf("Entrez la valeur à rechercher : ");

    if (scanf("%d", &valeur) != 1) {

        printf("Entrée invalide.\n");
        while (getchar() != '\n');
        return;
    }

    // Recherche de la valeur dans tout le dataframe
    printf("Résultats de la recherche pour la valeur %d :\n", valeur);
    printf("=============================================\n");

    for (int i = 0; i < frame->nbRow; i++) {

        for (int j = 0; j < frame->nbCol; j++) {

            if (frame->column[j]->data[i] == valeur) {

                printf("Trouvée à (ligne %d, colonne %d - %s)\n", i + 1, j + 1, frame->column[j]->title);
                trouve = 1;
            }
        }
    }

    // Message si aucune occurrence n'a été trouvée
    if (!trouve) {

        printf("Aucune correspondance trouvée pour la valeur %d.\n", valeur);
    }

    printf("=============================================\n");
}