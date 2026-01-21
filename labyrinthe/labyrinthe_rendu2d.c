#include "labyrinthe_rendu2d.h"
#include "../joueurs_tresors/joueur.h"
#include "../joueurs_tresors/tresors.h"
#include <stdio.h>

#define TAILLE_ZONE_FLECHE 60

// ============================================================
// Variable globale

TexturesTuiles texturesTuiles = {0};

// ============================================================
// Gestion des textures

void Tuiles2D_Charger(void)
{
    if (texturesTuiles.chargees) return;

    texturesTuiles.tuileI = LoadTexture("../ressources/I.png");
    texturesTuiles.tuileL = LoadTexture("../ressources/L.png");
    texturesTuiles.tuileT = LoadTexture("../ressources/T.png");

    SetTextureFilter(texturesTuiles.tuileI, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(texturesTuiles.tuileL, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(texturesTuiles.tuileT, TEXTURE_FILTER_BILINEAR);

    texturesTuiles.chargees = true;
}

void Tuiles2D_Liberer(void)
{
    if (!texturesTuiles.chargees) return;

    UnloadTexture(texturesTuiles.tuileI);
    UnloadTexture(texturesTuiles.tuileL);
    UnloadTexture(texturesTuiles.tuileT);

    texturesTuiles.chargees = false;
}

// ============================================================
// Dessiner une tuile

static void DessinerTuile(int x, int y, int taille, Tuile tuile)
{
    Texture2D tex;
    switch (tuile.type) {
        case TUILE_I: tex = texturesTuiles.tuileI; break;
        case TUILE_L: tex = texturesTuiles.tuileL; break;
        case TUILE_T: tex = texturesTuiles.tuileT; break;
        default: return;
    }

    Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
    Rectangle dest = {
        x + taille / 2.0f,
        y + taille / 2.0f,
        (float)taille,
        (float)taille
    };
    Vector2 origine = {taille / 2.0f, taille / 2.0f};
    float angle = tuile.rotation * 90.0f;

    DrawTexturePro(tex, src, dest, origine, angle, WHITE);

    if (tuile.fixe) {
        DrawRectangleLinesEx((Rectangle){(float)x, (float)y, (float)taille, (float)taille},
                             2, (Color){255, 215, 0, 200});
    }
}

// Dessiner un joueur (pion rond)

static void DessinerJoueurPion(float x, float y, float rayon, Color couleur, bool estompe, bool estActif)
{
    Color c = couleur;
    if (estompe) {
        c.a = 100;
    }

    if (estActif && !estompe) {
        DrawCircle((int)x, (int)y, rayon + 6, (Color){255, 255, 255, 80});
        DrawCircle((int)x, (int)y, rayon + 4, (Color){255, 255, 255, 120});
    }

    DrawCircle((int)x, (int)y, rayon, c);

    Color bordure = estActif ? WHITE : BLACK;
    DrawCircleLines((int)x, (int)y, rayon + 1, bordure);

    if (!estompe) {
        DrawCircle((int)(x - rayon * 0.2f), (int)(y - rayon * 0.2f), rayon * 0.3f,
                   (Color){255, 255, 255, 60});
    }
}

// ============================================================
// Flèches d'insertion

static void DessinerFleche(int x, int y, int taille, Direction dir, Color couleur)
{
    Vector2 p, b1, b2;
    float fx = (float)x, fy = (float)y, ft = (float)taille;

    switch (dir) {
        case DIR_NORD: p = (Vector2){fx, fy + ft}; b1 = (Vector2){fx - ft/2, fy}; b2 = (Vector2){fx + ft/2, fy}; break;
        case DIR_SUD:  p = (Vector2){fx, fy}; b1 = (Vector2){fx - ft/2, fy + ft}; b2 = (Vector2){fx + ft/2, fy + ft}; break;
        case DIR_OUEST: p = (Vector2){fx + ft, fy}; b1 = (Vector2){fx, fy - ft/2}; b2 = (Vector2){fx, fy + ft/2}; break;
        case DIR_EST:  p = (Vector2){fx - ft, fy}; b1 = (Vector2){fx, fy - ft/2}; b2 = (Vector2){fx, fy + ft/2}; break;
    }
    DrawTriangle(p, b1, b2, couleur);
}

static ZoneInsertion DetecterZone(const VueCarte *vue, Vector2 souris, int *idx)
{
    int ox = (int)vue->rect.x, oy = (int)vue->rect.y, t = vue->taillePixelTuile;
    int cols[] = {1, 3, 5};

    for (int i = 0; i < 3; i++) {
        int c = cols[i];
        if (CheckCollisionPointRec(souris, (Rectangle){ox + c*t, oy - TAILLE_ZONE_FLECHE, t, TAILLE_ZONE_FLECHE})) { *idx = c; return INSERTION_HAUT; }
        if (CheckCollisionPointRec(souris, (Rectangle){ox + c*t, oy + vue->rect.height, t, TAILLE_ZONE_FLECHE})) { *idx = c; return INSERTION_BAS; }
        if (CheckCollisionPointRec(souris, (Rectangle){ox - TAILLE_ZONE_FLECHE, oy + c*t, TAILLE_ZONE_FLECHE, t})) { *idx = c; return INSERTION_GAUCHE; }
        if (CheckCollisionPointRec(souris, (Rectangle){ox + vue->rect.width, oy + c*t, TAILLE_ZONE_FLECHE, t})) { *idx = c; return INSERTION_DROITE; }
    }
    return INSERTION_AUCUNE;
}

static void DessinerFleches(const VueCarte *vue)
{
    int ox = (int)vue->rect.x, oy = (int)vue->rect.y, t = vue->taillePixelTuile;
    int cols[] = {1, 3, 5};

    Joueur* joueurActuel = Tours_JoueurActuel();
    Color couleurActive = joueurActuel ? joueurActuel->couleur : GREEN;

    for (int i = 0; i < 3; i++) {
        int c = cols[i];
        Color cH = (vue->zoneInsertion == INSERTION_HAUT && vue->ligneColonneActive == c) ? couleurActive : LIGHTGRAY;
        Color cB = (vue->zoneInsertion == INSERTION_BAS && vue->ligneColonneActive == c) ? couleurActive : LIGHTGRAY;
        Color cG = (vue->zoneInsertion == INSERTION_GAUCHE && vue->ligneColonneActive == c) ? couleurActive : LIGHTGRAY;
        Color cD = (vue->zoneInsertion == INSERTION_DROITE && vue->ligneColonneActive == c) ? couleurActive : LIGHTGRAY;

        DessinerFleche(ox + c*t + t/2, oy - 30, 20, DIR_NORD, cH);
        DessinerFleche(ox + c*t + t/2, oy + (int)vue->rect.height + 10, 20, DIR_SUD, cB);
        DessinerFleche(ox - 40, oy + c*t + t/2, 20, DIR_OUEST, cG);
        DessinerFleche(ox + (int)vue->rect.width + 20, oy + c*t + t/2, 20, DIR_EST, cD);
    }
}

static void DessinerTuileEnMain(const VueCarte *vue)
{
    Tuile *tuile = Labyrinthe_ObtenirTuileEnMain();
    if (!tuile) return;

    int taille = vue->taillePixelTuile * 2;
    int px = (int)(vue->rect.x + vue->rect.width + 30);
    int py = (int)(vue->rect.y + 10);

    DrawRectangle(px - 10, py - 30, taille + 20, taille + 80, (Color){20, 20, 25, 240});
    DrawRectangleLinesEx((Rectangle){px - 10, py - 30, taille + 20, taille + 80}, 2, GOLD);

    DrawText("TUILE EN MAIN", px, py - 22, 16, GOLD);
    DessinerTuile(px, py + 5, taille, *tuile);
    DrawText("Clic droit: Pivoter", px, py + taille + 15, 14, WHITE);
    DrawText("ESC: Annuler", px, py + taille + 32, 14, GRAY);
}

// ============================================================
// Mini-carte

void Labyrinthe_DessinerMiniCarte2D(int largeurEcran, int hauteurEcran, Vector3 pos)
{
    const int marge = 20, tailleCarte = 280;
    int t = tailleCarte / GRILLE_LARGEUR;
    int ox = largeurEcran - tailleCarte - marge, oy = marge;

    DrawRectangle(ox - 5, oy - 5, tailleCarte + 10, tailleCarte + 10, (Color){0, 0, 0, 150});

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            DessinerTuile(ox + x * t, oy + y * t, t, grilleLabyrinthe[y][x]);
        }
    }
    Rectangle rect = { (float)ox, (float)oy, (float)tailleCarte, (float)tailleCarte };
    Tresors_Dessiner2D_DansRect(rect, t);

    float jx = ox + (pos.x / TAILLE_MONDE) * tailleCarte;
    float jy = oy + (pos.z / TAILLE_MONDE) * tailleCarte;
    DessinerJoueurPion(jx, jy, 5, YELLOW, false, true);
}

