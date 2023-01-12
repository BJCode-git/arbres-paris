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


typedef struct {
	void *data;
	size_t elt_size;
	size_t nb_elt;
	size_t nb_allocated;
}Queue;


void initiate_queue(Queue *q, size_t elt_size, size_t initial_memory);
void push(Queue *q, void * elt);
void pop(Queue *q, void* ptr_value);
int is_empty(Queue *q);
void free_Queue(Queue *q);


#endif