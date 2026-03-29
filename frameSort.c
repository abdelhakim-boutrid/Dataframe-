#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frameSort.h"

void frameSort(Frame* frame) {

    if (frameIsEmpty(frame) == 1) {

        return;
    }

    printf("============--CDataFrame--============\n");
    printf("Sélectionnez une action de tri : \n\n");
    printf("1 - Trier les lignes selon une colonne\n");
    printf("2 - Trier les colonnes selon une ligne\n");
    printf("3 - Trier les colonnes par ordre alphabétique\n");
    printf("0 - Retourner au menu\n");
    printf("======================================\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {

        case 1 : 

            frameSortRowsByColumn(frame);
            break;
        
        case 2 : 

            frameSortColumnsByRow(frame);
            break;
        
        case 3 : 

            frameSortColumnsByName(frame);
            break;
        
        case 0 : 

            break;
        
        default : 

            printf("\nChoix invalide.\n");
            break;   
    }
}

void frameSortSwapRows(Frame* frame, int row1, int row2) {

    for (int i = 0; i < frame->nbCol; i++) {

        int temp = frame->column[i]->data[row1];
        frame->column[i]->data[row1] = frame->column[i]->data[row2];
        frame->column[i]->data[row2] = temp;
    }
}

void frameSortSwapColumns(Frame* frame, int col1, int col2) {

    Column* tempCol = frame->column[col1];
    frame->column[col1] = frame->column[col2];
    frame->column[col2] = tempCol;
}

void frameSortRowsByColumn(Frame* frame) {

    int colIndex;
    int ascending;

    printf("Entrez l'index de la colonne (0 à %d) : ", frame->nbCol - 1);
    scanf("%d", &colIndex);

    if (colIndex < 0 || colIndex >= frame->nbCol) {

        printf("Index de colonne invalide.\n");
        return;
    }

    printf("Ordre de tri (1 pour croissant, 0 pour décroissant) : ");
    scanf("%d", &ascending);

    for (int i = 0; i < frame->nbRow - 1; i++) {

        for (int j = 0; j < frame->nbRow - 1 - i; j++) {

            int valJ = frame->column[colIndex]->data[j];
            int valJ1 = frame->column[colIndex]->data[j + 1];

            int doSwap = 0;

            if (ascending == 1) {

                if (valJ > valJ1) {

                    doSwap = 1;
                }

            } else {

                if (valJ < valJ1) {

                    doSwap = 1;
                }
            }

            if (doSwap == 1) {

                frameSortSwapRows(frame, j, j + 1);
            }
        }
    }
}

void frameSortColumnsByRow(Frame* frame) {

    int rowIndex;
    int ascending;

    printf("Entrez l'index de la ligne (0 à %d) : ", frame->nbRow - 1);
    scanf("%d", &rowIndex);

    if (rowIndex < 0 || rowIndex >= frame->nbRow) {

        printf("Index de ligne invalide.\n");
        return;
    }

    printf("Ordre de tri (1 pour croissant, 0 pour décroissant) : ");
    scanf("%d", &ascending);

    for (int i = 0; i < frame->nbCol - 1; i++) {

        for (int j = 0; j < frame->nbCol - 1 - i; j++) {

            int valJ = frame->column[j]->data[rowIndex];
            int valJ1 = frame->column[j + 1]->data[rowIndex];

            int doSwap = 0;

            if (ascending == 1) {

                if (valJ > valJ1) {

                    doSwap = 1;
                }

            } else {

                if (valJ < valJ1) {

                    doSwap = 1;
                }
            }

            if (doSwap == 1) {

                frameSortSwapColumns(frame, j, j + 1);
            }
        }
    }
}

void frameSortColumnsByName(Frame* frame) {

    int ascending;

    printf("Ordre alphabétique (1 pour A->Z, 0 pour Z->A) : ");
    scanf("%d", &ascending);

    for (int i = 0; i < frame->nbCol - 1; i++) {

        for (int j = 0; j < frame->nbCol - 1 - i; j++) {

            int cmp = strcmp(frame->column[j]->title, frame->column[j + 1]->title);

            int doSwap = 0;

            if (ascending == 1) {

                if (cmp > 0) {

                    doSwap = 1;
                }

            } else {

                if (cmp < 0) {

                    doSwap = 1;
                }
            }

            if (doSwap == 1) {

                frameSortSwapColumns(frame, j, j + 1);
            }
        }
    }
}