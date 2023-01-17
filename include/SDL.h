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

/**
 * \struct MainWindow
 * \brief Objet associée à la principale fenêtre Graphique
 * Permet de gérer les paramètres de l' affichage graphique ainsi que le rendu.
 */
typedef struct MainWindow{
	SDL_Window *window;
	SDL_Renderer *render;
	int width;
	int height;
	int padding;
	int available_width;
	int available_height;
}MainWindow;

/**
 * \fn MainWindowConstructor(MainWindow *widget)
 * \brief  Permet de constuire un objet Mainwindow
 * \param *widget Pointeur vers la MainWindow à initialiser
 * \return void
 */
void MainWindowConstructor(MainWindow *widget);

/**
 * \fn affichage_graphique(MainWindow *widget,Graphe *G)
 * \brief Permet de visualiser le Graphe G à l'aide du widget.
 * \param *widget Pointeur vers la MainWindow qui se charge du rendu
 * \param *G Pointeur vers un Graphe qui contient les données à visualiser
 * \return void
 */
void affichage_graphique(MainWindow *widget,Graphe *G);

/**
 * \fn quitter_affichage(MainWindow *widget)
 * \brief Quitte l'affichage et libère les ressources.
 * \param *widget Pointeur vers la MainWindow gérant l'affichage
 * \return void
 */
void quitter_affichage(MainWindow *widget);

/**
 * \fn   drawCircle(MainWindow *widget, float x, float y, float rayon)
 * \brief Permet d'afficher un disque dans une MainWindow.
 * \param *widget Pointeur vers la MainWindow qui se charge du rendu
 * \param x coordonée cartésienne x du point dans la fenêtre
 * \param y coordonée cartésienne x du point dans la fenêtre
 * \param rayon rayon du disque
 * \return 
 */	
void drawCircle(MainWindow *widget, float x, float y, float rayon);

#endif