void Labyrinthe_DessinerMiniCarte2D_MultiJoueurs(int largeurEcran, int hauteurEcran)
{
    const int marge = 20, tailleCarte = 280;
    int t = tailleCarte / GRILLE_LARGEUR;
    int ox = largeurEcran - tailleCarte - marge, oy = marge;

    DrawRectangle(ox - 5, oy - 5, tailleCarte + 10, tailleCarte + 10, (Color){0, 0, 0, 150});

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            DessinerTuile(ox + x * t, oy + y * t, t, grilleLabyrinthe[y][x]);
        }
    }
    Rectangle rect = { (float)ox, (float)oy, (float)tailleCarte, (float)tailleCarte };
    Tresors_Dessiner2D_DansRect(rect, t);

    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur* j = &gestionTours.joueurs[i];
        if (!j->actif) continue;

        float jx = ox + (j->position_grille.x + 0.5f) * t;
        float jy = oy + (j->position_grille.y + 0.5f) * t;

        bool estActif = (i == gestionTours.joueurActuelIndex);
        DessinerJoueurPion(jx, jy, 5, j->couleur, false, estActif);
    }
}

// ============================================================
// Vue carte plein écran - Version originale

void VueCarte_Basculer(VueCarte *vue)
{
    if (!vue) return;
    vue->visible = !vue->visible;
    if (!vue->visible) vue->mode = MODE_NORMAL;
}

