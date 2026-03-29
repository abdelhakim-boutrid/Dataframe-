/* 
On définit plusieurs normes pour notre projet:

- Les variables et les fonctions sont écrites en camelCase;
- Les noms des fichiers sont écrits en camelCase;
- Les structures sont écrites en PascalCase;
- Les constantes sont écrites en UPPER_SNAKE_CASE;
- Tous les noms des fonctions d'un même module commencent par un même mot clé.
*/

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

#ifndef FRAME_H
#define FRAME_H

#include "column.h"

#define COLUMN_WIDTH_DEFAULT 16 // Par défaut, on affiche une largeur de colonne de 16 (COLUMN_WIDTH_DEFAULT) / Si le nom est supérieur à 16, on passe directement à 32 (COLUMN_WIDTH_EXTENDED)
#define COLUMN_WIDTH_EXTENDED 32 // cf. column.h STRING_SIZE -> taille maximale du nom des colonnes : 32


typedef struct{

    Column** column;
    int nbCol;
    int nbRow;

} Frame;

// PARTIE 1 (4.2) : fonctions de création et suppression de frame

Frame* frameCreate();
void frameDelete(Frame* frame);
int frameIsEmpty(Frame* frame); // Vérifie si le frame est vide ou non

#endif