#ifndef PARSE_FILE_H
#define PARSE_FILE_H

#include <SDL2/SDL.h>
#include <string.h>

#include "arbre.h"
#include "algos.h"
#include "signal_handler.h"



//IDBASE;TYPE EMPLACEMENT;DOMANIALITE;ARRONDISSEMENT;COMPLEMENT ADRESSE;NUMERO;LIEU / ADRESSE;IDEMPLACEMENT;LIBELLE FRANCAIS;GENRE;ESPECE;VARIETE OUCULTIVAR;CIRCONFERENCE (cm);HAUTEUR (m);STADE DE DEVELOPPEMENT;REMARQUABLE;geo_point_2d

// permet de parser le fichier csv et de sauver les données dans un fichier .data et retourne un entier indiquant si to s'est bien assé ou non
// 0 si ok
// 1 si impossible d'ouvrir le fichier
// 2 si erreur rencontrée lors de la lecture

extern size_t nb_arbres_traites;
extern size_t indice_arbre_traite;

void safe_exit(int status,Options *o,Graphe *G);

void handle_data(Options *o, Graphe *G);

void parse_csv(Options *o);

void load_data(Options *o,Graphe *G);

void save_result(Options *o,Graphe *G);

void clean_exit_on_sig(int signum,Options *o,Graphe *G);


#endif