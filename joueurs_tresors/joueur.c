//
// Created by linet on 30/12/2025.
//

#include <stdio.h>
#include <string.h>
#include "joueur.h"
#include <stdbool.h>
#include "../joueurs_tresors/tresors.h"

GestionTour gestionTours = {0};


void Tours_Debut () {
    gestionTours.phase = PHASE_INSERTION ;
}

void Passer_JoueurSuivant () {

    gestionTours.joueurActuelIndex++;
    if (gestionTours.joueurActuelIndex >= gestionTours.nombreJoueurs) {
        gestionTours.joueurActuelIndex = 0;
    }

    gestionTours.phase = PHASE_INSERTION ;
}

void Phase_Suivante () {
    switch (gestionTours.phase) {
        case PHASE_INSERTION :
        gestionTours.phase = PHASE_DEPLACEMENT ;
        break ;
        case PHASE_DEPLACEMENT :
            gestionTours.phase = PHASE_ATTENTE ;
            break ;
        case PHASE_ATTENTE :
            if (IsKeyPressed(KEY_ENTER)) {
                Passer_JoueurSuivant() ;
            }
            break ;
        default :
            gestionTours.phase = PHASE_INSERTION ;
            break ;
    }
}

Color Couleur_Joueur(int indexjoueur) {
    switch (indexjoueur) {
        case 0: return RED;
        case 1: return BLUE;
        case 2: return GREEN;
        case 3: return YELLOW;
        default: return WHITE;
    }
}


PositionGrille Joueur_PositionDepart (int indexjoueur) {
    // joueur 0 : haut-gauche, joueur 1 : haut-droite, joueur 2 : bas-droite, joueur 3 : bas-gauche
    PositionGrille p ;
    switch(indexjoueur) {
        case 0 : {
            p.x = 0 ; p.y = 0 ;
            break ;
        }
        case 1 : {
            p.x = 6 ; p.y = 0 ;
            break ;
        }
        case 2 : {
            p.x = 6 ; p.y = 6 ;
            break ;
        }
        case 3 : {
            p.x = 0 ; p.y = 6 ;
            break ;
        }
        default : {
            p.x = 0 ; p.y = 0 ;
            break ;
            }
    }
    return  p  ;
}

const char* Afficher_Joueur_Pseudo(Joueur joueurs[]) {
    return joueurs[gestionTours.joueurActuelIndex].pseudo ;
}

int Joueur_IndexJoueurActuel (Joueur joueurs[]) {
    return gestionTours.joueurActuelIndex ;
}

bool Verif_PhaseInsertion () {
    return gestionTours.phase == PHASE_INSERTION ;
}

bool Verif_PhaseDeplacement () {
    return gestionTours.phase == PHASE_DEPLACEMENT ;
}

bool Verif_PhaseAttente() {
    return gestionTours.phase == PHASE_ATTENTE ;
}

bool Verif_InsertionFait(bool insertionfait) {
    return insertionfait; // au debut false puis dès que c'est insérer on le met à true
}

const char* Phase_Actuel (PhaseTour phase) {
    switch (phase) {
        case PHASE_INSERTION :
            return "Insertion" ;
        case PHASE_DEPLACEMENT :
            return "Deplacement" ;
        case PHASE_ATTENTE :
            return "Attente fin du tour" ;
        default :
            return "???" ;
    }
}

void DeplacerJoueur_Ligne ( Joueur joueurs[], int nbJoueurs, int numero_ligne, bool versLaDroite, bool versLaGauche) {
    for (int i = 0 ; i < nbJoueurs ; i++) {
        if (joueurs[i].position_grille.y == numero_ligne) {
            if (versLaDroite) {
                joueurs[i].position_grille.x += 1 ;
            }
            else if (versLaGauche) {
                joueurs[i].position_grille.x -= 1 ;
            }
            if (joueurs[i].position_grille.x < 0) {
                joueurs[i].position_grille.x = 6 ;
            }
            if (joueurs[i].position_grille.x >= 7) {
                joueurs[i].position_grille.x = 0 ;
            }
        }
    }
}

