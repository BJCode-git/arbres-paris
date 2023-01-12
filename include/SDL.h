/**
 * \file SDL.h
 * \brief Gestion de l'affichage et du rendu graphique des résultats.
 * \author Brelot Julien
 * 
 * Permet de gérer l'affichage des arbres et de la corde reliante une fois les agrithmes executés et le graphe final obtenu.
 */

#ifndef SDL_HANDLE_H
#define SDL_HANDLE_H
#include <SDL2/SDL.h>
#include "graphe.h"

typedef struct MainWindow{
	SDL_Window *window;
	SDL_Renderer *render;
	int width;
	int height;
	int padding;
	int available_width;
	int available_height;
}MainWindow;

void MainWindowConstructor(MainWindow *widget);
void affichage_graphique(MainWindow *widget,Graphe *G);
void quitter_affichage(MainWindow *widget);

void drawCircle(MainWindow *widget, float x, float y, float rayon);

#endif