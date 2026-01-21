// labyrinthe_rendu3d.h - Rendu 3D et génération des murs

#ifndef LABYRINTHE_RENDU3D_H
#define LABYRINTHE_RENDU3D_H

#include "raylib.h"
#include "labyrinthe_logique.h"
#include <stdbool.h>

// ============================================================
// CONSTANTES 3D

#define HAUTEUR_MUR 70.0f
#define EPAISSEUR_MUR 12.0f
#define MAX_MURS 100

// ============================================================
// struct

typedef struct {
    BoundingBox boite;
} Mur;

// ============================================================
// fcts

// Construction des murs 3D
void Labyrinthe_ConstruireMurs(Mur *murs, int maxMurs, int *nombreMurs);

#endif // LABYRINTHE_RENDU3D_H