void DeplacerJoueur_Colonne (Joueur joueurs[], int nbJoueurs, int numero_colonne, bool versLeBas, bool versLeHaut) {
    for (int i = 0 ; i < nbJoueurs ; i++) {
        if (joueurs[i].position_grille.x == numero_colonne) {
            if (versLeBas) {
                joueurs[i].position_grille.y += 1 ;
            }
            else if (versLeHaut) {
                joueurs[i].position_grille.y -= 1 ;
            }
            if (joueurs[i].position_grille.y < 0) {
                joueurs[i].position_grille.y = 6 ;
            }
            if (joueurs[i].position_grille.y >= 7) {
                joueurs[i].position_grille.y = 0 ;
            }
        }
    }
}

void Tours_Initialiser(int nombreJoueurs) {
    // Limiter entre 2 et 4 joueurs
    if (nombreJoueurs < 2) nombreJoueurs = 2;
    if (nombreJoueurs > NB_JOUEUR_MAX) nombreJoueurs = NB_JOUEUR_MAX;

    gestionTours.nombreJoueurs = nombreJoueurs;
    gestionTours.joueurActuelIndex = GetRandomValue(0, nombreJoueurs - 1);
    gestionTours.phase = PHASE_INSERTION;
    gestionTours.partieTerminee = false;
    gestionTours.gagnant = -1;

    // Initialiser chaque joueur
    for (int i = 0; i < NB_JOUEUR_MAX; i++) {
        Joueur* j = &gestionTours.joueurs[i];

        j->index = i;
        j->actif = (i < nombreJoueurs);
        j->couleur = Couleur_Joueur(i);
        j->score = 0;

        // Pseudo par défaut
        snprintf(j->pseudo, TAILLE_PSEUDO, "Joueur %d", i + 1);

        // Positions
        j->position_depart = Joueur_PositionDepart(i);
        j->position_grille = j->position_depart;

        // Position 3D (sera mise à jour plus tard)
        j->position3D = (Vector3){0, 0, 0};
    }
}

Joueur* Tours_JoueurActuel(void) {
    if (gestionTours.joueurActuelIndex < 0 ||
        gestionTours.joueurActuelIndex >= gestionTours.nombreJoueurs) {
        return NULL;
    }
    return &gestionTours.joueurs[gestionTours.joueurActuelIndex];
}

void Tours_InsertionEffectuee(void) {
    if (gestionTours.phase == PHASE_INSERTION) {
        gestionTours.phase = PHASE_DEPLACEMENT;
    }
}

void Joueur_MettreAJourPosition3D(Joueur* j, float tailleTuile) {
    if (!j) return;

    j->position3D.x = (j->position_grille.x + 0.5f) * tailleTuile;
    j->position3D.y = 0.0f;
    j->position3D.z = (j->position_grille.y + 0.5f) * tailleTuile;
}

void Joueur_MettreAJourCase(Joueur* j, float tailleTuile) {
    if (!j) return;

    j->position_grille.x = (int)(j->position3D.x / tailleTuile);
    j->position_grille.y = (int)(j->position3D.z / tailleTuile);
}

void Tours_DeplacerJoueursLigne(int y, bool versLaDroite, float tailleTuile, int largeurGrille) {
    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur* j = &gestionTours.joueurs[i];

        if (!j->actif) continue;

        // Vérifier si le joueur est sur cette ligne
        if (j->position_grille.y == y) {
            if (versLaDroite) {
                j->position_grille.x++;
                if (j->position_grille.x >= largeurGrille) {
                    j->position_grille.x = 0;  // Téléportation
                }
            } else {
                j->position_grille.x--;
                if (j->position_grille.x < 0) {
                    j->position_grille.x = largeurGrille - 1;  // Téléportation
                }
            }

            // Mettre à jour la position 3D
            Joueur_MettreAJourPosition3D(j, tailleTuile);
        }
    }
}


