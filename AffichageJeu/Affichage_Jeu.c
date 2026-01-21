#include "raylib.h"
#include "Affichage_Jeu.h"
#include "../labyrinthe/labyrinthe_logique.h"
#include "../labyrinthe/labyrinthe_rendu2d.h"
#include "../labyrinthe/labyrinthe_rendu3d.h"
#include "../Moteur3D/Moteur3D.h"
#include "../joueurs_tresors/joueur.h"
#include <time.h>
#include <stdio.h>
#include "../joueurs_tresors/tresors.h"
#include "../Menus/menu.h"
#include "../Menus/vainqueur.h"
#define WIDTH 1920
#define HEIGHT 1080
static bool pause = false;

// ============================================================
// Boucle de jeu principale avec système de tours
// ============================================================

int Play(void)
{
    InitWindow(WIDTH, HEIGHT, "LABYRINTHE-Lord of the Rings");
    InitAudioDevice();
    SetTargetFPS(60);

    Music music = LoadMusicStream("../ressources/musique1.mp3");
    music.looping = true;
    PlayMusicStream(music);

    // Charger les textures des tuiles (I, L, T)
    Tuiles2D_Charger();
    Tresors_ChargerRessources();

    // Initialisation du labyrinthe
    Labyrinthe_Initialiser((unsigned int)time(NULL));
    Tresors_Initialiser();
    DistribuerCartesTresors();

    // Construction des murs
    Mur murs[4096];
    int nombreMurs = 0;
    Labyrinthe_ConstruireMurs(murs, 4096, &nombreMurs);

    // Initialisation du moteur 3D
    Moteur3D moteur;
    Moteur3D_Init(&moteur);

    // Initialiser les positions 3D de tous les joueurs
    for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
        Joueur_MettreAJourPosition3D(&gestionTours.joueurs[i], TAILLE_TUILE);
    }

    // Positionner la caméra sur le premier joueur
    Moteur3D_SetPositionJoueur(&moteur, 0);

    // Vue carte
    VueCarte vueCarte = {0};

    // Variable pour suivre le changement de joueur
    int dernierJoueur = -1;

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_M)) {
            pause = !pause;
            if (pause) {
                EnableCursor();
            } else {
                DisableCursor();
            }
        }

        if (!pause) {
            // ============================================================
            // Détection du changement de joueur
            // ============================================================

            if (gestionTours.joueurActuelIndex != dernierJoueur) {
                // Nouveau joueur : repositionner la caméra
                Moteur3D_SetPositionJoueur(&moteur, gestionTours.joueurActuelIndex);
                dernierJoueur = gestionTours.joueurActuelIndex;

                // Fermer la carte si elle était ouverte
                if (vueCarte.visible) {
                    VueCarte_Basculer(&vueCarte);
                    if (!pause) DisableCursor();

                }
            }

            // ============================================================
            // Gestion des touches globales
            // ============================================================

            // TAB : basculer la carte
            if (IsKeyPressed(KEY_TAB)) {
                VueCarte_Basculer(&vueCarte);
                if (vueCarte.visible) {
                    EnableCursor();
                } else {
                    DisableCursor();
                }
            }

            // R : régénérer le labyrinthe (debug/test)
            if (IsKeyPressed(KEY_R) && !VueCarte_EstEnModeInsertion(&vueCarte)) {
                Labyrinthe_Initialiser((unsigned int)time(NULL));
                Labyrinthe_ConstruireMurs(murs, 4096, &nombreMurs);

                // Réinitialiser les joueurs
                Tours_Initialiser(4);
                for (int i = 0; i < gestionTours.nombreJoueurs; i++) {
                    Joueur_MettreAJourPosition3D(&gestionTours.joueurs[i], TAILLE_TUILE);
                }
                Moteur3D_SetPositionJoueur(&moteur, 0);
                dernierJoueur = 0;
            }

            if (gestionTours.partieTerminee) {
                if (gestionTours.partieTerminee) {
                    Tuiles2D_Liberer();
                    Tresors_LibererRessources();
                    Moteur3D_Unload(&moteur);
                    StopMusicStream(music);
                    UnloadMusicStream(music);
                    CloseAudioDevice();
                    CloseWindow();

                    declarationVainqueur();
                    return 0;
                }
            }


            // ============================================================
            // Gestion du tour par tour
            // ============================================================

            // ENTREE : Passer au tour suivant (si en phase déplacement ou attente)
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                if (Verif_PhaseDeplacement()) {
                    // Le joueur termine son déplacement
                    Phase_Suivante();  // Passe en PHASE_ATTENTE
                }
                else if (Verif_PhaseAttente()) {
                    // Passer au joueur suivant
                    Passer_JoueurSuivant();
                }
            }

            // ============================================================
            // Mise à jour de la carte et insertions
            // ============================================================

            VueCarte_MettreAJour_MultiJoueurs(&vueCarte, WIDTH, HEIGHT);

            // Si une insertion a été effectuée, reconstruire les murs
            if (vueCarte.insertionEffectuee) {
                Labyrinthe_ConstruireMurs(murs, 4096, &nombreMurs);
                vueCarte.insertionEffectuee = false;
            }

            // ============================================================
            // Mise à jour du moteur 3D (déplacement)
            // ============================================================

            if (!vueCarte.visible) {
                // Mise à jour avec gestion multi-joueurs
                Moteur3D_Update_MultiJoueurs(&moteur, murs, nombreMurs, dt);
            }
            // ============================================================
            // Rendu
            // ============================================================
        }
        BeginDrawing();

        // Fond coloré selon le joueur actuel
        Joueur* joueurActuel = Tours_JoueurActuel();
        Color fondBase = (Color){70, 10, 5, 255};
        if (joueurActuel) {
            // Teinter légèrement le fond avec la couleur du joueur
            fondBase.r = (unsigned char)(fondBase.r * 0.8f + joueurActuel->couleur.r * 0.2f);
            fondBase.g = (unsigned char)(fondBase.g * 0.8f + joueurActuel->couleur.g * 0.2f);
            fondBase.b = (unsigned char)(fondBase.b * 0.8f + joueurActuel->couleur.b * 0.2f);
        }
        ClearBackground(fondBase);

        // Rendu 3D avec tous les pions visibles
        Moteur3D_Draw_MultiJoueurs(&moteur, murs, nombreMurs);

        // ============================================================
        // Interface utilisateur

        if (!vueCarte.visible) {
            // Mini-carte avec tous les joueurs
            Labyrinthe_DessinerMiniCarte2D_MultiJoueurs(WIDTH, HEIGHT);

            // HUD du système de tours
            Labyrinthe_DessinerHUD_Tours(WIDTH, HEIGHT);

            // Instructions en bas
            const char* instructions = "";
            switch (gestionTours.phase) {
                case PHASE_INSERTION:
                    instructions = "TAB: Ouvrir carte pour inserer une tuile";
                    break;
                case PHASE_DEPLACEMENT:
                    instructions = "WASD: Se deplacer | SHIFT: Courir | ENTREE: Terminer le tour";
                    break;
                case PHASE_ATTENTE:
                    instructions = "ENTREE: Passer au joueur suivant";
                    break;
            }
            DrawText(instructions, 20, HEIGHT - 30, 18, WHITE);
        }

        // Vue carte plein écran
        VueCarte_Dessiner_MultiJoueurs(&vueCarte);
        Tresors_DessinerCarteObjectifHUD(gestionTours.joueurActuelIndex);
        ConditionVictoire();

        if (pause) {
            // dessine le menu pause au-dessus du jeu
            if (menuPause()) {
                pause = false; // reprendre
                DisableCursor(); // désactiver le curseur en reprenant
            }
        }

        EndDrawing();
    }

    // ============================================================
    // Nettoyage
    // ============================================================

    Tuiles2D_Liberer();
    Tresors_LibererRessources();
    Moteur3D_Unload(&moteur);
    CloseWindow();

    return 0;
}