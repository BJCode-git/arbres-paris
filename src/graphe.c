#include "../include/graphe.h"


void initiate_Graphe(Graphe *G, size_t memory_dedicated_to_edges, size_t memory_dedicated_to_vertices){
	printf("Initialisation du graphe ... \n");
	if(G==NULL)
		return;

	G->n_arcs=0;
	G->n_sommets=0;

	if(memory_dedicated_to_edges > 0){
		G->S = malloc(memory_dedicated_to_edges*sizeof(Arbre_Algos));
		G->n_sommets_allocated = memory_dedicated_to_edges;
	}
	else{
		G->S = malloc(10*sizeof(Arbre_Algos));
		G->n_sommets_allocated = 10;
	}

	if(memory_dedicated_to_vertices > 0){
		G->A = malloc(memory_dedicated_to_vertices*sizeof(Arc));
		G->n_arcs_allocated = memory_dedicated_to_vertices;
	}
	else{
		G->A = malloc(10*sizeof(Arc));
		G->n_arcs_allocated = 10;
	}
}

Arbre_Algos* ajout_Arbre_Graphe(Graphe *G,Arbre *a){
	if(G==NULL)
		return NULL;

	size_t n_allocated = G->n_sommets_allocated;

	if(G->n_sommets_allocated < G->n_sommets+1){

		Arbre_Algos *temp = (Arbre_Algos *) realloc(G->S,G->n_sommets_allocated*2*sizeof(Arbre_Algos));
		G->n_sommets_allocated=2*n_allocated;

		if(temp==NULL){

			temp = (Arbre_Algos *) realloc(G->S,(n_allocated + n_allocated/2)*sizeof(Arbre_Algos));
			G->n_sommets_allocated = n_allocated + n_allocated/2;
			
			if(temp==NULL){
				

				temp = (Arbre_Algos *) realloc(G->S,n_allocated*sizeof(Arbre_Algos));
				G->n_sommets_allocated=n_allocated + 1;

				if(temp ==NULL){
					afficher_erreur("Impossible de prendre plus d'arbres en compte dans la résolution");
					return NULL;
				}
			}

		}
		G->S =temp;
	}

	G->S[G->n_sommets].idbase=a->idbase;
	G->S[G->n_sommets].position=a->position;
	G->n_sommets+=1;

	return &G->S[G->n_sommets-1];

}

Arbre_Algos* ajout_Arbre_algos_Graphe(Graphe *G,Arbre_Algos *a){
	if(G==NULL)
		return NULL;

	size_t n_allocated = G->n_sommets_allocated;

	if(G->n_sommets_allocated < G->n_sommets+1){

		Arbre_Algos *temp = (Arbre_Algos *) realloc(G->S,G->n_sommets_allocated*2*sizeof(Arbre_Algos));
		G->n_sommets_allocated=2*n_allocated;

		if(temp==NULL){

			temp = (Arbre_Algos *) realloc(G->S,(n_allocated + n_allocated/2)*sizeof(Arbre_Algos));
			G->n_sommets_allocated = n_allocated + n_allocated/2;
			
			if(temp==NULL){
				

				temp = (Arbre_Algos *) realloc(G->S,n_allocated*sizeof(Arbre_Algos));
				G->n_sommets_allocated=n_allocated + 1;

				if(temp ==NULL){
					afficher_erreur("Impossible de prendre plus d'arbres en compte dans la résolution");
					return NULL;
				}
			}

		}
		G->S =temp;
	}

	G->S[G->n_sommets].idbase=a->idbase;
	G->S[G->n_sommets].position=a->position;
	G->n_sommets+=1;

	return &G->S[G->n_sommets-1];

}


