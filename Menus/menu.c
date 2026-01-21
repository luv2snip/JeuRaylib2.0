#include "menu.h"
#include "../Moteur3D/Moteur3D.h"
#include "../AffichageJeu/Affichage_Jeu.h"
#include "../Menus/Affichage_Parametre.h"
#define RAYGUI_IMPLEMENTATION
#include "vainqueur.h"
#include "../Menus/Affichage_Credits.h"
#include "../Menus/Affichage_Regles.h"
#include "../raygui.h"
#include "../joueurs_tresors/tresors.h"
#define WIDTH 1920
#define HEIGHT 1080

#define BTN_WIDTH 800
#define BTN_HEIGHT 80
#define BTN_SPACING 20  // Espacement entre les boutons


#define BTN_X ((WIDTH - BTN_WIDTH) / 2)

void appliquer_style() {
    GuiSetStyle(DEFAULT, TEXT_SIZE, 26);
    GuiSetStyle(DEFAULT, TEXT_SPACING, 2);

    GuiSetStyle(BUTTON, BORDER_WIDTH, 3);


    GuiSetStyle(BUTTON, BASE_COLOR_NORMAL,  0xF0C300);
    GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0xC6A54AFF);
    GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, 0x0B100DFF);

    GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL,  0xE6CF8BFF);
    GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, 0xB89B4A);
    GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, 0x8A6E2FFF);

    GuiSetStyle(BUTTON, TEXT_COLOR_FOCUSED, 0xF0C300FF);
    GuiSetStyle(BUTTON, TEXT_COLOR_PRESSED, 0xC6A54AFF);
}

float centrerTexteX(Font font, const char* texte, float fontSize, float spacing) {
    Vector2 textSize = MeasureTextEx(font, texte, fontSize, spacing);
    return (WIDTH - textSize.x) / 2;
}

Vector2 centrerTexteDansBouton(Font font, const char* texte, float fontSize, float spacing, Rectangle btn) {
    Vector2 textSize = MeasureTextEx(font, texte, fontSize, spacing);
    float x = btn.x + (btn.width - textSize.x) / 2;
    float y = btn.y + (btn.height - textSize.y) / 2;
    return (Vector2){x, y};
}

void menuPrincipal() {
    appliquer_style();
    Color couleurMenuPrincipal = (Color){78, 74, 72, 255};
    Color fondTxt = {220, 215, 210, 255};



    int nombreBoutons = 6;
    int hauteurTotaleBoutons = nombreBoutons * BTN_HEIGHT + (nombreBoutons - 1) * BTN_SPACING;
    int btnStartY = (HEIGHT - hauteurTotaleBoutons) / 2 + 100;  // +100 pour laisser place au titre

    Rectangle btnNouvellePartie= {BTN_X, btnStartY, BTN_WIDTH, BTN_HEIGHT};
    Rectangle btnPartiePrecedente= {BTN_X, btnStartY + (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
    Rectangle btnRegles= {BTN_X, btnStartY + 2 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
    Rectangle btnCredits= {BTN_X, btnStartY + 3 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
    Rectangle btnQuitter= {BTN_X, btnStartY + 4 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
    Rectangle btn3D= {BTN_X, btnStartY + 5 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};

    InitWindow(WIDTH, HEIGHT, "LABYRINTHE");
    InitAudioDevice();
    SetTargetFPS(60);

    Music music = LoadMusicStream("../ressources/musique1.mp3");
    music.looping = true;
    PlayMusicStream(music);

    Font fontMenu = LoadFont("../ressources/font-menu.ttf");
    Texture2D background = LoadTexture("../ressources/Terre-du-milieu-2.jpg");

    while (!WindowShouldClose()) {
        UpdateMusicStream(music);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(background, 0, 0, WHITE);


        float titre1X = centrerTexteX(fontMenu, "LABYRINTHE", 100, 2);
        DrawTextEx(fontMenu, "LABYRINTHE", (Vector2){titre1X, 25}, 100, 2, WHITE);


        const char* titre2 = "LORD OF THE RINGS";
        const char* titre3D = "3D";
        Vector2 size2 = MeasureTextEx(fontMenu, titre2, 90, 2);
        Vector2 size3D = MeasureTextEx(fontMenu, titre3D, 90, 2);
        float totalWidth = size2.x + 20 + size3D.x;  // 20 = espacement entre les deux
        float startX = (WIDTH - totalWidth) / 2;
        DrawTextEx(fontMenu, titre2, (Vector2){startX, 160}, 90, 2, WHITE);
        DrawTextEx(fontMenu, titre3D, (Vector2){startX + size2.x + 20, 160}, 90, 2, WHITE);

        float betaX = centrerTexteX(fontMenu, "Beta", 70, 2);
        DrawTextEx(fontMenu, "Beta", (Vector2){betaX, 270}, 70, 2, YELLOW);


        DrawRectangleRec(btnNouvellePartie, fondTxt);
        if (GuiButton(btnNouvellePartie, "")) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            affichageParametres(false);
        }
        Vector2 pos1 = centrerTexteDansBouton(fontMenu, "Nouvelle partie", 60, 2, btnNouvellePartie);
        DrawTextEx(fontMenu, "Nouvelle partie", pos1, 60, 2, couleurMenuPrincipal);


        DrawRectangleRec(btnPartiePrecedente, fondTxt);
        if (GuiButton(btnPartiePrecedente, "")) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            // Fonction pour charger une partie précédente
        }
        Vector2 pos2 = centrerTexteDansBouton(fontMenu, "Charger une partie precedente", 60, 2, btnPartiePrecedente);
        DrawTextEx(fontMenu, "Charger une partie precedente", pos2, 60, 2, couleurMenuPrincipal);


        DrawRectangleRec(btnRegles, fondTxt);
        if (GuiButton(btnRegles, "")) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            affichageRegles(false);
        }


        Vector2 pos3 = centrerTexteDansBouton(fontMenu, "Regles", 60, 2, btnRegles);
        DrawTextEx(fontMenu, "Regles", pos3, 60, 2, couleurMenuPrincipal);


        DrawRectangleRec(btnCredits, fondTxt);
        if (GuiButton(btnCredits, "")) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            affichageCredit(false);
        }
        Vector2 pos4 = centrerTexteDansBouton(fontMenu, "Credits", 60, 2, btnCredits);
        DrawTextEx(fontMenu, "Credits", pos4, 60, 2, couleurMenuPrincipal);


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



        DrawRectangleRec(btn3D, fondTxt);
        if (GuiButton(btn3D, "")) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            CloseAudioDevice();
            CloseWindow();
            declarationVainqueur();
        }
        Vector2 pos6 = centrerTexteDansBouton(fontMenu, "Victoire", 60, 2, btn3D);
        DrawTextEx(fontMenu, "Victoire", pos6, 60, 2, couleurMenuPrincipal);


        EndDrawing();
    }

    StopMusicStream(music);
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
}

