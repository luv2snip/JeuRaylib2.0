#include "labyrinthe_rendu3d.h"
#include "raymath.h"
#include "../joueurs_tresors/tresors.h"

#include <stdlib.h>

// ============================================================
// fcts

static Vector3 CentreCellule(int caseX, int caseY)
{
    return (Vector3){
        (caseX + 0.5f) * TAILLE_TUILE,
        0.0f,
        (caseY + 0.5f) * TAILLE_TUILE
    };
}

static void AjouterMur(Mur *murs, int maxMurs, int *compteur, Vector3 min, Vector3 max)
{
    if (*compteur >= maxMurs) return;
    murs[*compteur].boite = (BoundingBox){ min, max };
    (*compteur)++;
}

void Labyrinthe_ConstruireMurs(Mur *murs, int maxMurs, int *nombreMurs)
{
    *nombreMurs = 0;

    //mur internes NORD + OUEST

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {

            Vector3 centre = CentreCellule(x, y);
            float demiTuile = TAILLE_TUILE * 0.5f;

            float gauche = centre.x - demiTuile;
            float droite  = centre.x + demiTuile;
            float haut    = centre.z - demiTuile; // NORD
            float bas     = centre.z + demiTuile; // SUD

            // mur nord
            if (y == 0) {
                // Bordure supérieure du plateau
                if (!Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_NORD)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ gauche, 0.0f, haut - EPAISSEUR_MUR*0.5f },
                              (Vector3){ droite, HAUTEUR_MUR, haut + EPAISSEUR_MUR*0.5f });
                }
            } else {
                // Mur interne entre deux cases
                bool ouvertIci = Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_NORD);
                bool ouvertAuDessus = Labyrinthe_TuileOuverte(grilleLabyrinthe[y-1][x], DIR_SUD);

                if (!(ouvertIci && ouvertAuDessus)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ gauche, 0.0f, haut - EPAISSEUR_MUR*0.5f },
                              (Vector3){ droite, HAUTEUR_MUR, haut + EPAISSEUR_MUR*0.5f });
                }
            }

            // ============================================================
            // Mur OUEST

            if (x == 0) {
                // Bordure gauche du plateau
                if (!Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_OUEST)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ gauche - EPAISSEUR_MUR*0.5f, 0.0f, haut },
                              (Vector3){ gauche + EPAISSEUR_MUR*0.5f, HAUTEUR_MUR, bas });
                }
            } else {
                // Mur interne entre deux cases
                bool ouvertIci = Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_OUEST);
                bool ouvertAGauche = Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x-1], DIR_EST);

                if (!(ouvertIci && ouvertAGauche)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ gauche - EPAISSEUR_MUR*0.5f, 0.0f, haut },
                              (Vector3){ gauche + EPAISSEUR_MUR*0.5f, HAUTEUR_MUR, bas });
                }
            }

            // ============================================================
            // Bordure SUD
            if (y == GRILLE_HAUTEUR - 1) {
                if (!Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_SUD)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ gauche, 0.0f, bas - EPAISSEUR_MUR*0.5f },
                              (Vector3){ droite, HAUTEUR_MUR, bas + EPAISSEUR_MUR*0.5f });
                }
            }

            // ============================================================
            // Bordure EST
            if (x == GRILLE_LARGEUR - 1) {
                if (!Labyrinthe_TuileOuverte(grilleLabyrinthe[y][x], DIR_EST)) {
                    AjouterMur(murs, maxMurs, nombreMurs,
                              (Vector3){ droite - EPAISSEUR_MUR*0.5f, 0.0f, haut },
                              (Vector3){ droite + EPAISSEUR_MUR*0.5f, HAUTEUR_MUR, bas });
                }
            }
        }
    }
}


