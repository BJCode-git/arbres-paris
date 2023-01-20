/**
 * \file graphe.h
 * \brief Structure de Graphe 
 * \author Brelot Julien
 * 
 * Fichier qui définit l'objet Graphe aisni que les fonctions associées 
 */

#ifndef GRAPHE_H
#define GRAPHE_H
#include "arbre.h"

/**
 * \struct Arbre_Algos
 * \brief Objet qui représente un arbre avec seulement les données utiles pour les algorithmes.
 */
typedef struct Arbre_Algos{
	int idbase;
	Point position;
}Arbre_Algos;

/**
 * \struct Arc
 * \brief Objet qui représente un arc (soit une corde entre 2 arbres ).
 *  Il s'agit d'un couple qui relie l'indice (g) d'un arbre dans un tableau d'arbre à un autre indice (d) de ce même tableau.
 */
typedef struct Arc{
	size_t g;
	size_t d;
}Arc;

/**
 * \struct Graphe
 * \brief Objet qui représente un graphe.
 */
typedef struct Graphe{
	Arbre_Algos *S; /*<! Tableau dynamique regroupant l'ensemble des arbres */
	Arc *A; /*<! Tableau dynamique regroupant l'ensemble des arcs */
	size_t n_sommets; /*<! Variable qui indique le nombre d'éléments contenu dans le tableau S */
	size_t n_sommets_allocated; /*<! Variable qui indique le nombre d'arbres dynamiquement alloués n_sommets_allocated >= n_sommets*/
	size_t n_arcs; /*<! Variable qui indique le nombre d'éléments contenu dans le tableau A*/
	size_t n_arcs_allocated; /*<! Variable qui indique le nombre d'arcs dynamiqueme alloués n_arcs_allocated >= n_arcs*/
}Graphe;

/**
 * \fn void initiate_Graphe(Graphe *G, size_t memory_dedicated_to_edges, size_t memory_dedicated_to_vertices)
 * \brief Initialise un graphe
 * Tente d'allouer memory_dedicated_to_edges éléments dans le tableau des sommets
 * Tente d'allouer memory_dedicated_to_vertices éléments dans le tableau des arcs
 *
 * \param *G Pointeur vers le graphe.
 * \param memory_dedicated_to_edges Variable qui indique le nombre d'éléments à alloués dans le tableau des sommets.
 * \param memory_dedicated_to_vertices Variable qui indique le nombre d'éléments à alloués dans le tableau des arcs.
 * \return void.
 */
void initiate_Graphe(Graphe *G, size_t memory_dedicated_to_edges, size_t memory_dedicated_to_vertices);

/**
 * \fn Arbre_Algos* ajout_Arbre_Graphe(Graphe *G,Arbre *a)
 * \brief Ajout un arbre (simplifié sous forme d'un Arbre_Algos) dans le graphe
 * \param *G Pointeur vers le graphe.
 * \param *a Pointeur vers un arbre.
 * \return Pointeur vers l'Arbre_Algos ajouté, null si l'arbre n'a pas pu être ajouté.
 */
Arbre_Algos* ajout_Arbre_Graphe(Graphe *G,Arbre *a);

Arbre_Algos* ajout_Arbre_algos_Graphe(Graphe *G,Arbre_Algos *a);

/**
 * \fn Arc* ajout_Arc_Graphe(Graphe *G,Arbre *a)
 * \brief Ajout un arbre (simplifié sous forme d'un Arbre_Algos) dans le graphe
 * \param *G Pointeur vers le graphe.
 * \param *a Pointeur vers un arbre.
 * \return Pointeur vers l'Arc ajouté, null si l'Arc n'a pas pu être ajouté.
 */
Arc* ajout_Arc_Graphe(Graphe *G,size_t i,size_t j);

/**
 * \fn void realloc_Arcs(Graphe *G,size_t number)
 * \brief Permet de réallouer un nombre d'arcs dans le tableau correspondant.
 * \param *G Pointeur vers le graphe.
 * \param *number nombre d'éléments alloués que doit contenir le tableau d'arc.
 * \return void
 */
void realloc_Arcs(Graphe *G,size_t number);

/**
 * \fn void shrink_to_fit_sommets(Graphe *G)
 * \brief Permet réduire le nombre de sommets alloués au nombre de sommets rééllement contenus.
 * \param *G Pointeur vers le graphe.
 * \return void
 */
void shrink_to_fit_sommets(Graphe *G);
/**
 * \fn void shrink_to_fit_arcs(Graphe *G)
 * \brief Permet réduire le nombre d'arcs alloués au nombre d'arcs rééllement contenus.
 * \param *G Pointeur vers le graphe.
 * \return void
 */
void shrink_to_fit_arcs(Graphe *G);
/**
 * \fn void shrink_to_fit_arcs(Graphe *G)
 * \brief Permet réduire le nombre d'arcs et de sommets alloués au nombre d'arcs et sommets rééllement contenus.
 * \param *G Pointeur vers le graphe.
 * \return void
 */
void shrink_to_fit(Graphe *G);

/**
 * \fn void fprint_Graphe(FILE *f,Graphe *G)
 * \brief Ecrit les informations d'un graphe.
 * Envoi les informations du graphe *G vers le flux *f.
 * La fonction n'ouvre ni ne ferme le flux *f.
 *
 * \param *f Pointeur vers un flux de fichier.
 * \param *G Pointeur vers un graphe.
 * \return void.
 */
void fprint_Graphe(FILE *f,Graphe *G);
/**
 * \fn void free_Graphe(Graphe *G)
 * \brief Permet de libérer les ressources utilisées par le graphe.
 * \param *G Pointeur vers le graphe.
 * \return void
 */
void free_Graphe(Graphe *G);

#endif