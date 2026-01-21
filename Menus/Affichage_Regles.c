//
// Created by linet on 11/01/2026.
//

#include "Affichage_Regles.h"
#include "raylib.h"
#include "menu.h"
#include "menu.h"
#define WIDTH 1920
#define HEIGHT 1080


#define Titre 0
#define SousTitre 1
#define Section 2
#define Nom 3
#define Role 4
#define Normal 5

struct Regle {
    char *text ;
    int type ;
};

float TailleTextes(int type) {
    switch (type)
    {
        case Titre:
            return 70;      // avant 110

        case SousTitre:
            return 36;      // avant 55

        case Section:
            return 30;      // avant 48

        case Nom:
            return 24;      // avant 34

        case Role:
            return 22;      // avant 30

        case Normal:
            return 26;      // avant 30

        default:
            return 22;
    }
}

float DecalageTextes (int type) {
    if (type == Role) return 30 ;
}

float interligneTextes (int type) {
    switch (type) {
        case Titre : return 15 ;
        case Section : return 26 ;
        case Nom : return 18;
        case Role : return 12;
        default:return 14 ;
    }
}

int affichageRegles() {

    InitWindow(WIDTH, HEIGHT, "LABYRINTHE - Regles");
    InitAudioDevice();
    SetTargetFPS(60);

    Music music = LoadMusicStream("../ressources/musique1.mp3");
    music.looping = true;
    PlayMusicStream(music);

    Font fontMenu = LoadFont("../ressources/font-menu.ttf");
    Color base = (Color){78, 74, 72, 255};
    Rectangle btnRetour= (Rectangle){25,10, 300, 90 };
    // création de mon tableau de texte selon ma structure crédit

struct Regle regle[] = {
    {"REGLES : Labyrinthe Lord of the Rings", Titre},

    {"Informations", Section},
    {"2 a 4 joueurs", Normal},
    {"Duree : environ 30 minutes", Normal},
    {" ", Normal},

    {"But du jeu", Section},
    {"Vous penetrez dans un labyrinthe de la Terre du Milieu ", Normal},
    {"a la recherche d'anneaux du pouvoir. A chaque tour, vous faites coulisser", Normal},
    {"les couloirs pour creer un chemin vers votre objectif. Le premier ", Normal},
    {"joueur a trouver tous ses tresors et a revenir sur sa case de depart", Normal},
    {"gagne.", Normal},
    {" ", Normal},

    {"Mise en place", Section},
    {"Chaque joueur regarde la carte affichee a l'ecran : ", Normal},
    {"elle indique son premier tresor a trouver.", Normal},
    {" ", Normal},

    {"Deroulement d'un tour", Section},
    {"Un tour se joue toujours en 2 etapes :", Normal},
    {"1) Modification des couloirs", Normal},
    {"2) Deplacement du pion", Normal},
    {" ", Normal},

    {"1) Modification des couloirs", Section},
    {"Les cases de bord grisees indiquent ou inserer la plaque Couloir", Normal},
    {"supplementaire. Appuyer sur le plateau pour afficher la tuile a inserer,", Normal},
    {"un clic doit permet de la faire tourner. Puis choisissez une rangee et", Normal},
    {"cliquer sur le vide a cote pour pousee la tuile vers dans le plateau.", Normal},
    {"Une seule plaque a l'oppose est expulsee : le labyrinthe change.", Normal},

    {"2) Deplacement du pion", Section},
    {"Apres la modification, deplacez votre pion sur un couloir ininterrompu.", Normal},
    {"Vous pouvez aller aussi loin que vous voulez, ou rester sur place.", Normal},
    {"Quand vous avez termine d'avancer appuyer deux fois sur tab", Normal},
    {"pour finir votre tour.", Normal},
    {"", Normal},

    {"Tresors et points", Section},
    {"Si vous atteignez le tresor recherche, vous gagnez 1 point.", Normal},
    {"Vous regardez ensuite la carte suivante affichee : elle", Normal},
    {"indique votre prochain objectif.", Normal},
    {"", Normal},

    {"Fin de la partie", Section},
    {"La partie se termine quand un joueur a tous ses tresor", Normal},
    {"et ramene son pion sur sa case de depart.", Normal},
    {"Ce joueur est declare vainqueur.", Normal},
    };

    Texture2D background = LoadTexture("../ressources/fond_credits.png");

    int nb_element = sizeof(regle) / sizeof(regle[0]);

    while (!WindowShouldClose()) {
        bool hoverRetour = CheckCollisionPointRec(GetMousePosition(), btnRetour);
        bool clicRetour  = hoverRetour && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        UpdateMusicStream(music);

        BeginDrawing();
        // Image en fond
        DrawTexture(background, 0, 0, WHITE);
        DrawTexturePro(background,(Rectangle){0, 0, background.width, background.height},(Rectangle){0, 0, WIDTH, HEIGHT},(Vector2){0, 0},0.0f,WHITE);
        DrawRectangle(0, 0, WIDTH, HEIGHT, (Color){0, 0, 0, 120});

        float col1X = 140;
        float col2X = 1050;
        float startY = 90;
        int SepartionColonne = 20;

        // Colonne 1
        float y1 = startY;
        // parcourt de la colonne 1
        for (int i = 0; i < SepartionColonne; i++) {
            if (regle[i].text[0] == '\0') {
                y1 += 26;
            }

            int type = regle[i].type;

            DrawTextEx(fontMenu, regle[i].text, (Vector2){col1X + DecalageTextes(type), y1}, TailleTextes(type), 2, WHITE);

            y1 += TailleTextes(type) + interligneTextes(type);
        }
        // Colonne 2
        float y2 = startY + 80;

        for (int i = SepartionColonne; i < nb_element; i++) {
            if (regle[i].text[0] == '\0') {
                y2 += 26;
                continue;
            }

            int type = regle[i].type;

            DrawTextEx(fontMenu, regle[i].text, (Vector2){col2X + DecalageTextes(type), y2},TailleTextes(type), 2, WHITE);

            y2 += TailleTextes(type) + interligneTextes(type);
        }

        DrawRectangleRec(btnRetour, hoverRetour ? GRAY : LIGHTGRAY);
        DrawRectangleLinesEx(btnRetour, 1, DARKGRAY);
        DrawTextEx(fontMenu, "Retour", (Vector2){120, 35}, 40,2, GRAY);

        if (clicRetour)
        {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            menuPrincipal();
        }

        EndDrawing();
    }
    UnloadFont(fontMenu);
    UnloadTexture(background);

    StopMusicStream(music);
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}