//
// Created by linet on 11/01/2026.
//
#include "Affichage_Credits.h"
#include "raylib.h"
#include "menu.h"

#define WIDTH 1920
#define HEIGHT 1080

#define Titre 0
#define SousTitre 1
#define Section 2
#define Nom 3
#define Role 4
#define Normal 5

struct Credit {
    char *text ;
    int type ;
};

float TailleTexte (int type) {
    switch (type) {
        case Titre : return 110 ;
        case SousTitre : return 55 ;
        case Section : return 48 ;
        case Nom : return 34;
        case Role : return 30;
        case Normal : return 30;
    }
}

float DecalageTexte (int type) {
    if (type == Role) return 30 ;
}

float interligneTexte (int type) {
    switch (type) {
        case Titre : return 30 ;
        case Section : return 26 ;
        case Nom : return 18;
        case Role : return 12;
        default:return 14 ;
    }
}

int affichageCredit () {
    InitWindow(WIDTH, HEIGHT, "LABYRINTHE - Credits");
    InitAudioDevice();
    SetTargetFPS(60);

    Music music = LoadMusicStream("../ressources/musique1.mp3");
    music.looping = true;
    PlayMusicStream(music);

    Font fontMenu = LoadFont("../ressources/font-menu.ttf");
    Color base = (Color){78, 74, 72, 255};

    Rectangle btnRetour= (Rectangle){25,10, 300, 90 };


    // création de mon tableau de texte selon ma structure crédit
    struct Credit credits[] = {
        {"CREDITS", Titre},
        {"Labyrinthe Lord of the Rings", SousTitre},
        {"\"Un labyrinthe pour les gouverner tous\"", Normal},
        {"", Normal},

        {"Projet scolaire", Section},
        {"1ere annee : Cycle ingenieur (ECE)", Normal},
        {"", Normal},

        {"La Communaute du Code", Section},

        {"Matthieu - Textures & Moteur", Nom},
        {"- Creation des textures", Normal},
        {"- Developpement moteur 2D et 3D", Normal},
        {"- Design visuel (murs, cartes au tresor...)", Normal},
        {"", Normal},

        {"Alexander - Interface & Audio ", Nom},
        {"- Menu du jeu", Normal},
        {"- Integration sons (libres de droits)", Normal},
        {"- Pages graphiques", Normal},
        {"", Normal},

        {"Line - Gameplay & Logique", Nom},
        {"- Logique du labyrinthe", Normal},
        {"- Structures des joueurs et tresor", Normal},
        {"- Regles & ecran des credits", Normal},
        {"", Normal},

        {"Technologies", Section},
        {"Raylib (bibliotheque graphique & multimedia)", Normal},
        {"Langage : C", Normal},
        {"", Normal},

        {"Merci d'avoir joue !", Nom}
    };
    Texture2D background = LoadTexture("../ressources/fond_credits.png");

    int nb_element = sizeof(credits) / sizeof(credits[0]);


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
        int SepartionColonne = 13;

        // Colonne 1
        float y1 = startY;
        // parcourt de la colonne 1
        for (int i = 0; i < SepartionColonne; i++) {
            if (credits[i].text[0] == '\0') {
                y1 += 26;
            }

            int type = credits[i].type;

            DrawTextEx(fontMenu, credits[i].text, (Vector2){col1X + DecalageTexte(type), y1}, TailleTexte(type), 2, WHITE);

            y1 += TailleTexte(type) + interligneTexte(type);
        }
        // Colonne 2
        float y2 = startY + 220;

        for (int i = SepartionColonne; i < nb_element; i++) {
            if (credits[i].text[0] == '\0') {
                y2 += 26;
                continue;
            }

            int type = credits[i].type;

            DrawTextEx(fontMenu, credits[i].text, (Vector2){col2X + DecalageTexte(type), y2},TailleTexte(type), 2, WHITE);

            y2 += TailleTexte(type) + interligneTexte(type);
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