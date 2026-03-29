#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frameMenu.h"

void frameMenu(Frame* frame){ // Les entrées utilisateurs se reposeront sur un système de "menu" intéractif à plusieurs options et sous-options

    int state = 1; // Etat 1 --> L'utilisateur reste dans la boucle ; Etat 0 --> L'utilisateur sort de la boucle

    while(state){

        printf("============--CDataFrame--============\n");
        printf("Sélectionnez une action : \n\n");
        printf("1 - Afficher le dataframe\n"); // Il doit y avoir plusieurs sous-options pour afficher la frame (en entier, partiellement...)
        printf("2 - Remplir le dataframe\n"); // Il doit y avoir plusieurs sous-options pour remplir le dataframe (ajouter ligne, ajouter colonne...)
        printf("3 - Modifier le dataframe\n"); // Il doit y avoir plusieurs sous-options pour modifier le dataframe (remplacer une valeur, renommer une colonne...)
        printf("4 - Analyser le dataframe\n"); // Il doit y avoir plusieurs sous-options pour analyser le dataframe (nb lignes, nb colonnes...)
        printf("5 - Trier le dataframe\n");
        printf("0 - Quitter\n"); // Créer une fonction frameDelete() et mettre state à 0
        printf("======================================\n");
        
        int choice;
        scanf("%d", &choice);

        switch(choice){

            case 1 :

                framePrint(frame);
                break;
            
            case 2 :

                frameFill(frame);
                break;

            case 3 :

                frameModify(frame);
                break;

            case 4 :

                frameAnalyze(frame);
                break;

            case 5 :

                frameSort(frame);
                break;

            case 0 :

                frameDelete(frame);
                state = 0; // L'utilisateur sort de la boucle
                break;

            default :

                printf("\nChoix invalide.\n");
                break;
        }
    }
}