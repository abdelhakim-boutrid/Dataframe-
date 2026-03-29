/* 
On définit plusieurs normes pour notre projet:

- Les variables et les fonctions sont écrites en camelCase;
- Les noms des fichiers sont écrits en camelCase;
- Les structures sont écrites en PascalCase;
- Les constantes sont écrites en UPPER_SNAKE_CASE;
- Tous les noms des fonctions d'un même module commencent par un même mot clé.
*/

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

#ifndef COLUMN_H
#define COLUMN_H

#define REALOC_SIZE 256
#define STRING_SIZE 32 // On va limiter les noms de colonne à 32 caractères


typedef struct{

    char* title;
    int physicLength;
    int logicLength;
    int* data;

} Column;


// PARTIE 1 (4.1)

Column* columnCreate(char* title);

int columnInsertValue(Column* col, int value);
void columnDelete(Column* col);
void columnPrint(Column* col);

// PARTIE 1 (4.1) : fonctions supplémentaires

int columnValueOccurences(Column* col, int value);
int columnValueAtPosition(Column* col, int value);
int columnNbValuesAbove(Column* col, int value);
int columnNbValuesBelow(Column* col, int value);
int columnNbValuesEqual(Column* col, int value);


#endif