void Tours_DeplacerJoueursColonne(int x, bool versLeBas, float tailleTuile, int hauteurGrille) {
    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur* j = &gestionTours.joueurs[i];

        if (!j->actif) continue;

        // Vérifier si le joueur est sur cette colonne
        if (j->position_grille.x == x) {
            if (versLeBas) {
                j->position_grille.y++;
                if (j->position_grille.y >= hauteurGrille) {
                    j->position_grille.y = 0;  // Téléportation
                }
            } else {
                j->position_grille.y--;
                if (j->position_grille.y < 0) {
                    j->position_grille.y = hauteurGrille - 1;  // Téléportation
                }
            }

            // Mettre à jour la position 3D
            Joueur_MettreAJourPosition3D(j, tailleTuile);
        }
    }
}

const char* Tours_NomPhase(void) {
    switch (gestionTours.phase) {
        case PHASE_INSERTION:
            return "INSERTION TUILE";
        case PHASE_DEPLACEMENT:
            return "DEPLACEMENT";
        case PHASE_ATTENTE:
            return "APPUYEZ SUR ENTREE";
        default:
            return "???";
    }
}

const char* Tours_NomJoueurActuel(void) {
    Joueur* j = Tours_JoueurActuel();
    if (j) {
        return j->pseudo;
    }
    return "???";
}

void Tours_ConfigurerMenu(int nb, const char pseudos[][TAILLE_PSEUDO], const Color couleurs[])
{
    if (nb < 2) {
        nb = 2;
    }
    if (nb > NB_JOUEUR_MAX) {
        nb = NB_JOUEUR_MAX;
    }

    gestionTours.nombreJoueurs = nb;
    gestionTours.joueurActuelIndex = GetRandomValue(0, nb - 1);
    gestionTours.phase = PHASE_INSERTION;
    gestionTours.partieTerminee = false;
    gestionTours.gagnant = -1;

    for (int i = 0; i < NB_JOUEUR_MAX; i++) {
        Joueur *j = &gestionTours.joueurs[i];

        j->index = i;
        j->actif = (i < nb);
        j->score = 0;

        if (i < nb && pseudos[i][0] != '\0') {
            strncpy(j->pseudo, pseudos[i], TAILLE_PSEUDO - 1);
            j->pseudo[TAILLE_PSEUDO - 1] = '\0';
        } else {
            snprintf(j->pseudo, TAILLE_PSEUDO, "Joueur %d", i + 1);
        }

        j->couleur = (i < nb) ? couleurs[i] : WHITE;

        j->position_depart = Joueur_PositionDepart(i);
        j->position_grille = j->position_depart;
        j->position3D = (Vector3){0, 0, 0};
    }
}

