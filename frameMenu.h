/* 
On définit plusieurs normes pour notre projet:

- Les variables et les fonctions sont écrites en camelCase;
- Les noms des fichiers sont écrits en camelCase;
- Les structures sont écrites en PascalCase;
- Les constantes sont écrites en UPPER_SNAKE_CASE;
- Tous les noms des fonctions d'un même module commencent par un même mot clé.
*/

// Note : Précisez en commentaire le numéro de partie des fonctions écrites

#ifndef FRAME_MENU_H
#define FRAME_MENU_H

#include "framePrint.h"
#include "frameFill.h"
#include "frameModify.h"
#include "frameAnalyze.h"
#include "frameSort.h"

// PARTIE 1 (4.2) : FONCTION PRINCIPALE MENU

void frameMenu(Frame* frame);

#endif