void VueCarte_MettreAJour(VueCarte *vue, int largeurEcran, int hauteurEcran, Vector3 *posJoueur)
{
    if (!vue) return;

    int tailleCarte = ((largeurEcran < hauteurEcran) ? largeurEcran : hauteurEcran) - 160;
    if (tailleCarte > 850) tailleCarte = 850;

    vue->taillePixelTuile = tailleCarte / GRILLE_LARGEUR;
    tailleCarte = vue->taillePixelTuile * GRILLE_LARGEUR;

    vue->rect = (Rectangle){
        (largeurEcran - tailleCarte) * 0.4f,
        (hauteurEcran - tailleCarte) * 0.5f,
        (float)tailleCarte, (float)tailleCarte
    };

    vue->survolX = vue->survolY = -1;
    vue->zoneInsertion = INSERTION_AUCUNE;
    vue->ligneColonneActive = -1;

    if (!vue->visible) return;

    Vector2 souris = GetMousePosition();

    if (vue->mode == MODE_INSERTION) {
        int idx = -1;
        vue->zoneInsertion = DetecterZone(vue, souris, &idx);
        vue->ligneColonneActive = idx;

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && vue->zoneInsertion != INSERTION_AUCUNE) {
            switch (vue->zoneInsertion) {
                case INSERTION_HAUT:   Labyrinthe_InsererTuileColonneAvecJoueur(idx, true, posJoueur); break;
                case INSERTION_BAS:    Labyrinthe_InsererTuileColonneAvecJoueur(idx, false, posJoueur); break;
                case INSERTION_GAUCHE: Labyrinthe_InsererTuileLigneAvecJoueur(idx, true, posJoueur); break;
                case INSERTION_DROITE: Labyrinthe_InsererTuileLigneAvecJoueur(idx, false, posJoueur); break;
                default: break;
            }
            vue->mode = MODE_NORMAL;
            vue->insertionEffectuee = true;
        }

        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            Labyrinthe_PivoterTuileHoraire(Labyrinthe_ObtenirTuileEnMain());
        }

        if (IsKeyPressed(KEY_ESCAPE)) vue->mode = MODE_NORMAL;
    }
    else {
        if (CheckCollisionPointRec(souris, vue->rect)) {
            vue->survolX = (int)(souris.x - vue->rect.x) / vue->taillePixelTuile;
            vue->survolY = (int)(souris.y - vue->rect.y) / vue->taillePixelTuile;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(souris, vue->rect)) {
            vue->mode = MODE_INSERTION;
        }
    }
}

void VueCarte_Dessiner(const VueCarte *vue, Vector3 pos)
{
    if (!vue || !vue->visible) return;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 180});

    DrawRectangle((int)vue->rect.x - 8, (int)vue->rect.y - 8,
                  (int)vue->rect.width + 16, (int)vue->rect.height + 16, (Color){30, 25, 20, 250});
    DrawRectangleLinesEx((Rectangle){vue->rect.x - 8, vue->rect.y - 8,
                                     vue->rect.width + 16, vue->rect.height + 16}, 3, GOLD);

    int t = vue->taillePixelTuile;
    int ox = (int)vue->rect.x, oy = (int)vue->rect.y;

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            DessinerTuile(ox + x * t, oy + y * t, t, grilleLabyrinthe[y][x]);
        }
    }
    Tresors_Dessiner2D_DansRect(vue->rect, t);

    float jx = vue->rect.x + (pos.x / TAILLE_MONDE) * vue->rect.width;
    float jy = vue->rect.y + (pos.z / TAILLE_MONDE) * vue->rect.height;
    DessinerJoueurPion(jx, jy, 8, YELLOW, vue->mode == MODE_INSERTION, true);

    if (vue->mode == MODE_INSERTION) {
        DessinerFleches(vue);
        DessinerTuileEnMain(vue);
        DrawText("MODE INSERTION", ox, oy - 35, 20, GREEN);
    } else {
        if (vue->survolX >= 0) {
            DrawRectangleLinesEx((Rectangle){vue->rect.x + vue->survolX * t,
                                             vue->rect.y + vue->survolY * t, t, t}, 4, WHITE);
        }
        DrawText("Clic: Inserer | TAB: Fermer", ox, oy - 30, 16, LIGHTGRAY);
    }
}

