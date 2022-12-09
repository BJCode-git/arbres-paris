#ifndef PARSE_CMD_H
#define PARSE_CMD_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <getopt.h>
#include <math.h>
//#include <time.h> 

typedef enum bool{
	false = 0,
	true
}bool;

typedef enum Actions{
	action_indefinie,
	generer_fichier_binaire, // g
	trouve_poids_min, //t
	genere_et_trouve //b
} Actions;

typedef struct Point{
	double x;
	double y;
}Point;

 
typedef struct Options{

	Actions action;
	int n_limite;
	
	char *base_de_donnees; // -i
	char *fichier_binaire_sauvegarde; // -o 
	char *fichier_sauvegarde_resultats; // -t
	char dynamically_allocated;
	bool afficher_statistiques; // -s

	char *genre; // -g
	float distance_limite;// -l
	unsigned char hauteur_limite;//-h
	Point p_limite_1,p_limite_2;// -f

}Options;
// i:o:t:g:l:h:f:
void init_Options(Options *o);
void print_options(Options *o);

void split_string(char **tab, char *s, char c);

void print_help(void); //--h ou -help
void parse_cmd(int argc, char **argv,Options *o);

void free_Options(Options *o);
//void parse_cmd_bis(int argc, char **argv,Options *o);


#endif