Arc* ajout_Arc_Graphe(Graphe *G,size_t u,size_t v){
	if(G==NULL)
		return NULL;

	size_t n_allocated = G->n_arcs_allocated;

	if(G->n_arcs_allocated < G->n_arcs+1){
		//printf("\n REALLOCATION ARCS ... size : %lu vs allocated : %lu \n",n_allocated*2*sizeof(Arc), n_allocated*sizeof(Arc));

		Arc *temp = (Arc *) realloc(G->A,n_allocated*2*sizeof(Arc));
		G->n_arcs_allocated=2*n_allocated;

		if(temp==NULL){

			//printf("\n \t 1ST ATTEMPT FAILED REALLOCATION ARCS ... \n");

			temp = (Arc *) realloc(G->S,(n_allocated + ( (size_t) n_allocated/2))*sizeof(Arc));
			G->n_arcs_allocated = n_allocated + n_allocated/2;
			
			if(temp==NULL){
				// printf("\n \t 2ND ATTEMPT FAILED REALLOCATION ARCS ... \n");

				temp = (Arc *) realloc(G->S,n_allocated*sizeof(Arc));
				G->n_arcs_allocated=n_allocated + 1;

				if(temp == NULL){

					afficher_erreur("Impossible d'ajouter plus d'arcs pour la résolution");
					return NULL;

				}
			}
		}
		G->A = temp;
	}

	//printf(" \t -> tentative d'ajout de : ( %i ; %i )  ",G->S[u].idbase,G->S[v].idbase);
	
	G->A[G->n_arcs].g = u;
	G->A[G->n_arcs].d = v;
	//printf("  ---> ( %i ; %i ) \n",G->S[G->A[G->n_arcs].g].idbase, G->S[G->A[G->n_arcs].d].idbase);

	// permet d'ajouter en conservant l'odre lexicographique 
	/*
	G->S[G->A[i].g].idbase > G->S[G->A[i-1].g].idbase || 
	( G->S[G->A[i].g].idbase == G->S[G->A[i-1].g].idbase && G->S[G->A[i].d].idbase > G->S[G->A[i-1].d].idbase ) 
	*/

	for(size_t i=G->n_arcs; 
	i>0 && (G->S[G->A[i].g].idbase < G->S[G->A[i-1].g].idbase || 
	( G->S[G->A[i].g].idbase == G->S[G->A[i-1].g].idbase && G->S[G->A[i].d].idbase < G->S[G->A[i-1].d].idbase ) 
	) 
	; i--){
		Arc temp=G->A[i-1];
		G->A[i-1] = G->A[i];
		G->A[i]=temp;
	}
	
	G->n_arcs++;

	return &G->A[G->n_arcs-1];
}

void realloc_Arcs(Graphe *G,size_t number){
	Arc *temp = (Arc *) realloc(G->A,number*sizeof(Arc));
	
	if(temp==NULL && number!=0){

		perror("Impossible d'ajouter plus d'arcs pour la résolution");
		return;
	}
	G->n_arcs_allocated=number;
	G->A = temp;
}

void shrink_to_fit_sommets(Graphe *G){
	if(G->n_sommets < G->n_sommets_allocated){
		Arbre_Algos *temp = (Arbre_Algos *) realloc(G->S,G->n_sommets*sizeof(Arbre_Algos));
		if( temp !=NULL || G->n_sommets==0){
			G->S = temp;
			G->n_sommets_allocated = G->n_sommets;
		}
		else
			afficher_avertissement("Sommets -> reduction mémoire allouée échoué \n"); 
	}
}

void shrink_to_fit_arcs(Graphe *G){
	if(G->n_arcs < G->n_arcs_allocated){
		Arc *temp = (Arc *) realloc(G->A,G->n_arcs*sizeof(Arc));
		if( temp !=NULL || G->n_arcs==0){
			G->A = temp;
			G->n_arcs_allocated = G->n_sommets;
		}
		else
			afficher_avertissement("Arcs -> reduction mémoire allouée échoué"); 
	}
}

void shrink_to_fit(Graphe *G){
	shrink_to_fit_arcs(G);
	shrink_to_fit_sommets(G);
}

void fprint_Graphe(FILE *f,Graphe *G){


	fprintf(f,"Nombre de sommets : %lu  \n",G->n_sommets);
	fprintf(f,"***** Sommets *****\n");
	for(size_t i=0; i<G->n_sommets;i++){
		fprintf(f,"\t Arbre n°%i, position : (%lf ; %lf) \n",G->S[i].idbase,G->S[i].position.x,G->S[i].position.y);
	}

	fprintf(f,"\n\nNombre d'arcs : %lu \n",G->n_arcs);
	fprintf(f,"***** Arcs ***** \n");
	for(size_t i=0; i<G->n_arcs;i++){
		fprintf(f,"\t ( n°%i ; n°%i ) \n",G->S[G->A[i].g].idbase, G->S[G->A[i].d].idbase);
	}


}

void free_Graphe(Graphe *G){
	if(G==NULL)
		return;
	free(G->A);
	free(G->S);
}