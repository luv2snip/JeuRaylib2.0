//
// Created by linet on 13/01/2026.
//

#include "tresors.h"
#include "joueur.h"

#include <stdbool.h>
#include "raylib.h"

GestionTresors gestionTresors = {0};

bool CaseDepart_Joueur(int x, int y) {
    return (x == 0 && y == 0) || (x == 6 && y == 0) || (x ==  6 && y == 6) || (x == 0 && y == 6);
}

bool PositionDejaPrise (PositionGrille p, int nbDejaPlaces) {
    for (int i = 0; i < nbDejaPlaces; i++)
    {
        if (gestionTresors.tresors[i].position.x == p.x && gestionTresors.tresors[i].position.y == p.y)
            return true;
    }
    return false;
}

void Tresors_Initialiser(void) {
    gestionTresors.nbTresors = NB_TRESORS;

    for (int i = 0; i < NB_TRESORS; i++) {
        gestionTresors.tresors[i].numero = i;
        gestionTresors.tresors[i].collecte = false;

        // Placement aléatoire et  pas dans les 4 coins, pas de doublons
        PositionGrille p;
        do {
            p.x = GetRandomValue(0,  6);
            p.y = GetRandomValue(0, 6);
        } while (CaseDepart_Joueur(p.x, p.y) || PositionDejaPrise(p, i));

        gestionTresors.tresors[i].position = p;
    }
}

int Tresors_Nombre(void) {
    return gestionTresors.nbTresors;
}


PositionGrille Tresor_Position(int numero) {
    PositionGrille p = {0, 0};
    if (numero < 0 || numero >= NB_TRESORS) {
        return p;
    }
    return gestionTresors.tresors[numero].position;
}

bool Tresor_Collecte(int numero) {
    if (numero < 0 || numero >= NB_TRESORS) {
        return false;
    }
    return gestionTresors.tresors[numero].collecte;
}

// Renvoie le num du trésor sur une case, ou -1 si aucun (ou si déjà collecté)
int Tresor_SurCase(PositionGrille caseGrille) {
    for (int i = 0; i < NB_TRESORS; i++) {
        Tresor *t = &gestionTresors.tresors[i];
        if (!t->collecte && t->position.x == caseGrille.x && t->position.y == caseGrille.y) {
            return t->numero;
        }
    }
    return -1;
}

// Si un joueur arrive sur un trésor, on le marque comme collecté
// Retourne true si un trésor a été récupéré
bool Tresor_ESTCollecte(PositionGrille caseJoueur, int *numeroRecupere) {
    int numero = Tresor_SurCase(caseJoueur);
    if (numero == -1) {
        return false;
    }

    gestionTresors.tresors[numero].collecte = true;

    if (numeroRecupere) {
        *numeroRecupere = numero;
    }
    return true;
}

bool Tresor_MarquerCollecteNumero(int numero)
{
    if (numero < 0 || numero >= NB_TRESORS) return false;
    if (gestionTresors.tresors[numero].collecte) return false;

    gestionTresors.tresors[numero].collecte = true;
    return true;
}

// Même logique que joueurs : si une ligne/colonne bouge, les trésors dessus bougent aussi.

void Tresors_DeplacerLigne(int numero_ligne, bool versLaDroite, bool versLaGauche) {
    for (int i = 0; i < NB_TRESORS; i++){
        Tresor *t = &gestionTresors.tresors[i];
        if (t->collecte) {
            continue;
        }

        if (t->position.y == numero_ligne) {
            if (versLaDroite) t->position.x -= 1;
            else if (versLaGauche) t->position.x += 1;

            if (t->position.x < 0) {
                t->position.x = 6;
            }
            if (t->position.x >= 7) {
                t->position.x = 0;
            }
        }
    }
}

void Tresors_DeplacerColonne(int numero_colonne, bool versLeBas, bool versLeHaut){
    for (int i = 0; i < NB_TRESORS; i++) {
        Tresor *t = &gestionTresors.tresors[i];
        if (t->collecte) {
            continue;
        }
        if (t->position.x == numero_colonne) {
            if (versLeBas) {
                t->position.y -= 1;
            }
            else if (versLeHaut) {
                t->position.y += 1;
            }
            if (t->position.y < 0) {
                t->position.y = 6;
            }
            if (t->position.y >= 7) {
                t->position.y = 0;
            }
        }
    }
}


