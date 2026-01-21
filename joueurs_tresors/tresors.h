//
// Created by linet on 13/01/2026.
//

#ifndef RAYLIB_BASE_TRESORS_H
#define RAYLIB_BASE_TRESORS_H

#define NB_TRESORS 24
#define TAILLE_TUILE 100.0f

#include "joueur.h"


typedef struct {
    int numero;                     // 0..23
    PositionGrille position;
    bool collecte;              // déjà récupéré ?
} Tresor;

typedef struct {
    Tresor tresors[NB_TRESORS];
    int nbTresors;
} GestionTresors;

extern GestionTresors gestionTresors ;

bool CaseDepart_Joueur(int x, int y) ;
bool PositionDejaPrise (PositionGrille p, int nbDejaPlaces) ;
void Tresors_Initialiser(void) ;
int Tresors_Nombre(void) ;
PositionGrille Tresor_Position(int numero) ;
bool Tresor_Collecte(int numero) ;
int Tresor_SurCase(PositionGrille caseGrille) ;
bool Tresor_ESTCollecte(PositionGrille caseJoueur, int *numeroRecupere) ;
bool Tresor_MarquerCollecteNumero(int numero);
void Tresors_DeplacerLigne(int numero_ligne, bool versLaDroite, bool versLaGauche) ;
void Tresors_DeplacerColonne(int numero_colonne, bool versLeBas, bool versLeHaut);



void Tresors_ChargerRessources(void);
void Tresors_LibererRessources(void);
void Tresors_Dessiner3D(Camera camera, float tailleTuile, float hauteurY);
void Tresors_Dessiner2D_DansRect(Rectangle rectCarte, int taillePixelTuile);

Texture2D Tresors_Texture(int numero);


#endif //RAYLIB_BASE_TRESORS_H