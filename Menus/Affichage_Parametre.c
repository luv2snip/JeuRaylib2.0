//
// Created by linet on 07/01/2026.
//
//
#include "Affichage_Parametre.h"
#include "raylib.h"
#include <string.h>
#include "../AffichageJeu/Affichage_Jeu.h"
#include "menu.h"
#include "../joueurs_tresors/joueur.h"
#define WIDTH 1920
#define HEIGHT 1080
#define CARACTERESMAX 9

Joueur joueurs[4] = {0};
int nbJoueurs = 0; // pour calculer combien de joueurs sont réellement remplis


bool textBox(Rectangle textBox, char *pseudo, int *index){
    bool mouseOnText=false;
    if (CheckCollisionPointRec(GetMousePosition(), textBox)) {
        mouseOnText = true;
    }
    else {
        mouseOnText = false;
    }

    if (mouseOnText){
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (*index < CARACTERESMAX))
            {
                pseudo[*index] = key;
                pseudo[*index+1] = '\0';
                (*index)++;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE))
        {
            (*index)--;
            if (*index < 0) {
                *index = 0;
            }
            pseudo[*index] = '\0';
        }
    }
    else {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    return mouseOnText;
}

int affichageParametres() {
    InitWindow(WIDTH, HEIGHT, "LABYRINTHE- Parametres du jeu");
    InitAudioDevice();
    SetTargetFPS(60);

    Music music = LoadMusicStream("../ressources/musique1.mp3");
    music.looping = true;
    PlayMusicStream(music);

    Font fontMenu = LoadFont("../ressources/font-menu.ttf");

    Color couleurMenuPrincipal=(Color){78, 74, 72, 255};
    Color couleurPion[4]={RED, BLUE, GREEN, YELLOW};

    Rectangle textBox1 = (Rectangle){ 350, 370, 250, 80 };
    Rectangle textBox2 = (Rectangle){ 350, 470, 250, 80 };
    Rectangle textBox3 = (Rectangle){ 350, 570, 250, 80 };
    Rectangle textBox4 = (Rectangle){ 350, 670, 250, 80 };
    // changer son emplacment ?
    Rectangle btnValider = (Rectangle){ 25, 850, 300, 90 };
    Rectangle btnRetour= (Rectangle){25,25, 300, 90 };

    Rectangle box[4]={textBox1, textBox2, textBox3, textBox4};
    char pseudo[4][CARACTERESMAX+1]={0, 0, 0, 0};
    int index[4]={0, 0, 0, 0};
    int pion[4]={0};

    Texture2D background = LoadTexture("../ressources/Terre-du-milieu-2.jpg");
    while (!WindowShouldClose()) {
        // booléen pour savoir si la souris au dessus du  bouton
        bool hoverValider = CheckCollisionPointRec(GetMousePosition(), btnValider);
        bool clicValider  = hoverValider && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        bool hoverRetour = CheckCollisionPointRec(GetMousePosition(), btnRetour);
        bool clicRetour  = hoverRetour && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        bool box1 = textBox(box[0], pseudo[0], &index[0]);
        bool box2 = false;
        bool box3 = false;
        bool box4 = false;
        Vector2 mouse = GetMousePosition();

        UpdateMusicStream(music);

        if (!box1) {
            box2 = textBox(box[1], pseudo[1], &index[1]);
        }

        if (!box1 && !box2) {
            box3 = textBox(box[2], pseudo[2], &index[2]);
        }

        if (!box1 && !box2 && !box3) {
            box4 = textBox(box[3], pseudo[3], &index[3]);
        }

        if (!box1 && !box2 && !box3 && !box4) {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }

        bool tracer[4];
        for (int i = 0; i < 4; i++) {
            tracer[i] = CheckCollisionPointRec(GetMousePosition(), box[i]);
        }

        BeginDrawing();

        ClearBackground(RAYWHITE); //mettre un fond d'écran
        DrawTexture(background, 0, 0, WHITE);
        // quand l'utilisateur clique sur la bouton valider : copie le pseudo dans la struct joueur

        if (clicValider)
        {
            char pseudosValides[NB_JOUEUR_MAX][TAILLE_PSEUDO] = {0};
            Color couleursValides[NB_JOUEUR_MAX] = {0};

            int nb = 0;

            for (int i = 0; i < 4 && nb < NB_JOUEUR_MAX; i++)
            {
                if (pseudo[i][0] != '\0')
                {
                    // pseudo
                    strncpy(pseudosValides[nb], pseudo[i], TAILLE_PSEUDO - 1);
                    pseudosValides[nb][TAILLE_PSEUDO - 1] = '\0';

                    // couleur choisie
                    couleursValides[nb] = couleurPion[pion[i]];

                    nb++;
                }
            }

                // Enregistrer dans la structure globale du jeu
                Tours_ConfigurerMenu(nb, pseudosValides, couleursValides);

                StopMusicStream(music);
                UnloadMusicStream(music);
                CloseAudioDevice();
                CloseWindow();

                Play();

                return 0;

        }

        if (clicRetour)
        {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            menuPrincipal();
        }


        for (int i = 0; i < 4; i++){
            DrawRectangleRec(box[i], LIGHTGRAY);
            if (tracer[i])
            {
                DrawRectangleLines(box[i].x, box[i].y, box[i].width, box[i].height, RED);
            }
            else
            {
                DrawRectangleLines(box[i].x, box[i].y, box[i].width, box[i].height, DARKGRAY);
            }

            DrawText(pseudo[i], box[i].x + 5, box[i].y + 8, 40, MAROON);
            DrawCircle(
                box[i].x +box[i].width +125, box[i].y+box[i].height/2,20, couleurPion[pion[i]]
                );

            Rectangle btnGauche ={
                box[i].x + box[i].width + 20,
                box[i].y + 15,
                40,
                50
            };

            Rectangle btnDroit={
                box[i].x + box[i].width + 200,
                box[i].y + 15,
                40,
                50
            };

            if (CheckCollisionPointRec(mouse, btnGauche)) {
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    pion[i] = (pion[i] + 3) % 4;
                }
            }

            if (CheckCollisionPointRec(mouse, btnDroit)) {
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    pion[i] = (pion[i] + 1) % 4;
                }
            }

            DrawRectangleRec(btnGauche, LIGHTGRAY);
            DrawRectangleLines(btnGauche.x, btnGauche.y, btnGauche.width, btnGauche.height, DARKGRAY);
            DrawText("<", btnGauche.x + 12, (int)btnGauche.y + 5, 40, BLACK);

            DrawRectangleRec(btnDroit, LIGHTGRAY);
            DrawRectangleLines(btnDroit.x, btnDroit.y, btnDroit.width, btnDroit.height, DARKGRAY);
            DrawText(">", btnDroit.x + 12, btnDroit.y + 5, 40, BLACK);
        }

        DrawTextEx(fontMenu, "Parametres du jeu", (Vector2){650, 100}, 100, 2, WHITE);
        DrawTextEx(fontMenu, "Joueurs :", (Vector2){25, 300}, 60, 2, WHITE);

        DrawTextEx(fontMenu, "Pseudo joueur 1 : ", (Vector2){25, 400}, 40, 2, WHITE);
        DrawTextEx(fontMenu, "Pseudo joueur 2 : ", (Vector2){25, 500}, 40, 2, WHITE);
        DrawTextEx(fontMenu, "Pseudo joueur 3 : ", (Vector2){25, 600}, 40, 2, WHITE);
        DrawTextEx(fontMenu, "Pseudo joueur 4 : ", (Vector2){25, 700}, 40, 2, WHITE);
        // dessin du bouton valider
        DrawRectangleRec(btnValider, hoverValider ? GRAY : LIGHTGRAY);
        DrawRectangleLinesEx(btnValider, 1, DARKGRAY);
        DrawTextEx(fontMenu, "Valider", (Vector2){120, 875}, 40,2, GRAY);

        DrawRectangleRec(btnRetour, hoverRetour ? GRAY : LIGHTGRAY);
        DrawRectangleLinesEx(btnRetour, 1, DARKGRAY);
        DrawTextEx(fontMenu, "Retour", (Vector2){120, 50}, 40,2, GRAY);

        EndDrawing();
    }

    CloseWindow();
    StopMusicStream(music);
    UnloadMusicStream(music);
    CloseAudioDevice();
    return 0;
}