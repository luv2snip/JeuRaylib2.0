// labyrinthe_logique.h - GÃƒÂ©nÃƒÂ©ration et rÃƒÂ¨gles du labyrinthe

#ifndef LABYRINTHE_LOGIQUE_H
#define LABYRINTHE_LOGIQUE_H
#include "raylib.h"
#include <stdbool.h>

// ============================================================
// CONSTANTES

#define GRILLE_LARGEUR 7
#define GRILLE_HAUTEUR 7
#define TAILLE_TUILE 100.0f
#define TAILLE_MONDE (GRILLE_LARGEUR * TAILLE_TUILE)

// Distribution des tuiles mobiles (total: 34 = 33 sur grille + 1 en main)
#define NB_TUILES_T 6
#define NB_TUILES_L 16
#define NB_TUILES_I 12

// ============================================================
// enum

typedef enum {
    TUILE_I,    // Couloir droit
    TUILE_L,    // Coude
    TUILE_T     // Intersection en T
} TypeTuile;

typedef enum {
    DIR_NORD = 0,
    DIR_EST = 1,
    DIR_SUD = 2,
    DIR_OUEST = 3
} Direction;

// ============================================================
// struct/objets

typedef struct {
    TypeTuile type;
    int rotation;       // 0..3
    bool fixe;
} Tuile;

// ============================================================
// var globales

extern Tuile grilleLabyrinthe[GRILLE_HAUTEUR][GRILLE_LARGEUR];
extern Tuile tuileEnMain;

typedef struct {
    bool estLigne;
    int index;
    bool sensPositif;
    bool valide;
} DerniereInsertion;

extern DerniereInsertion derniereInsertion;

// ============================================================
// fcts

void Labyrinthe_Initialiser(unsigned int graine);
bool Labyrinthe_TuileOuverte(Tuile tuile, Direction direction);
void Labyrinthe_PivoterTuileHoraire(Tuile *tuile);
bool Labyrinthe_LigneCoulissable(int y);
bool Labyrinthe_ColonneCoulissable(int x);

bool Labyrinthe_InsertionAutorisee(bool estLigne, int index, bool sensPositif);
void Labyrinthe_ResetDerniereInsertion(void);

// Nouvelles fonctions pour gÃƒÂ©rer la tuile en main
Tuile* Labyrinthe_ObtenirTuileEnMain(void);
void Labyrinthe_InsererTuileLigne(int y, bool versLaDroite);
void Labyrinthe_InsererTuileColonne(int x, bool versLeBas);

// Fonctions pour gÃ©rer le dÃ©placement du joueur lors des insertions
void Labyrinthe_InsererTuileLigneAvecJoueur(int y, bool versLaDroite, Vector3 *positionJoueur);
void Labyrinthe_InsererTuileColonneAvecJoueur(int x, bool versLeBas, Vector3 *positionJoueur);

#endif // LABYRINTHE_LOGIQUE_H