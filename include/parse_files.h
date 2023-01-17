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
#include <errno.h>  

#include "arbre.h"
#include "algos.h"
#include "signal_handler.h"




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

//IDBASE;TYPE EMPLACEMENT;DOMANIALITE;ARRONDISSEMENT;COMPLEMENT ADRESSE;NUMERO;LIEU / ADRESSE;IDEMPLACEMENT;LIBELLE FRANCAIS;GENRE;ESPECE;VARIETE OUCULTIVAR;CIRCONFERENCE (cm);HAUTEUR (m);STADE DE DEVELOPPEMENT;REMARQUABLE;geo_point_2d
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

/**
 * \fn load_data(Options *o,Graphe *G)
 * \brief Fonction qui charge les données depuis un fichier binaire dans le graphe G
 * On procéde ligne par ligne. Si lors de la lecture d'une ligne le format ne correspond, on a un problème, 
 * on avertit alors l'utilisateur et on quitte le programme. 
 * \param *o Pointeur d'options
 * \param *G Pointeur de Graphe
 * \return void.
 */
void load_data(Options *o,Graphe *G);

/**
 * \fn save_result(Options *o,Graphe *G)
 * \brief Fonction qui sauvegarde les caractéristiques du graphe G dans le fichier spécifié dans les options
 * \param *o Pointeur d'options
 * \param *G Pointeur de Graphe
 * \return void.
 */
void save_result(Options *o,Graphe *G);

/**
 * \fn save_result(Options *o,Graphe *G)
 * \brief Fonction qui sauvegarde des statistiques du graphe G dans le fichier spécifié dans les options
 * \param *o Pointeur d'options
 * \param *G Pointeur de Graphe
 * \return void.
 */
void save_stats(Options *o,Graphe *G);

/**
 * \fn save_result(Options *o,Graphe *G)
 * \brief Fonction définit par défaut pour gérer les interruptions (SIGINT uniquement)
 * Cette fonction afficher quelques messages à l'utilisateur afin de le prévenir de l'interruption 
 * et fait appel à safe_exit
 * \param *o Pointeur d'options
 * \param *G Pointeur de Graphe
 * \return void.
 */
void clean_exit_on_sig(int signum,Options *o,Graphe *G);


#endif