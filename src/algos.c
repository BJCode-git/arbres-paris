#include "../include/algos.h"
//#include <windows.h>

void loadingBar(float percent){
// 0 - black background,
// A - Green Foreground
	//system("color 0A");
	static char already_initialised=0;

	if(!already_initialised){
		printf("\n\n Construction arbre couvrant...\n\n");
		printf("\t\t");
		already_initialised =1;
	}

	// Print initial loading bar
	printf("\033[33;47m");
	for (int i = 0; i < 40 - (int) (percent*100/2.5); i++)
		printf(" ");

	printf("\033[0;34m"); 
	//fflush(stdout);
	printf("  %.2f %%",percent*100);
	printf("\033[0;44m"); 
	fflush(stdout);
	// Set the cursor again starting
	// point of loading bar
	printf("\r");
	printf("\t\t");

	// Print loading bar progress
	for (int i = 0; i< (int) (percent*100/2.5) && i < 40; i++) {
		printf(" ");
	}
	fflush(stdout);
} 

size_t nb_arbres_traites=0;
size_t indice_arbre_traite=0;


float distance_euclidienne_au_carre(Point *a, Point *b){
	return (b->x - a->x)*(b->x - a->x) + (b->y - a->y)*(b->y - a->y);
}

float distance(Point *a, Point *b){
	return 2*asin( sqrt( pow(sin((a->x-b->x)/2),2) + cos(a->x)*cos(b->x)*pow(sin((a->y-b->y)/2),2) ) );
}

int arbre_couvrant_heavy_memory(Graphe *G, double longueur_max){

	if(G==NULL){
		fprintf(stderr,"!! Problème rencontré : Graphe NULL !!\n");
		return -1;
	}

	if(G->n_sommets==0){
		fprintf(stderr,"!! Problème rencontré : Graphe vide !!\n");
		return -1;
	}

	if(G->n_arcs!=0)
		G->n_arcs=0;

	
	size_t *index_u_distances= (size_t *) malloc(G->n_sommets*sizeof(double));
	if(index_u_distances == NULL){
		perror("Allocation error : Impossible de trouver l'arbre couvrant rapidement \n");
		arbre_couvrant_light_memory_(G,longueur_max);
		return 1;
	}

	index_u_distances[0]=0;
	for(size_t i = 1;i<G->n_sommets;i++){
		index_u_distances[i]=0;
	}

	size_t index_u=0,index_v=1;
	double poids_min;
	
	ignore_temporairement_signal(SIGINT);
	int est_connexe=1;
	for(size_t i=0;i<G->n_sommets;i++){
		
		index_u = i;
		index_v = i+1;
		poids_min = FLT_MAX;
		// recherche des distances min
		for(size_t j=i+1;j<G->n_sommets;j++){

			if(is_signal_blocked(SIGINT)){
				reset_signal_flag(SIGINT);
				return -1;
			}
		
			
			double d = distance(&G->S[i].position,&G->S[j].position);
			double d_min = distance(&G->S[index_u_distances[j]].position,&G->S[j].position);

			if(d <= poids_min){
				poids_min = d;
				index_u = i;
				index_v = j;
			}
			if(d<=d_min){
				index_u_distances[j] = i;
			}
			
		}
		if(is_signal_blocked(SIGINT))
			break;

		Arbre_Algos temp=G->S[i+1];
		G->S[i+1]= G->S[index_v];
		G->S[index_v]=temp;

		if(poids_min<= longueur_max)
			ajout_Arc_Graphe(G,index_u,i+1);
		else
			est_connexe = 0;
		

		indice_arbre_traite = i;
		nb_arbres_traites++;
		loadingBar((float) nb_arbres_traites/G->n_sommets);
	}

	loadingBar(1.0);
	printf("\033[0;0m");
	printf("\n\n");

	free(index_u_distances);

	int b = is_signal_blocked(SIGINT);
	reset_signal_flag(SIGINT);
	if(b)
		return -1;
	
	return est_connexe;
}

// Fonctionnel, trop long, O(n3)
void arbre_couvrant_light_memory_(Graphe *G,__attribute_maybe_unused__ double longueur_max){

	if(G->n_arcs!=0)
		G->n_arcs=0;
	
	size_t index_explore=0;	
	size_t index_v, index_u;
	

	float poids_min;
	for(size_t i=0;i<G->n_sommets && index_explore< G->n_sommets;i++){

		poids_min =FLT_MAX;
		index_v =index_explore+1; 
		index_u =index_explore;
		
		for(size_t j=0;j<index_explore+1 && j<G->n_sommets;j++){

			for(size_t k=index_explore+1; k<G->n_sommets;k++){

				float d = distance(&G->S[j].position,&G->S[k].position);
				if(d < poids_min){
					poids_min = d;
					index_u = j;
					index_v = k;
				}
			}
		}
		index_explore= index_explore +1 == G->n_sommets ? index_explore : index_explore +1;
		indice_arbre_traite = index_explore;

		Arbre_Algos temp=G->S[index_explore];
		G->S[index_explore]= G->S[index_v];
		G->S[index_v]=temp;

		nb_arbres_traites++;
		ajout_Arc_Graphe(G,index_u,index_explore);
		loadingBar((float) nb_arbres_traites/G->n_sommets);
	}
	loadingBar(1.0);
	printf("\033[0;0m");
	printf("\n\n");
	
}

