#include "labyrinthe_logique.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>


// var globales
Tuile grilleLabyrinthe[GRILLE_HAUTEUR][GRILLE_LARGEUR];
Tuile tuileEnMain;
DerniereInsertion derniereInsertion = {false, -1, false, false}; // La tuile supplÃƒÂ©mentaire prÃƒÂªte ÃƒÂ  ÃƒÂªtre insÃƒÂ©rÃƒÂ©e

// ============================================================
// fcts



static bool TuileOuverteParDefaut(TypeTuile type, Direction direction)
{
    switch (type) {
        case TUILE_I: return (direction == DIR_NORD || direction == DIR_SUD);
        case TUILE_L: return (direction == DIR_NORD || direction == DIR_EST);
        case TUILE_T: return (direction == DIR_SUD || direction == DIR_EST || direction == DIR_OUEST);
        default: return false;
    }
}

static bool EstCaseFixe(int x, int y)
{
    return (x % 2 == 0) && (y % 2 == 0);
}

static int RotationVersCentre(int x, int y)
{
    int centreX = GRILLE_LARGEUR / 2;
    int centreY = GRILLE_HAUTEUR / 2;
    int deltaX = centreX - x;
    int deltaY = centreY - y;

    if (abs(deltaX) > abs(deltaY)) {
        return (deltaX > 0) ? 3 : 1;
    } else {
        return (deltaY > 0) ? 0 : 2;
    }
}

static void PlacerToutesTuilesFixes(void)
{
    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            if (!EstCaseFixe(x, y)) continue;

            if (x == 0 && y == 0) {
                grilleLabyrinthe[y][x] = (Tuile){ .type = TUILE_L, .rotation = 1, .fixe = true };
            }
            else if (x == GRILLE_LARGEUR-1 && y == 0) {
                grilleLabyrinthe[y][x] = (Tuile){ .type = TUILE_L, .rotation = 2, .fixe = true };
            }
            else if (x == 0 && y == GRILLE_HAUTEUR-1) {
                grilleLabyrinthe[y][x] = (Tuile){ .type = TUILE_L, .rotation = 0, .fixe = true };
            }
            else if (x == GRILLE_LARGEUR-1 && y == GRILLE_HAUTEUR-1) {
                grilleLabyrinthe[y][x] = (Tuile){ .type = TUILE_L, .rotation = 3, .fixe = true };
            }
            else {
                grilleLabyrinthe[y][x] = (Tuile){
                    .type = TUILE_T,
                    .rotation = RotationVersCentre(x, y),
                    .fixe = true
                };
            }
        }
    }
}

// CrÃ©er un sac de tuiles avec la distribution exacte demandÃƒÂ©e
// 6 tuiles T, 16 tuiles L, 12 tuiles I
// Total: 34 tuiles (33 pour la grille + 1 en main)
static void CreerSacDeTuiles(Tuile *sac, int *tailleSac)
{
    int index = 0;

    // 6 tuiles en T
    for (int i = 0; i < 6; i++) {
        sac[index].type = TUILE_T;
        sac[index].rotation = rand() & 3;
        sac[index].fixe = false;
        index++;
    }

    // 16 tuiles en L
    for (int i = 0; i < 16; i++) {
        sac[index].type = TUILE_L;
        sac[index].rotation = rand() & 3;
        sac[index].fixe = false;
        index++;
    }

    // 12 tuiles en I
    for (int i = 0; i < 12; i++) {
        sac[index].type = TUILE_I;
        sac[index].rotation = rand() & 3;
        sac[index].fixe = false;
        index++;
    }

    *tailleSac = index;
}

// MÃƒÂ©langer le sac de tuiles (algorithme de Fisher-Yates)
static void MelangerSacDeTuiles(Tuile *sac, int tailleSac)
{
    for (int i = tailleSac - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Tuile temp = sac[i];
        sac[i] = sac[j];
        sac[j] = temp;
    }
}

