#include "../include/queue.h"
#include <stdio.h>

void initiate_queue(Queue *q, size_t elt_size, size_t nb_elt_allocated){
	q->nb_elt = 0;
	q->elt_size = elt_size;
	q->data = malloc(nb_elt_allocated*sizeof(elt_size));
	q->nb_allocated = nb_elt_allocated;
	if(q->data==NULL)
		q->nb_allocated = 0;
}

void push(Queue *q, void *elt){
	if(q->nb_elt+1 > q->nb_allocated){
		void* ptr = realloc(q->data, (q->nb_elt+1) * q->elt_size);
		if ( ptr == NULL){
			perror("Impossible d'ajouter plus d'élément à la file\n");
			return;
		}
		q->data = ptr;
		q->nb_allocated++;
	}

	char *cdata = (char*) q->data;
	cdata = cdata+q->nb_elt*q->elt_size;
	char *cpy_ptr = (char*) elt;

	for(size_t i = 0; i< q->elt_size;i++ ){
		cdata[i] = cpy_ptr[i];
	}

	q->nb_elt++;
}

void pop(Queue *q, void* ptr_value){
	if(q->nb_elt==0)
		return;

	char *cdata = (char*) q->data;
	cdata = cdata  + (q->nb_elt-1)*q->elt_size;
	char *cpy_ptr = (char*) ptr_value;

	for(size_t i = 0; i< q->elt_size;i++ ){
		cpy_ptr[i] = cdata[i] ;
	}
	q->nb_elt--;

	void* ptr = realloc(q->data, (q->nb_allocated-1) * q->elt_size);
	if ( ptr == NULL && q->nb_elt!=0){
		afficher_avertissement("Impossible de désallouer le dernier élément de la file ( %lu éléments, %lu alloués )\n",q->nb_elt,q->nb_allocated);
		return;
	}
	q->data = ptr;
	q->nb_allocated--;

}

int is_empty(Queue *q){
	return q->nb_elt==0;
}

void free_Queue(Queue *q){
	if(q==NULL)
		return;
	if(q->nb_allocated!=0)
		free(q->data);
}
