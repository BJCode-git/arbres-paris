/**
 * \file parse_files.h
 * \brief Prise en charge des actions à executer, et gestion des données.
 * \author Brelot Julien
 * 
 * Fichier qui permet de parser les fichiers, sauver les données en binaire, 
 */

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

/**
 * \var nb_arbres_traites
 * \brief Indique le nombre d'arbres traités
 * Cette variable sert en cas d'interruption. Elle est globale pour que les algorithmes 
 * puissent y accéder et la modifier, tout comme les fonctions de gestion d'interruption.
*/
extern size_t nb_arbres_traites;
/**
 * \var indice_arbre_traite
 * \brief Indique l'indice du dernier  arbre traité
 * Cette variable sert en cas d'interruption. Elle est globale pour que les algorithmes 
 * puissent y accéder et la modifier, tout comme les fonctions de gestion d'interruption.
*/
extern size_t indice_arbre_traite;

/**
 * \fn safe_exit(int status,Options *o,Graphe *G)
 * \brief Permet de quitter le programme en libérant toutes les ressources
 * Cette fonction est appelée en cas d'interruption, on ferme si bsoin les flux et on libére la mémoire.
 * \param status statut de sortie du porgramme
 * \param *o Pointeur d'Options pour libérer les ressources associées
 * \param *G Pointeur de Graphe pour libérer les ressources associées
 * \return void.
 */
void safe_exit(int status,Options *o,Graphe *G);

/**
 * \fn handle_data(Options *o, Graphe *G)
 * \brief Fonction qui réalise les actions appropriées en fonction des options.
 * Cette fonction nécessite des pointeurs afin de pouvoir appeler les fontcions d'interruptions avec ces pointeurs en cas de problème.
 * \param *o Pointeur d'Options 
 * \param *G Pointeur de Graphe sur lequel vont travailler les algorithmes
 * \return void.
 */
void handle_data(Options *o, Graphe *G);

/**
 * \fn parse_csv(Options *o)
 * \brief Fonction qui parse le fichier de données csv
 * On procéde ligne par ligne. Si lors de la lecture d'une ligne le format ne correspond, on a un problème, 
 * on avertit alors l'utilisateur et on quitte le programme. 
 * \param argc nombre d'arguments
 * \param **argv arguments
 * \param *o Options
 * \return void.
 */
void parse_csv(Options *o);

void load_data(Options *o,Graphe *G);

void save_result(Options *o,Graphe *G);

void save_stats(Options *o,Graphe *G);

void clean_exit_on_sig(int signum,Options *o,Graphe *G);


#endif