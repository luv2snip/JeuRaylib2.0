#ifndef MOTEUR3D_H
#define MOTEUR3D_H

#include "raylib.h"
#include "../labyrinthe/labyrinthe_logique.h"
#include "../labyrinthe/labyrinthe_rendu3d.h"

#define PLAYER_RADIUS 10.0f
#define PLAYER_EYE_Y  25.0f

typedef struct Moteur3D {
    Camera3D camera;
    Vector3 position;
    float yaw;
    float pitch;

    Texture2D wallTex;
    Model wallModel;

    Texture2D texTuileI;
    Texture2D texTuileL;
    Texture2D texTuileT;

    Model floorModel;

    float cellSize;
} Moteur3D;

// Fonctions de base
void Moteur3D_Init(Moteur3D *m);
void Moteur3D_Update(Moteur3D *m, const Mur *murs, int nombreMurs, float dt);
void Moteur3D_Draw(const Moteur3D *m, const Mur *murs, int nombreMurs);
void Moteur3D_Unload(Moteur3D *m);

// Fonctions multi-joueurs
void Moteur3D_Update_MultiJoueurs(Moteur3D *m, const Mur *murs, int nombreMurs, float dt);
void Moteur3D_Draw_MultiJoueurs(const Moteur3D *m, const Mur *murs, int nombreMurs);
void Moteur3D_SetPositionJoueur(Moteur3D *m, int indexJoueur);

#endif