void Labyrinthe_Initialiser(unsigned int graine)
{
    srand(graine);

    // CrÃƒÂ©er le sac de 34 tuiles avec la bonne distribution
    Tuile sacDeTuiles[34];
    int tailleSac = 0;
    CreerSacDeTuiles(sacDeTuiles, &tailleSac);

    // MÃƒÂ©langer le sac
    MelangerSacDeTuiles(sacDeTuiles, tailleSac);

    // Distribuer les tuiles sur la grille (sauf les cases fixes)
    int indexSac = 0;
    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            if (!EstCaseFixe(x, y)) {
                grilleLabyrinthe[y][x] = sacDeTuiles[indexSac];
                indexSac++;
            }
        }
    }

    // La derniÃƒÂ¨re tuile du sac devient la tuile en main
    tuileEnMain = sacDeTuiles[indexSac];

    // Placer les tuiles fixes (ÃƒÂ©crasera les tuiles aux positions fixes)
    PlacerToutesTuilesFixes();
}

bool Labyrinthe_TuileOuverte(Tuile tuile, Direction direction)
{
    Direction directionOriginale = (Direction)((direction - tuile.rotation) & 3);
    return TuileOuverteParDefaut(tuile.type, directionOriginale);
}

void Labyrinthe_PivoterTuileHoraire(Tuile *tuile)
{
    if (!tuile) return;
    tuile->rotation = (tuile->rotation + 1) & 3;
}

bool Labyrinthe_LigneCoulissable(int y)
{
    if (y < 0 || y >= GRILLE_HAUTEUR) return false;

    for (int x = 0; x < GRILLE_LARGEUR; x++) {
        if (grilleLabyrinthe[y][x].fixe) return false;
    }
    return true;
}

bool Labyrinthe_ColonneCoulissable(int x)
{
    if (x < 0 || x >= GRILLE_LARGEUR) return false;

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        if (grilleLabyrinthe[y][x].fixe) return false;
    }
    return true;
}

//fonctions pour gerer la tuile en main

Tuile* Labyrinthe_ObtenirTuileEnMain(void)
{
    return &tuileEnMain;
}

void Labyrinthe_InsererTuileLigne(int y, bool versLaDroite)
{
    if (!Labyrinthe_LigneCoulissable(y)) return;
    if (!Labyrinthe_InsertionAutorisee(true, y, versLaDroite)) return;

    Tuile tuileSortante;

    if (versLaDroite) {
        tuileSortante = grilleLabyrinthe[y][GRILLE_LARGEUR - 1];

        for (int x = GRILLE_LARGEUR - 1; x > 0; x--) {
            grilleLabyrinthe[y][x] = grilleLabyrinthe[y][x - 1];
        }

        grilleLabyrinthe[y][0] = tuileEnMain;
    } else {
        tuileSortante = grilleLabyrinthe[y][0];

        for (int x = 0; x < GRILLE_LARGEUR - 1; x++) {
            grilleLabyrinthe[y][x] = grilleLabyrinthe[y][x + 1];
        }

        grilleLabyrinthe[y][GRILLE_LARGEUR - 1] = tuileEnMain;
    }

    tuileEnMain = tuileSortante;

    derniereInsertion.estLigne = true;
    derniereInsertion.index = y;
    derniereInsertion.sensPositif = versLaDroite;
    derniereInsertion.valide = true;
}

void Labyrinthe_InsererTuileColonne(int x, bool versLeBas)
{
    if (!Labyrinthe_ColonneCoulissable(x)) return;
    if (!Labyrinthe_InsertionAutorisee(false, x, versLeBas)) return;

    Tuile tuileSortante;

    if (versLeBas) {
        tuileSortante = grilleLabyrinthe[GRILLE_HAUTEUR - 1][x];

        for (int y = GRILLE_HAUTEUR - 1; y > 0; y--) {
            grilleLabyrinthe[y][x] = grilleLabyrinthe[y - 1][x];
        }

        grilleLabyrinthe[0][x] = tuileEnMain;
    } else {
        tuileSortante = grilleLabyrinthe[0][x];

        for (int y = 0; y < GRILLE_HAUTEUR - 1; y++) {
            grilleLabyrinthe[y][x] = grilleLabyrinthe[y + 1][x];
        }

        grilleLabyrinthe[GRILLE_HAUTEUR - 1][x] = tuileEnMain;
    }

    tuileEnMain = tuileSortante;

    derniereInsertion.estLigne = false;
    derniereInsertion.index = x;
    derniereInsertion.sensPositif = versLeBas;
    derniereInsertion.valide = true;
}
// ============================================================
// Fonctions avec gestion du dÃ©placement du joueur

