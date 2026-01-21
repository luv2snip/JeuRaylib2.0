cmake_minimum_required(VERSION 3.15)
project(raylib_base C)

set(CMAKE_C_STANDARD 11)

add_executable(${PROJECT_NAME}
        main.c

        #labyrinthe logique, 2D et 3D
        labyrinthe/labyrinthe_logique.c
        labyrinthe/labyrinthe_logique.h

        labyrinthe/labyrinthe_rendu2d.c
        labyrinthe/labyrinthe_rendu2d.h

        labyrinthe/labyrinthe_rendu3d.c
        labyrinthe/labyrinthe_rendu3d.h

        #Moteur 3D
        Moteur3D/Moteur3D.c
        Moteur3D/Moteur3D.h

        #Affichage
        AffichageJeu/Affichage_Jeu.c
        AffichageJeu/Affichage_Jeu.h

        #Menu et Paramètres
        Menus/menu.c
        Menus/menu.h
        Menus/Affichage_Parametre.c
        Menus/Affichage_Parametre.h
        Menus/Affichage_Credits.c
        Menus/Affichage_Credits.h
        Menus/Affichage_Regles.c
        Menus/Affichage_Regles.h


        #Joueur
        joueurs_tresors/joueur.c
        joueurs_tresors/joueur.h
        joueurs_tresors/tresors.c
        joueurs_tresors/tresors.h

        #Sauvegarde
        sauvegarde/sauvegarde.c
        sauvegarde/sauvegarde.h
        Menus/vainqueur.c
        Menus/vainqueur.h
        main.c


)

# Find Raylib
# ---------------------------------------------------------------------------------------
set(RAYLIB_VERSION 5.5)
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
)
FetchContent_MakeAvailable(raylib)

# Link raylib to the project
target_link_libraries(${PROJECT_NAME} raylib)

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")
endif()
# ---------------------------------------------------------------------------------------
# End Raylib