// Retourne true si on reprend la partie

bool menuPause(void)
{
    appliquer_style();


    static bool init = false;
    static Font fontMenu;
    static Texture2D background;

    if (!init) { //tt au meme endroit ressources et couleur
        fontMenu = LoadFont("../ressources/font-menu.ttf");
        background = LoadTexture("../ressources/Terre-du-milieu-2.jpg");
        init = true;
    }
    Color couleurMenuPrincipal = (Color){78, 74, 72, 255};
    Color fondTxt = (Color){220, 215, 210, 255};

    typedef enum { PAGE_PAUSE = 0, PAGE_CREDITS = 1, PAGE_REGLES = 2 } PagePause;
    static PagePause page = PAGE_PAUSE;
    DrawTexture(background, 0, 0, WHITE);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 120});

    if (page == PAGE_PAUSE)
    {
        int nombreBoutons = 5;
        int hauteurTotaleBoutons = nombreBoutons * BTN_HEIGHT + (nombreBoutons - 1) * BTN_SPACING;
        int btnStartY = (HEIGHT - hauteurTotaleBoutons) / 2 + 50;

        Rectangle btnContinuerPartie = (Rectangle){BTN_X, btnStartY, BTN_WIDTH, BTN_HEIGHT};
        Rectangle btnSauvegarder     = (Rectangle){BTN_X, btnStartY + (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
        Rectangle btnRegles          = (Rectangle){BTN_X, btnStartY + 2 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
        Rectangle btnCredits         = (Rectangle){BTN_X, btnStartY + 3 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};
        Rectangle btnQuitter         = (Rectangle){BTN_X, btnStartY + 4 * (BTN_HEIGHT + BTN_SPACING), BTN_WIDTH, BTN_HEIGHT};

        float titreX = centrerTexteX(fontMenu, "JEU MIS EN PAUSE", 100, 2);
        DrawTextEx(fontMenu, "JEU MIS EN PAUSE", (Vector2){titreX, 200}, 100, 2, WHITE);

        DrawRectangleRec(btnContinuerPartie, fondTxt);
        if (GuiButton(btnContinuerPartie, "")) {
            DisableCursor();
            return true; // reprendre la partie
        }
        Vector2 pos1 = centrerTexteDansBouton(fontMenu, "Continuer la partie", 60, 2, btnContinuerPartie);
        DrawTextEx(fontMenu, "Continuer la partie", pos1, 60, 2, couleurMenuPrincipal);

        DrawRectangleRec(btnSauvegarder, fondTxt);
        if (GuiButton(btnSauvegarder, "")) {
            // sauvegarde
        }
        Vector2 pos2 = centrerTexteDansBouton(fontMenu, "Sauvegarder la partie", 60, 2, btnSauvegarder);
        DrawTextEx(fontMenu, "Sauvegarder la partie", pos2, 60, 2, couleurMenuPrincipal);

        // Regles
        DrawRectangleRec(btnRegles, fondTxt);
        if (GuiButton(btnRegles, "")) {
            affichageRegles();
            DisableCursor();
            return true; // reprendre la partie
        }
        Vector2 pos3 = centrerTexteDansBouton(fontMenu, "Regles", 60, 2, btnRegles);
        DrawTextEx(fontMenu, "Regles", pos3, 60, 2, couleurMenuPrincipal);


        DrawRectangleRec(btnCredits, fondTxt);
        if (GuiButton(btnCredits, "")) {
            affichageCredit();
            DisableCursor();
            return true; // reprendre la partie
        }
        Vector2 pos4 = centrerTexteDansBouton(fontMenu, "Credits", 60, 2, btnCredits);
        DrawTextEx(fontMenu, "Credits", pos4, 60, 2, couleurMenuPrincipal);
        DrawRectangleRec(btnQuitter, fondTxt);

        if (GuiButton(btnQuitter, "")) {
            CloseWindow();
        }
        Vector2 pos5 = centrerTexteDansBouton(fontMenu, "Quitter", 60, 2, btnQuitter);
        DrawTextEx(fontMenu, "Quitter", pos5, 60, 2, couleurMenuPrincipal);
    }
    return false; // rester en pause
}

