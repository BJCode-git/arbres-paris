#include "../include/liste_mot.h"

liste_mot DICO_GENRE = {.next=NULL};
liste_mot DICO_LIBELLE = {.next=NULL};
void printliste(liste_mot *l){
    if(l==NULL)
        return;
    element_liste *ptr= l->next;
    
    printf(" Affichage liste : \n");
    while(ptr !=NULL){
        printf("\t %s \n ", ptr->mot);
        ptr = ptr ->next;
    }
}

char* ajout_mot(liste_mot *l, char *s){

		if(l==NULL || s==NULL)
		return NULL;
	
	element_liste **ptr=&l->next;
	
	element_liste *new= (element_liste *) malloc(sizeof(element_liste));
	new->next=NULL;
	new->mot =malloc(strlen(s)+1);
	strcpy(new->mot,s);
	
	if(*ptr==NULL){
	    l->next=new;
	    return new->mot;
	}

	while((*ptr)->next!=NULL){

		int cmp=strcmp(s,(*ptr)->mot);
		if(cmp<0){
		    new->next=(*ptr);
		    (*ptr)=new;
			return new->mot;
		}
		else if (cmp==0)
			return (*ptr)->mot;

		ptr = &((*ptr)->next);

	}

    (*ptr)->next=new;	
	return new->mot;

}

void free_element(element_liste *e){
	if(e==NULL){
		return;
	}
	free_element(e->next);
	free(e->mot);
	free(e);
}

void free_liste(liste_mot *l){
	if(l==NULL)
		return;
	free_element(l->next);
	l->next=NULL;
}


void free_dicos(){
	free_liste(&DICO_GENRE);
	free_liste(&DICO_LIBELLE);
}