#include "Moteur3D.h"
#include "../joueurs_tresors/joueur.h"
#include "raymath.h"
#include "raylib.h"
#include <math.h>
#include <stdbool.h>
#include "../joueurs_tresors/tresors.h"


// ============================================================
// Collisions

static bool PointInsideBox2D(Vector3 p, BoundingBox b, float radius)
{
    return (p.x >= b.min.x - radius && p.x <= b.max.x + radius &&
            p.z >= b.min.z - radius && p.z <= b.max.z + radius);
}

static bool Collides(Vector3 pos, const Mur *murs, int nombreMurs)
{
    for (int i = 0; i < nombreMurs; i++) {
        if (PointInsideBox2D(pos, murs[i].boite, PLAYER_RADIUS)) return true;
    }
    return false;
}

static Vector3 MoveWithSlide(Vector3 pos, Vector3 delta, const Mur *murs, int nombreMurs)
{
    Vector3 tryX = { pos.x + delta.x, pos.y, pos.z };
    if (!Collides(tryX, murs, nombreMurs)) pos = tryX;

    Vector3 tryZ = { pos.x, pos.y, pos.z + delta.z };
    if (!Collides(tryZ, murs, nombreMurs)) pos = tryZ;

    return pos;
}

// ============================================================
// Initialisation