// ============================================================
// Vue carte plein écran - Version multi-joueurs

void VueCarte_MettreAJour_MultiJoueurs(VueCarte *vue, int largeurEcran, int hauteurEcran)
{
    if (!vue) return;

    int tailleCarte = ((largeurEcran < hauteurEcran) ? largeurEcran : hauteurEcran) - 160;
    if (tailleCarte > 850) tailleCarte = 850;

    vue->taillePixelTuile = tailleCarte / GRILLE_LARGEUR;
    tailleCarte = vue->taillePixelTuile * GRILLE_LARGEUR;

    vue->rect = (Rectangle){
        (largeurEcran - tailleCarte) * 0.4f,
        (hauteurEcran - tailleCarte) * 0.5f,
        (float)tailleCarte, (float)tailleCarte
    };

    vue->survolX = vue->survolY = -1;
    vue->zoneInsertion = INSERTION_AUCUNE;
    vue->ligneColonneActive = -1;

    if (!vue->visible) return;

    Vector2 souris = GetMousePosition();
    bool phaseInsertion = Verif_PhaseInsertion();

    if (vue->mode == MODE_INSERTION && phaseInsertion) {
        int idx = -1;
        vue->zoneInsertion = DetecterZone(vue, souris, &idx);
        vue->ligneColonneActive = idx;

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && vue->zoneInsertion != INSERTION_AUCUNE) {
            switch (vue->zoneInsertion) {
                case INSERTION_HAUT:
                    Labyrinthe_InsererTuileColonne(idx, true);
                    Tours_DeplacerJoueursColonne(idx, true, TAILLE_TUILE, GRILLE_HAUTEUR);
                    Tresors_DeplacerColonne(idx, true, false);
                    break;
                case INSERTION_BAS:
                    Labyrinthe_InsererTuileColonne(idx, false);
                    Tours_DeplacerJoueursColonne(idx, false, TAILLE_TUILE, GRILLE_HAUTEUR);
                    Tresors_DeplacerColonne(idx, false, true);
                    break;
                case INSERTION_GAUCHE:
                    Labyrinthe_InsererTuileLigne(idx, true);
                    Tours_DeplacerJoueursLigne(idx, true, TAILLE_TUILE, GRILLE_LARGEUR);
                    Tresors_DeplacerLigne(idx, true, false);
                    break;
                case INSERTION_DROITE:
                    Labyrinthe_InsererTuileLigne(idx, false);
                    Tours_DeplacerJoueursLigne(idx, false, TAILLE_TUILE, GRILLE_LARGEUR);
                    Tresors_DeplacerLigne(idx, false, true);
                    break;
                default: break;
            }

            vue->mode = MODE_NORMAL;
            vue->insertionEffectuee = true;
            Tours_InsertionEffectuee();
        }

        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            Labyrinthe_PivoterTuileHoraire(Labyrinthe_ObtenirTuileEnMain());
        }

        if (IsKeyPressed(KEY_ESCAPE)) vue->mode = MODE_NORMAL;
    }
    else {
        if (CheckCollisionPointRec(souris, vue->rect)) {
            vue->survolX = (int)(souris.x - vue->rect.x) / vue->taillePixelTuile;
            vue->survolY = (int)(souris.y - vue->rect.y) / vue->taillePixelTuile;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(souris, vue->rect)) {
            if (phaseInsertion) {
                vue->mode = MODE_INSERTION;
            }
        }
    }
}

