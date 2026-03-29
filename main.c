#include <stdio.h>
#include <stdlib.h>
#include "frameMenu.h"

// gcc column.c frame.c frameAnalyze.c frameSort.c frameFill.c frameMenu.c frameModify.c framePrint.c main.c && ./a.out
// REMARQUE /!\ : risque de fuite de mémoire si on quitte le programme par CTRL+C car frameDelete() sera inutilisée. Quitter depuis le menu à privilégier.

int main() {

    printf(" ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("   Projet par Hakim, Maxime et Davy  \n");
    printf(" ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");


    // Création d'un dataframe vide, qui va servir de base pour le test des autres fonctions
    Frame* frame = frameCreate();

    int state = 1;
    while (state) {

        // Ci-dessous toutes les fonctions à tester demandées dans le sujet du projet

        printf("\n====== Menu Principal ======\n");
        printf("1 - Remplir le CDataFrame manuellement\n"); // A partir de frameFillAddColumn() et frameFillAddRow()
        printf("2 - Remplir le CDataFrame en dur\n");
        printf("3 - Afficher tout le CDataFrame\n");
        printf("4 - Afficher partie des lignes\n");
        printf("5 - Afficher partie des colonnes\n");
        printf("6 - Ajouter une ligne\n");
        printf("7 - Supprimer une ligne\n");
        printf("8 - Ajouter une colonne\n");
        printf("9 - Supprimer une colonne\n");
        printf("10 - Renommer une colonne\n");
        printf("11 - Vérifier existence d'une valeur\n");
        printf("12 - Accéder/Remplacer valeur dans une cellule\n");
        printf("13 - Afficher nombre de lignes\n");
        printf("14 - Afficher nombre de colonnes\n");
        printf("15 - Analyse avancée (supérieur, inférieur, égal)\n");
        printf("16 - Démonstration du menu\n");
        printf("0 - Quitter\n");
        printf("============================\n");

        int choice;
        printf("Votre choix : ");
        scanf("%d", &choice);

        switch(choice) {

            case 1: // Remplissage manuel

                // Nous allons créer 2 colonnes et 2 lignes pour l'exemple puis print le tout
                frameFillAddColumn(frame);
                frameFillAddColumn(frame);
                frameFillAddRow(frame);
                frameFillAddRow(frame);
                break;

            case 2:

                int values1[] = {10, 20, 30};
                int values2[] = {40, 50, 60};
                frameFillHardcoded(frame, "col1", values1, 3); // Permet d'ajouter une colonne en dur à partir d'un tableau d'entiers
                frameFillHardcoded(frame, "col2", values2, 3); // On va ajouter deux colonnes en dur pour la démonstration
                break;

                // On va appeler 2 fois cette partie pour tester le reste des fonctions

            case 3:

                framePrintAll(frame);
                break;

            case 4:

                framePrintRows(frame);
                break;

            case 5:

                framePrintColumns(frame);
                break;

            case 6:

                frameFillAddRow(frame);
                break;

            case 7:

                frameModifyRemoveRow(frame);
                break;

            case 8:

                frameFillAddColumn(frame);
                break;

            case 9:

                frameModifyRemoveColumn(frame);
                break;

                // A partir de là, quitter le programme, le relancer et re-appeler 2 fois l'option 2 pour recréer un nouveau tableau pour la suite des tests de fonctions

            case 10:

                frameModifyRenameColumn(frame); // Tester le nom "RenameTest" par exemple
                break;

            case 11:

                frameAnalyzeExistingValue(frame); // Tester 50 par exemple
                break;

            case 12:

                frameModifyChangeValue(frame); // Pour la position (1;1), tester 5 par exemple
                break;

            case 13:

                frameAnalyzeNumberRows(frame);
                break;

            case 14:

                frameAnalyzeNumberColumns(frame);
                break;

            case 15:

                frameAnalyzeCellsAbove(frame); // Pour le test, comparer la valeur 30 par exemple
                frameAnalyzeCellsBelow(frame); // Pour le test, comparer la valeur 30 par exemple
                frameAnalyzeCellsEqual(frame); // Pour le test, comparer la valeur 30 par exemple
                break;

            case 16:

                // On va également tester le menu

                frameMenu(frame);
                break;

            case 0:

                state = 0;
                printf("Le programme se ferme.\n");
                break;

            default:
                printf("Choix invalide.\n");
                break;
        }
    }

    frameDelete(frame);  // Suppression du dataframe (libération de la mémoire)

    return 0;
}
