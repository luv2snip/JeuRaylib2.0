//
// Created by alexa on 18/01/2026.
//

#include "vainqueur.h"
#include "..//joueurs_tresors//joueur.h"
#include "menu.h"
#include "raylib.h"
#include "Affichage_Parametre.h"

#define WIDTH 1920
#define HEIGHT 1080

#define BTN_WIDTH 800
#define BTN_HEIGHT 80
#define BTN_SPACING 20
#define BTN_X ((WIDTH - BTN_WIDTH) / 2)

int declarationVainqueur() {

        appliquer_style();
        Color couleurMenuPrincipal = (Color){78, 74, 72, 255};
        Color fondTxt = {220, 215, 210, 255};

        int nombreBoutons = 6;
        int hauteurTotaleBoutons = nombreBoutons * BTN_HEIGHT + (nombreBoutons - 1) * BTN_SPACING;
        int btnStartY = (HEIGHT - hauteurTotaleBoutons) / 2 + 100;

        Rectangle btnNouvellePartie= {BTN_X, btnStartY + 4 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
        Rectangle btnQuitter= {BTN_X, btnStartY + 5 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};

        InitWindow(WIDTH, HEIGHT, "VICTOIRE !");
        InitAudioDevice();
        SetTargetFPS(60);

        Music music = LoadMusicStream("../ressources/musiqueVictoire.mp3");
        music.looping = false;
        PlayMusicStream(music);

        Font fontMenu = LoadFont("../ressources/font-menu.ttf");
        Texture2D background = LoadTexture("../ressources/victoire.jpg");

        while (!WindowShouldClose()) {
            UpdateMusicStream(music);
            BeginDrawing();

            ClearBackground(RAYWHITE);
            DrawTexture(background, 0, 0, WHITE);

            DrawTexture(background, 0, 0, WHITE);
            DrawTexturePro(background,(Rectangle){0, 0, background.width, background.height},(Rectangle){0, 0, WIDTH, HEIGHT},(Vector2){0, 0},0.0f,WHITE);

            float titre1X = centrerTexteX(fontMenu, "VICTOIRE !", 100, 2);
            DrawTextEx(fontMenu, "VICTOIRE!", (Vector2){titre1X, 25}, 100, 2, WHITE);

            DrawTextEx(fontMenu, "Le vainqueur est : ", (Vector2){745, 300}, 60, 2, WHITE);

            const char* nom = gestionTours.joueurs[gestionTours.gagnant].pseudo;
            DrawText(TextFormat("%s", nom), 300, 400, 60, WHITE);

            DrawTextEx(fontMenu, "Merci d'avoir joue !", (Vector2){740, 500}, 60, 2, WHITE);

            DrawRectangleRec(btnNouvellePartie, fondTxt);
            if (GuiButton(btnNouvellePartie, "")) {
                StopMusicStream(music);
                UnloadMusicStream(music);
                CloseAudioDevice();
                CloseWindow();
                affichageParametres();
            }
            Vector2 pos1 = centrerTexteDansBouton(fontMenu, "Nouvelle partie", 60, 2, btnNouvellePartie);
            DrawTextEx(fontMenu, "Nouvelle partie", pos1, 60, 2, couleurMenuPrincipal);

            DrawRectangleRec(btnQuitter, fondTxt);
            if (GuiButton(btnQuitter, "")) {
                StopMusicStream(music);
                UnloadMusicStream(music);
                CloseAudioDevice();
                CloseWindow();
                break;
            }
            Vector2 pos5 = centrerTexteDansBouton(fontMenu, "Quitter", 60, 2, btnQuitter);
            DrawTextEx(fontMenu, "Quitter", pos5, 60, 2, couleurMenuPrincipal);

            EndDrawing();
        }

        StopMusicStream(music);
        UnloadMusicStream(music);
        CloseAudioDevice();
        CloseWindow();
        return 0;

}