void Labyrinthe_InsererTuileLigneAvecJoueur(int y, bool versLaDroite, Vector3 *positionJoueur)
{
    if (!Labyrinthe_LigneCoulissable(y) || !positionJoueur) return;

    // DÃ©terminer la case du joueur
    int caseJoueurX = (int)(positionJoueur->x / TAILLE_TUILE);
    int caseJoueurY = (int)(positionJoueur->z / TAILLE_TUILE);

    // VÃ©rifier si le joueur est sur la ligne affectÃ©e
    bool joueurSurLigne = (caseJoueurY == y);

    // InsÃ©rer la tuile
    Labyrinthe_InsererTuileLigne(y, versLaDroite);

    // DÃ©placer le joueur si nÃ©cessaire
    if (joueurSurLigne) {
        if (versLaDroite) {
            // La ligne se dÃ©place vers la droite, le joueur aussi
            caseJoueurX++;

            // Si le joueur sort Ã  droite, il rÃ©apparaÃ®t Ã  gauche
            if (caseJoueurX >= GRILLE_LARGEUR) {
                caseJoueurX = 0;
            }
        } else {
            // La ligne se dÃ©place vers la gauche, le joueur aussi
            caseJoueurX--;

            // Si le joueur sort Ã  gauche, il rÃ©apparaÃ®t Ã  droite
            if (caseJoueurX < 0) {
                caseJoueurX = GRILLE_LARGEUR - 1;
            }
        }

        // Mettre Ã  jour la position du joueur au centre de la nouvelle case
        positionJoueur->x = (caseJoueurX + 0.5f) * TAILLE_TUILE;
        positionJoueur->z = (caseJoueurY + 0.5f) * TAILLE_TUILE;
    }
}

void Labyrinthe_InsererTuileColonneAvecJoueur(int x, bool versLeBas, Vector3 *positionJoueur)
{
    if (!Labyrinthe_ColonneCoulissable(x) || !positionJoueur) return;

    // DÃ©terminer la case du joueur
    int caseJoueurX = (int)(positionJoueur->x / TAILLE_TUILE);
    int caseJoueurY = (int)(positionJoueur->z / TAILLE_TUILE);

    // VÃ©rifier si le joueur est sur la colonne affectÃ©e
    bool joueurSurColonne = (caseJoueurX == x);

    // InsÃ©rer la tuile
    Labyrinthe_InsererTuileColonne(x, versLeBas);

    // DÃ©placer le joueur si nÃ©cessaire
    if (joueurSurColonne) {
        if (versLeBas) {
            // La colonne se dÃ©place vers le bas, le joueur aussi
            caseJoueurY++;

            // Si le joueur sort en bas, il rÃ©apparaÃ®t en haut
            if (caseJoueurY >= GRILLE_HAUTEUR) {
                caseJoueurY = 0;
            }
        } else {
            // La colonne se dÃ©place vers le haut, le joueur aussi
            caseJoueurY--;

            // Si le joueur sort en haut, il rÃ©apparaÃ®t en bas
            if (caseJoueurY < 0) {
                caseJoueurY = GRILLE_HAUTEUR - 1;
            }
        }

        // Mettre Ã  jour la position du joueur au centre de la nouvelle case
        positionJoueur->x = (caseJoueurX + 0.5f) * TAILLE_TUILE;
        positionJoueur->z = (caseJoueurY + 0.5f) * TAILLE_TUILE;
    }
}

bool Labyrinthe_InsertionAutorisee(bool estLigne, int index, bool sensPositif)
{
    if (!derniereInsertion.valide) {
        return true;
    }

    if (derniereInsertion.estLigne == estLigne &&
        derniereInsertion.index == index &&
        derniereInsertion.sensPositif != sensPositif) {
        return false;
    }

    return true;
}

void Labyrinthe_ResetDerniereInsertion(void)
{
    derniereInsertion.valide = false;
}