static Texture2D gTexTresors[NB_TRESORS] = {0};
static bool gTresorsTexChargees = false;

static const char* CHEMINS_TRESORS[NB_TRESORS] = {
    "../ressources/ring0.png",
    "../ressources/ring1.png",
    "../ressources/ring2.png",
    "../ressources/ring3.png",
    "../ressources/ring4.png",
    "../ressources/ring5.png",
    "../ressources/ring6.png",
    "../ressources/ring7.png",
    "../ressources/ring8.png",
    "../ressources/ring9.png",
    "../ressources/ring10.png",
    "../ressources/ring11.png",
    "../ressources/ring12.png",
    "../ressources/ring13.png",
    "../ressources/ring14.png",
    "../ressources/ring15.png",
    "../ressources/ring16.png",
    "../ressources/ring17.png",
    "../ressources/ring18.png",
    "../ressources/ring19.png",
    "../ressources/ring20.png",
    "../ressources/ring21.png",
    "../ressources/ring22.png",
    "../ressources/ring23.png"
};

void Tresors_ChargerRessources(void)
{
    if (gTresorsTexChargees) return;

    for (int i = 0; i < NB_TRESORS; i++) {
        if (!FileExists(CHEMINS_TRESORS[i])) {
            TraceLog(LOG_WARNING, "Texture manquante: %s", CHEMINS_TRESORS[i]);
            gTexTresors[i] = (Texture2D){0};
            continue;
        }

        gTexTresors[i] = LoadTexture(CHEMINS_TRESORS[i]);
        SetTextureFilter(gTexTresors[i], TEXTURE_FILTER_BILINEAR);
    }

    gTresorsTexChargees = true;
}


void Tresors_LibererRessources(void)
{
    if (!gTresorsTexChargees) return;

    for (int i = 0; i < NB_TRESORS; i++) {
        if (gTexTresors[i].id != 0) {
            UnloadTexture(gTexTresors[i]);
        }
        gTexTresors[i] = (Texture2D){0};
    }

    gTresorsTexChargees = false;
}

void Tresors_Dessiner3D(Camera camera, float tailleTuile, float hauteurBase)
{

    for (int i = 0; i < NB_TRESORS; i++) {
        Tresor *tr = &gestionTresors.tresors[i];
        if (tr->collecte) continue;

        Vector3 pos = {
            (tr->position.x + 0.5f) * tailleTuile,
            hauteurBase,
            (tr->position.y + 0.5f) * tailleTuile
        };

        Texture2D tex = gTexTresors[tr->numero] ;

        if (gTresorsTexChargees && tex.id != 0) {
            float size = tailleTuile * 0.25f;
            DrawBillboard(camera, tex, pos, size, WHITE);
        } else {
            DrawSphere(pos, tailleTuile * 0.08f, GOLD);
        }
    }
}

Texture2D Tresors_Texture(int numero)
{
    if (!gTresorsTexChargees) return (Texture2D){0};
    if (numero < 0 || numero >= NB_TRESORS) return (Texture2D){0};
    return gTexTresors[numero];
}

void Tresors_Dessiner2D_DansRect(Rectangle rectCarte, int taillePixelTuile)
{
    for (int i = 0; i < NB_TRESORS; i++) {
        Tresor *tr = &gestionTresors.tresors[i];
        if (tr->collecte) continue;

        float cx = rectCarte.x + (tr->position.x + 0.5f) * taillePixelTuile;
        float cy = rectCarte.y + (tr->position.y + 0.5f) * taillePixelTuile;

        Texture2D tex = gTexTresors[tr->numero];

        if (gTresorsTexChargees && tex.id != 0) {
            float size = taillePixelTuile * 0.55f;
            Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
            Rectangle dst = {cx, cy, size, size};
            Vector2 origin = {size * 0.5f, size * 0.5f};
            DrawTexturePro(tex, src, dst, origin, 0.0f, WHITE);
        } else {
            DrawCircle((int)cx, (int)cy, taillePixelTuile * 0.18f, GOLD);
        }
    }
}