int est_connexe(Graphe *G){

	unsigned char *sommet_visite = (unsigned char *) calloc(sizeof(unsigned char), G->n_sommets);
	if(sommet_visite==NULL)
		return -1;

	Queue A_explorer;
	initiate_queue(&A_explorer,sizeof(size_t), G->n_sommets/4);

	
	push(&A_explorer,&G->A[0].g);
	//printf("elt size : %lu , nb allocated : %lu, nb_elt : %lu \n ",A_explorer.elt_size, A_explorer.nb_allocated,A_explorer.nb_elt);
	sommet_visite[G->A[0].g]=1;


	size_t count = 1;
	ignore_temporairement_signal(SIGINT);
	while(!is_empty(&A_explorer) && count!=G->n_sommets && !is_signal_blocked(SIGINT)){
		size_t s=0;
		pop(&A_explorer, &s);
		
		for(size_t j=0; j<G->n_arcs;j++){
			if(G->A[j].g!=s && G->A[j].d!=s)
				continue;
			
			size_t voisin=G->A[j].g;
			if(G->A[j].g==s)
				voisin=G->A[j].d;
			if(sommet_visite[voisin]==0){
				push(&A_explorer,&voisin);
				sommet_visite[voisin]=1;
			}

		}
		count++;
	}

	free_Queue(&A_explorer);

	int b = is_signal_blocked(SIGINT);
	reset_signal_flag(SIGINT);

	if(b)
		return -1;
	
	return count==G->n_sommets;

}


int extrait_plus_grande_composante_connexe(Graphe *G,Options *o){
	// chaque composante est définie par un numéro distinct de 0
	size_t *composantes_connexes = (size_t*) calloc(sizeof(size_t), G->n_sommets);
	size_t composante_actuelle = 1, taille_composante = 1;
	size_t composante_max = 1, taille_composante_max = 1;
	
	
	size_t count_sommet = 0;

	Queue q;
	initiate_queue(&q,sizeof(size_t), G->n_sommets/4);
	push(&q,&G->A[0].g);
	composantes_connexes[G->A[0].g]= composante_actuelle;


	// Construction des composantes connexes 
	size_t last_index=1;
	size_t s=0;
	ignore_temporairement_signal(SIGINT);
	while (count_sommet < G->n_sommets && !is_signal_blocked(SIGINT)){

		// Si à partir du sommet originel,
		// Il n'y a plus de sommets accessible,
		// On a visiter toute sa composante connexe, 
		// On cherche un nouveau sommet représentant un autre composante.
		if(is_empty(&q)){

			if(taille_composante>taille_composante_max){
				composante_max = composante_actuelle;
				taille_composante_max = taille_composante;
			}
			composante_actuelle++;

			size_t i=last_index;
			//recherche d'un nouveau sommet
			for(;i<G->n_sommets && composantes_connexes[i]!=0;i++){;}
			push(&q,&i);
			last_index++;
			taille_composante=1;

		}

		//s=0;
		pop(&q, &s);
		count_sommet++;
		taille_composante++;

		// On définit la composante connexe de l'élément visité
		composantes_connexes[s]= composante_actuelle;

		// Pour tout voisin, on va les ajouter à la file:
		// Ainsi on pourra les ajouter dans la composante connexe actuelle, ainsi que leurs voisins,etc..
		for(size_t j=0;j<G->n_arcs  && !is_signal_blocked(SIGINT);j++){
			if(G->A[j].g==s && composantes_connexes[G->A[j].d]==0){
				push(&q,&G->A[j].d);
			}
			else if(G->A[j].d==s && composantes_connexes[G->A[j].g]==0){
				push(&q,&G->A[j].g);
			}
		}

	}

	free_Queue(&q);
	
	// Réduction des sommets à ceux appartenants à la plus grande composante
	last_index = 0;
	size_t last_index_arc=0;
	for(size_t i = 0; i<=G->n_sommets && !is_signal_blocked(SIGINT);i++){

		if(composantes_connexes[i]==composante_max){
			//printf("\t CMax %i ( %lf ; %lf ) vs ", G->S[i].idbase,G->S[i].position.x,G->S[i].position.y);
			if(i!=last_index){
			composantes_connexes[i]=composantes_connexes[last_index];
			composantes_connexes[last_index]=composante_max;
			
			Arbre_Algos temp = G->S[last_index];
			G->S[last_index]=G->S[i];
			G->S[i]=temp;
			//printf(" %i ( %lf ; %lf ) \n", G->S[last_index].idbase,G->S[last_index].position.x,G->S[last_index].position.y);
			}

			for(size_t j = 0; j<G->n_arcs;j++){

				if(G->A[j].g==i){
					G->A[j].g=last_index;
				}
				else if(G->A[j].g==last_index){
					G->A[j].g=i;
				}

				if(G->A[j].d==i){
					G->A[j].d=last_index;
					
				}
				else if(G->A[j].d==last_index){
					G->A[j].d=i;
				}

				if(G->A[j].g==last_index || G->A[j].g==last_index){
					Arc a = G->A[j];
					G->A[j] = G->A[last_index_arc];
					G->A[last_index_arc] = a;
					last_index_arc++;
				}

			}
			
			last_index++;
			//i= last_index;

		}

	}

	if(is_signal_blocked(SIGINT)){
		o->f = fopen(o->fichier_sauvegarde_resultats,"a");
		if(o->f==NULL){
			fprintf(stderr,"\n Impossible de sauvegarder les données sur les composantes connexes! \n");
			return -1;
		}

		fprintf(o->f,"***** Composantes Connexes *****\n"\
		"\tNombre de composantes connexes : %lu \n"\
		"\tPopulation dans la plus grande composante : %lu \n"\
		,composante_actuelle,taille_composante_max-1);

		size_t *t= (size_t *) calloc(composante_actuelle,sizeof(size_t));
		if( t !=NULL){
			for(size_t j=0;j<G->n_sommets;j++){
				t[composantes_connexes[j]-1]++;
			}
			
			for(size_t j=0;j<composante_actuelle;j++)
				fprintf(o->f,"\t Population dans la composante %lu: %lu \n",j+1,t[j]);
			free(t);

		}
		fprintf(o->f,"*******************************\n");

		fclose(o->f);
		o->f = NULL;
	}

	free(composantes_connexes);

	int b =  is_signal_blocked(SIGINT);
	reset_signal_flag(SIGINT);
	if(b)
		return -1;

	G->n_sommets = taille_composante_max-1;
	G->n_arcs = last_index_arc;
	shrink_to_fit(G);

	return 0;
}

