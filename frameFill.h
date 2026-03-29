/* 
On définit plusieurs normes pour notre projet:

- Les variables et les fonctions sont écrites en camelCase;
- Les noms des fichiers sont écrits en camelCase;
- Les structures sont écrites en PascalCase;
- Les constantes sont écrites en UPPER_SNAKE_CASE;
- Tous les noms des fonctions d'un même module commencent par un même mot clé.
*/

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

#ifndef FRAME_FILL_H
#define FRAME_FILL_H

#include "frame.h"

// PARTIE 1 (4.2) : fonctions de remplissage

void frameFill(Frame* frame);
void frameFillAddRow(Frame* frame);
void frameFillAddColumn(Frame* frame);

void frameFillHardcoded(Frame* frame, char* title, int* values, int length);
// avec length la taille du tableau de valeurs à insérer

#endif