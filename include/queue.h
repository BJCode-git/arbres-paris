/**
 * \file queue.h
 * \brief Structure de queue pour certains algorithmes
 * \author Brelot Julien
 * 
 * Fichier qui définit une structure de queue pour améliorer la complexité et la simplicité de certains algorithmes.
 */

#ifndef QUEUE_H
#define QUEUE_H
#include <stdlib.h>
#include "parse_cmd.h"

/**
 * \struct Queue
 * \brief Objet représentant une file d'attente (FIFO)
 * Queue garde les données en mémoire comme un tableau dynamique.
 * Nénanmoins les fonctions associées permettent de gérer ces données comme une file d'attente.
 */
typedef struct {
	void *data; /*<!* Poiteur qui pointe vers la zone mémoire allouée dynamiquement pour les données de la Queue */
	size_t elt_size; /*<! Taille mémoire d'un élément  */
	size_t nb_elt; /*<! Nombre d'éléments   */
	size_t nb_allocated; /*<! Nombre d'éléments alloués */
}Queue;

/**
 * \fn initiate_queue(Queue *q, size_t elt_size, size_t initial_memory)
 * \brief Initialise la queue et la taille de chaque élément qui sera stocké en mémoire.
 * \param *q Pointeur vers la Queue à initialiser
 * \param elt_size La taille d'un élément
 * \param initial_memory Le nombre d'éléments qui sera préalloués de taille elt_size
 * \return void.
 */
void initiate_queue(Queue *q, size_t elt_size, size_t initial_memory);

/**
 * \fn push(Queue *q, void *elt)
 * \brief Ajoute un élément à la Queue.
 * Attention, la queue doit avoir été initialisée et le pointeur elt doit renvoyer vers une donnée de taille supérieure ou égale à
 * q.elt_size sinon il risque d'y avoir des erreurs d'accès à une zone mémoire non autorisée ou des comportements incertains.
 * \param *q Pointeur vers la Queue
 * \param void* elt
 * \return void.
 */
void push(Queue *q, void * elt);

/**
 * \fn pop(Queue *q, void *ptr_value)
 * \brief Supprime le premier élément de la file et copie sa valeur dans ptr_value
 * Attention, il faut que ptr_value pointe vers une zone mémoire suffisament grande pour pouvoir copié la tête de la Queue.
 * \param *q Pointeur vers la Queue
 * \param *ptr_value Pointeur vers une variable où copier la valeur de la tête de la Queue.
 * \return void.
 */
void pop(Queue *q, void* ptr_value);

/**
 * \fn is_empty(Queue *q)
 * \brief Test si la Queue est vide
 * \param *q Pointeur vers la Queue
 * \return 0 si la queue est vide, 1 sinon .
 */
int is_empty(Queue *q);

/**
 * \fn free_Queue(Queue *q)
 * \brief Libère la mémoire alllouée pour la Queue.
 * \param *q Pointeur vers la Queue
 * \return void.
 */
void free_Queue(Queue *q);


#endif