void Moteur3D_Init(Moteur3D *m)
{
    DisableCursor();

    m->position = (Vector3){ 50.0f, PLAYER_EYE_Y, 50.0f };
    m->yaw = 0.0f;
    m->pitch = 0.0f;

    m->camera.position = m->position;
    m->camera.target = (Vector3){ m->position.x + 1.0f, PLAYER_EYE_Y, m->position.z };
    m->camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    m->camera.fovy = 60.0f;
    m->camera.projection = CAMERA_PERSPECTIVE;

    m->cellSize = TAILLE_TUILE;

    // Texture des murs
    m->wallTex = LoadTexture("../ressources/mur1.png");
    SetTextureFilter(m->wallTex, TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(m->wallTex, TEXTURE_WRAP_REPEAT);

    Mesh cube = GenMeshCube(1.0f, 1.0f, 1.0f);
    m->wallModel = LoadModelFromMesh(cube);
    m->wallModel.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = m->wallTex;

    // Textures des tuiles (I, L, T)
    m->texTuileI = LoadTexture("../ressources/I.png");
    m->texTuileL = LoadTexture("../ressources/L.png");
    m->texTuileT = LoadTexture("../ressources/T.png");

    SetTextureFilter(m->texTuileI, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(m->texTuileL, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(m->texTuileT, TEXTURE_FILTER_BILINEAR);

    // Modèle du sol (un plan unitaire)
    Mesh plane = GenMeshPlane(1.0f, 1.0f, 1, 1);
    m->floorModel = LoadModelFromMesh(plane);
    }

// ============================================================
// Positionner la caméra sur un joueur

void Moteur3D_SetPositionJoueur(Moteur3D *m, int indexJoueur)
{
    if (indexJoueur < 0 || indexJoueur >= gestionTours.nombreJoueurs) return;

    Joueur* j = &gestionTours.joueurs[indexJoueur];
    if (!j->actif) return;

    // Mettre à jour la position 3D du joueur depuis sa case
    Joueur_MettreAJourPosition3D(j, m->cellSize);

    // Positionner la caméra
    m->position = j->position3D;
    m->position.y = PLAYER_EYE_Y;

    // Réinitialiser l'orientation
    m->yaw = 0.0f;
    m->pitch = 0.0f;
}

// ============================================================
// Mise à jour - Version originale

void Moteur3D_Update(Moteur3D *m, const Mur *murs, int nombreMurs, float dt)
{
    Vector2 md = GetMouseDelta();

    m->yaw -= md.x * 0.0025f;
    m->pitch -= md.y * 0.0025f;

    if (m->pitch > 1.4f) m->pitch = 1.4f;
    if (m->pitch < -1.4f) m->pitch = -1.4f;

    Vector3 forward = Vector3Normalize((Vector3){ sinf(m->yaw), 0.0f, cosf(m->yaw) });
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, (Vector3){ 0.0f, 1.0f, 0.0f }));

    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? 180.0f : 120.0f;
    Vector3 wish = {0};

    if (IsKeyDown(KEY_W)) wish = Vector3Add(wish, forward);
    if (IsKeyDown(KEY_S)) wish = Vector3Subtract(wish, forward);
    if (IsKeyDown(KEY_D)) wish = Vector3Add(wish, right);
    if (IsKeyDown(KEY_A)) wish = Vector3Subtract(wish, right);

    if (Vector3Length(wish) > 0.001f) wish = Vector3Normalize(wish);

    Vector3 delta = Vector3Scale(wish, speed * dt);
    Vector3 newPos = MoveWithSlide(m->position, delta, murs, nombreMurs);

    // Limites du monde
    if (newPos.x < 5) newPos.x = 5;
    if (newPos.z < 5) newPos.z = 5;
    if (newPos.x > TAILLE_MONDE - 5) newPos.x = TAILLE_MONDE - 5;
    if (newPos.z > TAILLE_MONDE - 5) newPos.z = TAILLE_MONDE - 5;

    m->position = newPos;

    m->camera.position = (Vector3){ m->position.x, PLAYER_EYE_Y, m->position.z };
    m->camera.target = (Vector3){
        m->position.x + sinf(m->yaw) * 10.0f,
        PLAYER_EYE_Y + sinf(m->pitch) * 10.0f,
        m->position.z + cosf(m->yaw) * 10.0f
    };
}

// ============================================================
// Mise à jour - Version multi-joueurs

void Moteur3D_Update_MultiJoueurs(Moteur3D *m, const Mur *murs, int nombreMurs, float dt)
{
    Joueur* joueurActuel = Tours_JoueurActuel();
    if (!joueurActuel) return;

    // Seulement permettre le déplacement en phase de déplacement
    bool peutBouger = Verif_PhaseDeplacement();

    // Rotation de la caméra (toujours possible)
    Vector2 md = GetMouseDelta();
    m->yaw -= md.x * 0.0025f;
    m->pitch -= md.y * 0.0025f;

    if (m->pitch > 1.4f) m->pitch = 1.4f;
    if (m->pitch < -1.4f) m->pitch = -1.4f;

    // Déplacement seulement si autorisé
    if (peutBouger) {
        Vector3 forward = Vector3Normalize((Vector3){ sinf(m->yaw), 0.0f, cosf(m->yaw) });
        Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, (Vector3){ 0.0f, 1.0f, 0.0f }));

        float speed = IsKeyDown(KEY_LEFT_SHIFT) ? 180.0f : 120.0f;
        Vector3 wish = {0};

        if (IsKeyDown(KEY_W)) wish = Vector3Add(wish, forward);
        if (IsKeyDown(KEY_S)) wish = Vector3Subtract(wish, forward);
        if (IsKeyDown(KEY_D)) wish = Vector3Add(wish, right);
        if (IsKeyDown(KEY_A)) wish = Vector3Subtract(wish, right);

        if (Vector3Length(wish) > 0.001f) wish = Vector3Normalize(wish);

        Vector3 delta = Vector3Scale(wish, speed * dt);
        Vector3 newPos = MoveWithSlide(m->position, delta, murs, nombreMurs);

        // Limites du monde
        if (newPos.x < 5) newPos.x = 5;
        if (newPos.z < 5) newPos.z = 5;
        if (newPos.x > TAILLE_MONDE - 5) newPos.x = TAILLE_MONDE - 5;
        if (newPos.z > TAILLE_MONDE - 5) newPos.z = TAILLE_MONDE - 5;

        m->position = newPos;

        // Mettre à jour la position du joueur actuel
        joueurActuel->position3D = m->position;
        joueurActuel->position3D.y = 0;  // Le joueur est au sol
        Joueur_MettreAJourCase(joueurActuel, m->cellSize);
        if (Verif_PhaseDeplacement()) {
            Joueur_VerifierEtRamasserTresor(joueurActuel);
            ConditionVictoire();
        }
    }

    // Mise à jour de la caméra
    m->camera.position = (Vector3){ m->position.x, PLAYER_EYE_Y, m->position.z };
    m->camera.target = (Vector3){
        m->position.x + sinf(m->yaw) * 10.0f,
        PLAYER_EYE_Y + sinf(m->pitch) * 10.0f,
        m->position.z + cosf(m->yaw) * 10.0f
    };
}

// ============================================================
// Dessiner un pion 3D (cylindre + sphère)

static void DessinerPion3D(Vector3 position, Color couleur, float rayon, float hauteur, bool estActif)
{
    // Base du pion (cylindre)
    Vector3 posCylindre = position;
    posCylindre.y = hauteur / 2.0f;
    DrawCylinder(posCylindre, rayon, rayon * 0.8f, hauteur, 16, couleur);
    DrawCylinderWires(posCylindre, rayon, rayon * 0.8f, hauteur, 16, BLACK);

    // Tête du pion (sphère)
    Vector3 posSphere = position;
    posSphere.y = hauteur + rayon * 0.6f;
    DrawSphere(posSphere, rayon * 0.7f, couleur);
    DrawSphereWires(posSphere, rayon * 0.7f, 8, 8, BLACK);

    // Halo pour le joueur actif
    if (estActif) {
        Vector3 posHalo = position;
        posHalo.y = 1.0f;
        DrawCircle3D(posHalo, rayon * 1.5f, (Vector3){1, 0, 0}, 90.0f, (Color){255, 255, 255, 100});
    }
}

