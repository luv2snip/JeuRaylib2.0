#include "../raygui.h"
// Created by alexa on 19/12/2025.//
//

#ifndef RAYLIB_BASE_MENU_H
#define RAYLIB_BASE_MENU_H

#include "raylib.h"

void appliquer_style();

float centrerTexteX(Font font, const char* texte, float fontSize, float spacing);
Vector2 centrerTexteDansBouton(Font font, const char* texte, float fontSize, float spacing, Rectangle btn);

int NombreJoueur();
void menuPrincipal();
bool menuPause();

#endif