static void MelangeCarte(int *arr, int n)
{
    for (int i = n - 1; i > 0; i--) {
        int j = GetRandomValue(0, i);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

void DistribuerCartesTresors(void) {
    int n = gestionTours.nombreJoueurs;
    if (n < 2) {
        n = 2;
    }
    if (n > NB_JOUEUR_MAX) {
        n = NB_JOUEUR_MAX;
    }
    int nbParJoueur = NB_TRESORS / n;

    int paquet[NB_TRESORS];
    for (int i = 0; i < NB_TRESORS; i++) {
        paquet[i] = i;
    }

    MelangeCarte(paquet, NB_TRESORS);

    // distribuer
    int k = 0;
    for (int p = 0; p < n; p++) {
        Joueur *j = &gestionTours.joueurs[p];
        j->score = 0;
        j->nbObjectifs = nbParJoueur;
        j->objectifIndex = 0;

        for (int c = 0; c < nbParJoueur; c++) {
            j->objectifs[c] = paquet[k++];
        }
    }
}

int Joueur_ObjectifActuel(const Joueur* j){
    if (!j) {
        return -1;
    }
    if (j->objectifIndex < 0 || j->objectifIndex >= j->nbObjectifs) {
        return -1;
    }
    return j->objectifs[j->objectifIndex];
}

bool Joueur_FiniObjectifs(const Joueur* j){
    return j && (j->score >= j->nbObjectifs);
}

bool Joueur_VerifierEtRamasserTresor(Joueur *j)
{
    if (!j) return false;

    // Y a-t-il un trésor sur la case du joueur ?
    int surCase = Tresor_SurCase(j->position_grille);
    if (surCase == -1) return false;

    int obj = Joueur_ObjectifActuel(j);
    if (obj == -1) return false; // il a déjà fini tous ses objectifs

    //  pas le bon trésor -> rien
    if (surCase != obj) return false;

    //  Marquer collecté côté trésors
    if (!Tresor_MarquerCollecteNumero(surCase)) return false;
    j->score++;
    j->objectifIndex++;

    return true;
}

bool Joueur_EssayerCollecterTresor(Joueur* j, int numeroTresor){
    if (numeroTresor < 0 || numeroTresor >= NB_TRESORS) {
        return false;
    }
    // si déjà fini -> ne collecte plus
    int objectif = Joueur_ObjectifActuel(j);
    if (objectif == -1) {
        return false;
    }

    // si ce n'est pas sa carte actuelle -> rien
    if (numeroTresor != objectif) return false;

    // collecter côté trésors
    if (!Tresor_MarquerCollecteNumero(numeroTresor)) return false;

    // score et next objectif
    j->score++;
    j->objectifIndex++;

    return true;
}

void ConditionVictoire(void){
    if (gestionTours.partieTerminee) return;

    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur *j = &gestionTours.joueurs[i];
        if (!j->actif) continue;

        // fini ses cartes et revenir à la case départ
        if (Joueur_FiniObjectifs(j)) {
            if (j->position_grille.x == j->position_depart.x &&
                j->position_grille.y == j->position_depart.y) {

                gestionTours.partieTerminee = true;
                gestionTours.gagnant = i;
                return;
            }
        }
    }
}




void Tresors_DessinerCarteObjectifHUD(int joueurIndex)
{
    if (joueurIndex < 0 || joueurIndex >= gestionTours.nombreJoueurs) return;

    Joueur *j = &gestionTours.joueurs[joueurIndex];
    if (!j->actif) return;

    // zone haut-gauche
    int x = 20, y = 120;
    int w = 260, h = 160;

    DrawRectangle(x, y, w, h, (Color){0, 0, 0, 170});
    DrawRectangleLines(x, y, w, h, j->couleur);

    // nom joueur
    DrawText(j->pseudo, x + 12, y + 10, 22, WHITE);

    // si objectifs finis -> message retour départ
    if (Joueur_FiniObjectifs(j)) {
        DrawText("Objectifs termines !", x + 12, y + 50, 18, GOLD);
        DrawText("Retour a la case",     x + 12, y + 80, 18, GOLD);
        DrawText("depart pour gagner",  x + 12, y + 105, 18, GOLD);
        return;
    }

    // sinon : afficher carte objectif actuel
    int obj = Joueur_ObjectifActuel(j);

    DrawText("Tresor a trouver :", x + 12, y + 45, 18, LIGHTGRAY);

    Texture2D tex = Tresors_Texture(obj);
    if (tex.id != 0) {
        float size = 80;
        Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
        Rectangle dst = { (float)(x + 12 + size/2), (float)(y + 120), size, size };
        Vector2 origin = { size/2, size/2 };
        DrawTexturePro(tex, src, dst, origin, 0.0f, WHITE);
    } else {
        // fallback si texture pas chargée
        DrawRectangle(x + 12, y + 85, 80, 80, GOLD);
        DrawText(TextFormat("#%d", obj), x + 30, y + 110, 24, BLACK);
    }

    // score
    DrawText(TextFormat("Score: %d / %d", j->score, j->nbObjectifs),
             x + 110, y + 95, 20, WHITE);
}