void VueCarte_Dessiner_MultiJoueurs(const VueCarte *vue)
{
    if (!vue || !vue->visible) return;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 180});

    DrawRectangle((int)vue->rect.x - 8, (int)vue->rect.y - 8,
                  (int)vue->rect.width + 16, (int)vue->rect.height + 16, (Color){30, 25, 20, 250});
    DrawRectangleLinesEx((Rectangle){vue->rect.x - 8, vue->rect.y - 8,
                                     vue->rect.width + 16, vue->rect.height + 16}, 3, GOLD);

    int t = vue->taillePixelTuile;
    int ox = (int)vue->rect.x, oy = (int)vue->rect.y;

    for (int y = 0; y < GRILLE_HAUTEUR; y++) {
        for (int x = 0; x < GRILLE_LARGEUR; x++) {
            DessinerTuile(ox + x * t, oy + y * t, t, grilleLabyrinthe[y][x]);
        }
    }
    Tresors_Dessiner2D_DansRect(vue->rect, t);

    bool modeInsertion = vue->mode == MODE_INSERTION;

    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur* j = &gestionTours.joueurs[i];
        if (!j->actif) continue;

        float jx = vue->rect.x + (j->position_grille.x + 0.5f) * t;
        float jy = vue->rect.y + (j->position_grille.y + 0.5f) * t;

        bool estActif = (i == gestionTours.joueurActuelIndex);
        DessinerJoueurPion(jx, jy, 10, j->couleur, modeInsertion && !estActif, estActif);
    }

    Joueur* joueurActuel = Tours_JoueurActuel();
    Color couleurJoueur = joueurActuel ? joueurActuel->couleur : WHITE;

    if (vue->mode == MODE_INSERTION && Verif_PhaseInsertion()) {
        DessinerFleches(vue);
        DessinerTuileEnMain(vue);
        DrawText("MODE INSERTION", ox, oy - 35, 20, couleurJoueur);
    } else {
        if (vue->survolX >= 0) {
            DrawRectangleLinesEx((Rectangle){vue->rect.x + vue->survolX * t,
                                             vue->rect.y + vue->survolY * t, t, t}, 4, WHITE);
        }

        const char* instructions;
        if (Verif_PhaseInsertion()) {
            instructions = "Clic: Inserer tuile | TAB: Fermer";
        } else if (Verif_PhaseDeplacement()) {
            instructions = "WASD: Se deplacer | TAB: Fermer | ENTREE: Fin du tour";
        } else {
            instructions = "ENTREE: Passer au joueur suivant";
        }
        DrawText(instructions, ox, oy - 30, 16, LIGHTGRAY);
    }
}

bool VueCarte_EstEnModeInsertion(const VueCarte *vue)
{
    return vue && vue->mode == MODE_INSERTION;
}

// ============================================================
// HUD tours

void Labyrinthe_DessinerHUD_Tours(int largeurEcran, int hauteurEcran)
{
    Joueur* joueurActuel = Tours_JoueurActuel();
    if (!joueurActuel) return;

    int bandeauX = 20;
    int bandeauY = 20;
    int bandeauW = 350;
    int bandeauH = 100;

    DrawRectangle(bandeauX, bandeauY, bandeauW, bandeauH, (Color){0, 0, 0, 180});
    DrawRectangleLinesEx((Rectangle){bandeauX, bandeauY, bandeauW, bandeauH}, 2, joueurActuel->couleur);

    DrawCircle(bandeauX + 40, bandeauY + 50, 25, joueurActuel->couleur);
    DrawCircleLines(bandeauX + 40, bandeauY + 50, 26, WHITE);

    char texte[100];
    snprintf(texte, sizeof(texte), "%s", joueurActuel->pseudo);
    DrawText(texte, bandeauX + 80, bandeauY + 15, 24, WHITE);

    snprintf(texte, sizeof(texte), "Phase: %s", Tours_NomPhase());
    DrawText(texte, bandeauX + 80, bandeauY + 50, 18, joueurActuel->couleur);

    const char* instruction = "";
    switch (gestionTours.phase) {
        case PHASE_INSERTION:
            instruction = "TAB: Ouvrir carte et inserer";
            break;
        case PHASE_DEPLACEMENT:
            instruction = "WASD: Bouger | ENTREE: Fin";
            break;
        case PHASE_ATTENTE:
            instruction = "ENTREE: Tour suivant";
            break;
    }
    DrawText(instruction, bandeauX + 10, bandeauY + 75, 14, LIGHTGRAY);

    int listeX = bandeauX + bandeauW + 20;
    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur* j = &gestionTours.joueurs[i];
        if (!j->actif) continue;

        Color c = j->couleur;
        if (i != gestionTours.joueurActuelIndex) {
            c.a = 150;
        }

        DrawCircle(listeX + i * 40, bandeauY + 50, 12, c);
        if (i == gestionTours.joueurActuelIndex) {
            DrawCircleLines(listeX + i * 40, bandeauY + 50, 14, WHITE);
        }
    }
}





