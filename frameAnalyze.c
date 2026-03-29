#include <stdio.h>
#include <stdlib.h>
#include "frameAnalyze.h"
#include "column.h"
#include "frame.h"

// PARTIE 1 (4.3) : Fonctions d'analyse

// Menu d'analyse pour effectuer des statistiques simples sur le DataFrame
void frameAnalyze(Frame* frame) {

    if (frameIsEmpty(frame) == 1) {

        return;
    }

    printf("============--CDataFrame--============\n");
    printf("Sélectionnez une action d'analyse : \n\n");
    printf("1 - Afficher le nombre de lignes\n");
    printf("2 - Afficher le nombre de colonnes\n");
    printf("3 - Afficher le nombre de cellules > à une valeur\n");
    printf("4 - Afficher le nombre de cellules < à une valeur\n");
    printf("5 - Afficher le nombre de cellules = à une valeur\n");
    printf("6 - Vérifier l'existence d'une valeur\n");
    printf("0 - Retourner au menu\n");
    printf("======================================\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {

        case 1: 

            frameAnalyzeNumberRows(frame); // Affiche le nombre de lignes
            break;
        
        case 2: 

            frameAnalyzeNumberColumns(frame); // Affiche le nombre de colonnes
            break;
        
        case 3: 

            frameAnalyzeCellsAbove(frame); // Compte les cellules supérieures à une valeur
            break;
        
        case 4: 

            frameAnalyzeCellsBelow(frame); // Compte les cellules inférieures à une valeur
            break;
        
        case 5: 

            frameAnalyzeCellsEqual(frame); // Compte les cellules égales à une valeur
            break;
        
        case 6: 

            frameAnalyzeExistingValue(frame); // Recherche l'existence et la position d'une valeur
            break;
        
        case 0: 

            break; // Retour au menu principal
        
        default :

            printf("\nChoix invalide.\n");
            break;
    }
}

// Affiche le nombre de lignes du DataFrame
void frameAnalyzeNumberRows(Frame* frame) {

    printf("Nombre de lignes : %d\n", frame->nbRow);
}

// Affiche le nombre de colonnes du DataFrame
void frameAnalyzeNumberColumns(Frame* frame) {

    printf("Nombre de colonnes : %d\n", frame->nbCol);
}

// Compte le nombre total de cellules supérieures à une valeur donnée
void frameAnalyzeCellsAbove(Frame* frame) {

    int value;
    printf("Entrez la valeur à comparer : ");
    scanf("%d", &value);

    int count = 0;

    for (int i = 0; i < frame->nbCol; i++) {

        count += columnNbValuesAbove(frame->column[i], value);
    }

    printf("Nombre de cellules > %d : %d\n", value, count);
}

// Compte le nombre total de cellules inférieures à une valeur donnée
void frameAnalyzeCellsBelow(Frame* frame) {

    int value;
    printf("Entrez la valeur à comparer : ");
    scanf("%d", &value);

    int count = 0;

    for (int i = 0; i < frame->nbCol; i++) {

        count += columnNbValuesBelow(frame->column[i], value);
    }

    printf("Nombre de cellules < %d : %d\n", value, count);
}

// Compte le nombre total de cellules égales à une valeur donnée
void frameAnalyzeCellsEqual(Frame* frame) {

    int value;
    printf("Entrez la valeur à comparer : ");
    scanf("%d", &value);

    int count = 0;

    for (int i = 0; i < frame->nbCol; i++) {

        count += columnNbValuesEqual(frame->column[i], value);
    }

    printf("Nombre de cellules = %d : %d\n", value, count);
}

// Vérifie l'existence d'une valeur dans le DataFrame et affiche ses positions
void frameAnalyzeExistingValue(Frame* frame) {

    int value;
    int found = 0;

    printf("Entrez la valeur à rechercher : ");
    scanf("%d", &value);

    printf("Occurrences de la valeur %d :\n", value);
    printf("====================================\n");

    for (int i = 0; i < frame->nbRow; i++) {

        for (int j = 0; j < frame->nbCol; j++) {

            if (frame->column[j]->data[i] == value) {

                printf("Ligne %d - Colonne %d (%s)\n", i + 1, j + 1, frame->column[j]->title);
                found = 1;
            }
        }
    }

    if (!found) {

        printf("Aucune occurrence trouvée pour %d.\n", value);
    }

    printf("====================================\n");
}