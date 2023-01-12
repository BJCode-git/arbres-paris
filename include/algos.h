/**
 * \file algos.h
 * \brief Algorithmes pour les graphes
 * \author Brelot Julien
 * 
 * Fichier contenant les algorithmes sur le graphes (parcours, connexité, Prim, etc..)
 */

#ifndef ALGO_H
#define ALGO_H

#include <float.h>
#include <math.h>
#include "queue.h"

#include "graphe.h"
#include "signal_handler.h"
//#include "parse_cmd.h"

extern size_t nb_arbres_traites;
extern size_t indice_arbre_traite;


/**
 * \fn float distance_euclidienne_au_carre(Point *a, Point *b)
 * \brief Calcul de la distance euclidienne entre 2 points en coordonnées cartésiennes .
 *
 * \param *a Pointeur vers le premier point.
 * \param *b Pointeur vers le deuxième point.
 * \return Distance entre les deux points.
 */
float distance_euclidienne_au_carre(Point *a, Point *b);

/**
 * \fn float distance(Point *a, Point *b)
 * \brief Calcul de la distance euclidienne entre 2 points en coordonnées WGS 84.
 *
 * \param *a Pointeur vers le premier point.
 * \param *b Pointeur vers le deuxième point.
 * \return Distance entre les deux points.
 */
float distance(Point *a, Point *b);

/**
 * \fn int arbre_couvrant_heavy_memory(Graphe *G,double longueur_max)
 * \brief Fonction qui calcule l'arbre couvrant de poids minimum en utilisant Prim.
 * 
 * On suppose le graphe en entré complet (tous les arbres peuvent à priori être relié à tous les autres).
 * On construit donc progressivement les arcs.
 * Pour cela, on utilise un tableau des distances, si on ne peut allouer plus de mémoire,
 * On appelle arbre_couvrant_light_memory_qui travaille en place mais en O(n³).
 * Cette fonction est en O(n²) en temps et O(n) en espace, avec n le nombre de sommet.
 * La valeur de retour indique si on a réussi le calcul, s'il y a eu un interruption où si le graphe n'est à priori pas connexe.
 * En effet, à cause de la limite de longueur d'un arc, le graphe ainsi modifié peut ne pas être un arbre.
 * Ainsi il se peut que le graphe ne soit pas connexe.
 *
 * \param *G Pointeur vers le Graphe.
 * \param *longueur_max Longueur max d'un arc entre 2 sommets.
 * \return -1 s'il y a eu une interruption (SIGINT) ou un problème, 1 si l'arbre est connexe, 0 s'il ne l'est pas à priori.
 */
int arbre_couvrant_heavy_memory(Graphe *G,double longueur_max);

/**
 * \fn int arbre_couvrant_light_memory_(Graphe *G,double longueur_max)
 * \brief Fonction qui calcule l'arbre couvrant de poids minimum en utilisant Prim.
 * Fonction analogue à arbre_couvrant_heavy_memory.
 * Celle-ci est en O(n³) en temps et O(1) en espace.
 *
 * \param *G Pointeur vers le Graphe.
 * \param *longueur_max Longueur max d'un arc entre 2 sommets.
 * \return void
 */
void arbre_couvrant_light_memory_(Graphe *G,double longueur_max);

//void arbre_couvrant(Graphe *G,double longueur_max);

/**
 * \fn int est_connexe(Graphe *G)
 * \brief Fonction qui détermine si un graphe est connexe ou non.
 *
 * \param *G Pointeur vers le Graphe.
 * \return -1 s'il y a un problème, 1 si l'arbre est connexe, 0 s'il ne l'est pas.
 */
int est_connexe(Graphe *G);

/**
 * \fn int extrait_plus_grande_composante_connexe(Graphe *G,Options *o)
 * \brief Fonction qui trouve les composantes connexes et restreint le graphe à la plus grande (en nombre de sommets).
 * Cette fonction sauvegarde les statistiques des composantes dans le fichier de sauvegarde des résultats indiqué dans les Options
 * 
 * \param *G Pointeur vers le Graphe.
 * \param *o Pointeurs vers les options.
 * \return -1 s'il y a un problème,0 sinon.
 */
int extrait_plus_grande_composante_connexe(Graphe *G,Options *o);

/**
 * \fn double diametre(Graphe *G)
 * \brief Fonction qui calcul le diamètre du graphe.
 * 
 * \param *G Pointeur vers le Graphe.
 * \return -1 s'il y a un problème, le diamètre sinon.
 */
double diametre(Graphe *G);

/**
 * \fn float degre_moyen(Graphe *G)
 * \brief Fonction qui calcul le degré moyen du graphe.
 * 
 * \param *G Pointeur vers le Graphe.
 * \return -1 s'il y a un problème,le degré moyen sinon.
 */
float degre_moyen(Graphe *G);





#endif