/* 
On définit plusieurs normes pour notre projet:

- Les variables et les fonctions sont écrites en camelCase;
- Les noms des fichiers sont écrits en camelCase;
- Les structures sont écrites en PascalCase;
- Les constantes sont écrites en UPPER_SNAKE_CASE;
- Tous les noms des fonctions d'un même module commencent par un même mot clé.
*/

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

#ifndef FRAME_PRINT_H
#define FRAME_PRINT_H

#include "frame.h"

// PARTIE 1 (4.2) : fonctions d'affichage

void framePrint(Frame* frame);
void framePrintAll(Frame* frame);
void framePrintColumns(Frame* frame);
void framePrintRows(Frame* frame);
void framePrintSearchValue(Frame* frame);

#endif