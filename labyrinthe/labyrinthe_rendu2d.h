#ifndef LABYRINTHE_RENDU2D_H
#define LABYRINTHE_RENDU2D_H

#include "raylib.h"
#include "labyrinthe_logique.h"
#include <stdbool.h>

// ============================================================
// Enums

typedef enum {
    MODE_NORMAL,
    MODE_INSERTION
} ModeVueCarte;

typedef enum {
    INSERTION_AUCUNE,
    INSERTION_HAUT,
    INSERTION_BAS,
    INSERTION_GAUCHE,
    INSERTION_DROITE
} ZoneInsertion;

// ============================================================
// Structures

typedef struct {
    bool visible;
    Rectangle rect;
    int taillePixelTuile;
    int survolX, survolY;
    ModeVueCarte mode;
    ZoneInsertion zoneInsertion;
    int ligneColonneActive;
    bool insertionEffectuee;
} VueCarte;

// Textures des tuiles (une par type)
typedef struct {
    Texture2D tuileI;
    Texture2D tuileL;
    Texture2D tuileT;
    bool chargees;
} TexturesTuiles;

extern TexturesTuiles texturesTuiles;

// ============================================================
// Fonctions

void Tuiles2D_Charger(void);
void Tuiles2D_Liberer(void);

void Labyrinthe_DessinerMiniCarte2D(int largeurEcran, int hauteurEcran, Vector3 positionJoueur);

void VueCarte_Basculer(VueCarte *vue);
void VueCarte_MettreAJour(VueCarte *vue, int largeurEcran, int hauteurEcran, Vector3 *positionJoueur);
void VueCarte_Dessiner(const VueCarte *vue, Vector3 positionJoueur);
bool VueCarte_EstEnModeInsertion(const VueCarte *vue);
void Labyrinthe_DessinerMiniCarte2D_MultiJoueurs(int largeurEcran, int hauteurEcran);
void VueCarte_MettreAJour_MultiJoueurs(VueCarte *vue, int largeurEcran, int hauteurEcran) ;
void VueCarte_Dessiner_MultiJoueurs(const VueCarte *vue);
void Labyrinthe_DessinerHUD_Tours(int largeurEcran, int hauteurEcran) ;


#endif