// ============================================================
// Rendu - Version originale

void Moteur3D_Draw(const Moteur3D *m, const Mur *murs, int nombreMurs)
{
    BeginMode3D(m->camera);

    // Dessiner le sol tuile par tuile
    for (int z = 0; z < GRILLE_HAUTEUR; z++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {

            Tuile tuile = grilleLabyrinthe[z][x];

            Texture2D tex;
            switch (tuile.type) {
                case TUILE_I: tex = m->texTuileI; break;
                case TUILE_L: tex = m->texTuileL; break;
                case TUILE_T: tex = m->texTuileT; break;
                default: tex = m->texTuileI; break;
            }

            m->floorModel.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = tex;

            Vector3 pos = {
                (x + 0.5f) * m->cellSize,
                0.0f,
                (z + 0.5f) * m->cellSize
            };

            float angle = -tuile.rotation * 90.0f;

            DrawModelEx(
                m->floorModel,
                pos,
                (Vector3){ 0.0f, 1.0f, 0.0f },
                angle,
                (Vector3){ m->cellSize, 1.0f, m->cellSize },
                WHITE
            );
        }
    }

    // Dessiner les murs
    for (int i = 0; i < nombreMurs; i++) {
        BoundingBox b = murs[i].boite;

        Vector3 center = {
            (b.min.x + b.max.x) * 0.5f,
            (b.min.y + b.max.y) * 0.5f,
            (b.min.z + b.max.z) * 0.5f
        };

        Vector3 size = {
            b.max.x - b.min.x,
            b.max.y - b.min.y,
            b.max.z - b.min.z
        };

        DrawModelEx(
            m->wallModel,
            center,
            (Vector3){ 0.0f, 1.0f, 0.0f },
            0.0f,
            size,
            WHITE
        );
    }

    Tresors_Dessiner3D(m->camera, m->cellSize, 8.0f);

    EndMode3D();
}

// ============================================================
// Rendu - Version multi-joueurs (avec les pions)

void Moteur3D_Draw_MultiJoueurs(const Moteur3D *m, const Mur *murs, int nombreMurs)
{
    BeginMode3D(m->camera);

    // Dessiner le sol tuile par tuile
    for (int z = 0; z < GRILLE_HAUTEUR; z++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {

            Tuile tuile = grilleLabyrinthe[z][x];

            Texture2D tex;
            switch (tuile.type) {
                case TUILE_I: tex = m->texTuileI; break;
                case TUILE_L: tex = m->texTuileL; break;
                case TUILE_T: tex = m->texTuileT; break;
                default: tex = m->texTuileI; break;
            }

            m->floorModel.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = tex;

            Vector3 pos = {
                (x + 0.5f) * m->cellSize,
                0.0f,
                (z + 0.5f) * m->cellSize
            };

            float angle = -tuile.rotation * 90.0f;

            DrawModelEx(
                m->floorModel,
                pos,
                (Vector3){ 0.0f, 1.0f, 0.0f },
                angle,
                (Vector3){ m->cellSize, 1.0f, m->cellSize },
                WHITE
            );
        }
    }

    // Dessiner les murs
    for (int i = 0; i < nombreMurs; i++) {
        BoundingBox b = murs[i].boite;

        Vector3 center = {
            (b.min.x + b.max.x) * 0.5f,
            (b.min.y + b.max.y) * 0.5f,
            (b.min.z + b.max.z) * 0.5f
        };

        Vector3 size = {
            b.max.x - b.min.x,
            b.max.y - b.min.y,
            b.max.z - b.min.z
        };

        DrawModelEx(
            m->wallModel,
            center,
            (Vector3){ 0.0f, 1.0f, 0.0f },
            0.0f,
            size,
            WHITE
        );
    }

    // Dessiner les pions de tous les joueurs (sauf le joueur actuel qui est en vue FPS)
    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        // Ne pas dessiner le joueur actuel (on est dans sa vue)
        if (i == gestionTours.joueurActuelIndex) continue;

        Joueur* j = &gestionTours.joueurs[i];
        if (!j->actif) continue;

        // S'assurer que la position 3D est à jour
        Joueur_MettreAJourPosition3D(j, m->cellSize);

        // Dessiner le pion
        DessinerPion3D(j->position3D, j->couleur, 8.0f, 20.0f, false);
    }
    Tresors_Dessiner3D(m->camera, m->cellSize, 8.0f);

    EndMode3D();
}

// ============================================================
// Nettoyage

void Moteur3D_Unload(Moteur3D *m)
{
    UnloadModel(m->wallModel);
    UnloadTexture(m->wallTex);

    UnloadTexture(m->texTuileI);
    UnloadTexture(m->texTuileL);
    UnloadTexture(m->texTuileT);

    UnloadModel(m->floorModel);
}