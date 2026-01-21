#ifndef RAYLIB_BASE_JOUEUR_H
#define RAYLIB_BASE_JOUEUR_H

#define TAILLE_PSEUDO 9
#define NB_JOUEUR_MAX 4
#define NB_OBJECTIFS_MAX 24

#include <raylib.h>
#include <stdbool.h>


typedef enum {
    PHASE_INSERTION,   //glissement de tuile
    PHASE_DEPLACEMENT,
    PHASE_ATTENTE      // attente (touche entrée pour finir le tour)
} PhaseTour;

typedef struct PositionGrille {
    int x;
    int y;
} PositionGrille;

typedef struct {
    int index;                          // 0, 1, 2 ou 3
    char pseudo[TAILLE_PSEUDO + 1];
    Color couleur;
    Vector3 position3D;
    PositionGrille position_grille;     // Case actuelle
    PositionGrille position_depart;     // Case de départ

    int score;
    bool actif;  // Le joueur participe-t-il ?
    int objectifs[NB_OBJECTIFS_MAX];   // ids de trésors à trouver (0..23)
    int nbObjectifs;                   // = 24 / nbJoueurs
    int objectifIndex;
} Joueur;

typedef struct GestionTour {
    Joueur joueurs[NB_JOUEUR_MAX];       // Tableau des joueurs
    int nombreJoueurs;                   // Nombre de joueurs actifs (2-4)
    int joueurActuelIndex;               // Index du joueur dont c'est le tour
    PhaseTour phase;                     // Phase actuelle
    bool partieTerminee;
    int gagnant;
} GestionTour;

extern GestionTour gestionTours;

void Tresors_DessinerCarteObjectifHUD(int joueurIndex);


void Tours_Debut () ;
void Passer_JoueurSuivant () ;
void Phase_Suivante () ;
Color Couleur_Joueur(int indexjoueur) ;
PositionGrille Joueur_PositionDepart (int indexjoueur) ;
const char* Afficher_Joueur_Pseudo(Joueur joueurs[]) ;
int Joueur_IndexJoueurActuel (Joueur joueurs[]) ;
bool Verif_PhaseInsertion () ;
bool Verif_PhaseAttente() ;
bool Verif_PhaseDeplacement () ;
bool Verif_InsertionFait(bool insertionfait) ;
const char* Phase_Actuel (PhaseTour phase) ;
void DeplacerJoueur_Ligne ( Joueur joueurs[], int nbJoueurs, int numero_ligne, bool versLaDroite, bool versLaGauche) ;
void DeplacerJoueur_Colonne (Joueur joueurs[], int nbJoueurs, int numero_colonne, bool versLeBas, bool versLeHaut) ;



void Tours_Initialiser(int nombreJoueurs);
Joueur* Tours_JoueurActuel(void);
void Tours_InsertionEffectuee(void);
void Joueur_MettreAJourPosition3D(Joueur* j, float tailleTuile);
void Joueur_MettreAJourCase(Joueur* j, float tailleTuile);
void Tours_DeplacerJoueursLigne(int y, bool versLaDroite, float tailleTuile, int largeurGrille);
void Tours_DeplacerJoueursColonne(int x, bool versLeBas, float tailleTuile, int hauteurGrille);
const char* Tours_NomPhase(void);
const char* Tours_NomJoueurActuel(void);
void Tours_ConfigurerMenu(int nb, const char pseudos[][TAILLE_PSEUDO], const Color couleurs[]);

#define Joueur_ObtenirCouleur Couleur_Joueur
#define Tours_EstPhaseInsertion Verif_PhaseInsertion
#define Tours_EstPhaseDeplacement Verif_PhaseDeplacement
#define Tours_PasserAuSuivant Passer_JoueurSuivant
#define Tours_PhaseSuivante Phase_Suivante

typedef struct Position position ;
static void MelangeCarte(int *arr, int n);
void DistribuerCartesTresors(void) ;
int Joueur_ObjectifActuel(const Joueur* j) ;
bool Joueur_FiniObjectifs(const Joueur* j);
bool Joueur_EssayerCollecterTresor(Joueur* j, int numeroTresor) ;
void ConditionVictoire(void);
bool Joueur_VerifierEtRamasserTresor(Joueur *j);

#endif //RAYLIB_BASE_JOUEUR_H