double diametre(Graphe *G){
	double d =0, t=0;
	for(size_t i=0; i<G->n_arcs; i++){
		t = distance(&G->S[G->A[i].g].position, &G->S[G->A[i].d].position);
		if ( t> d)
			d=t;
	}
	return d;
}

float degre_moyen(Graphe *G){

	double deg_tot = 0;


	int *id_d = (int*) calloc(G->n_sommets,sizeof(int));
	if(id_d==NULL)
		return -1;

	ignore_temporairement_signal(SIGINT);
	for(size_t i=0;i<G->n_arcs && !is_signal_blocked(SIGINT); i++){
		id_d[G->A[i].g]++;
		id_d[G->A[i].d]++;
	}

	for(size_t i=0;i<G->n_sommets && !is_signal_blocked(SIGINT); i++){
		deg_tot += id_d[i];
	}

	int b = is_signal_blocked(SIGINT);
	reset_signal_flag(SIGINT);

	if(b)
		return -1;
	
	return deg_tot/G->n_sommets;

}


/*

//non fonctionnel en l'état
void arbre_couvrant(Graphe *G,__attribute_maybe_unused__ double longueur_max){

	if(G->n_arcs!=0)
		G->n_arcs=0;

	
	
	if(G==NULL){
		fprintf(stderr,"!! Problème rencontré : Graphe NULL !!\n");
		return;
	}

	if(G->n_sommets==0){
		fprintf(stderr,"!! Problème rencontré : Graphe vide !!\n");
		return;
	}
	printf("""\t Calcul arbre couvrant, caractéristiques graphes : \n \
			   \t  n_sommets -> %lu | n_allocated : %lu \n \
			   \t  n_arcs -> %lu | n_allocated : %lu \n""", G->n_sommets, G->n_sommets_allocated, G->n_arcs, G->n_arcs_allocated);
	
	

	size_t index_u=0,index_v=1;
	double poids_min;
	double second_poids_min=FLT_MAX;
	//size_t index_u_second_min;
	size_t index_v_second_min=0;

	for(size_t i=0;i<G->n_sommets-1 ;i++){

		poids_min = second_poids_min;
		second_poids_min = FLT_MAX;

		index_v = index_v_second_min;
		
		index_v_second_min = i+2;
		
		// recherche des distances min
		for(size_t j=i+1;j<G->n_sommets;j++){
			
			double d = distance(&G->S[i].position,&G->S[j].position);
			
			if(d < second_poids_min && d>= poids_min && i != index_v){
				second_poids_min = d;
				index_second_min = j;
				
			
			if(d < poids_min){
				poids_min = d;
				index_u = i;
				index_v = j;
				
			}
			
		}
		
		index_v_second_min = i+1==index_v_second_min ? index_v : index_v_second_min;

		Arbre_Algos temp=G->S[i+1];
		G->S[i+1]= G->S[index_v];
		G->S[index_v]=temp;

		ajout_Arc_Graphe(G,index_u,i+1);

		index_u = i;

		indice_arbre_traite = i;
		nb_arbres_traites++;
		loadingBar((float) nb_arbres_traites/G->n_sommets);
	}
	loadingBar(1.0);
	printf("\033[0;0m");
	printf("\n\n");
	
}


*/