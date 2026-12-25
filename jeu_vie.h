/*
 * Projet : Jeu de la vie 2.0
 * Simulation d'evolution d'un territoire avec environnement et animaux
 */

#ifndef JEU_VIE_H
#define JEU_VIE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Taille max du territoire
#define MAX_LIGNES 50
#define MAX_COLONNES 50
#define MAX_NOM_FICHIER 256

// Types de surface (minuscules)
#define ROCHER 'r'
#define EAU 'e'
#define ARBRE 'a'
#define HERBE 'h'
#define SABLE 's'

// Types d'animaux (majuscules)
#define ECUREUIL 'E'
#define POISSON 'P'
#define HIBOU 'H'
#define VIDE ' '

// Structure pour le territoire
typedef struct {
    char environnement[MAX_LIGNES][MAX_COLONNES];
    char animaux[MAX_LIGNES][MAX_COLONNES];
    int nb_lignes;
    int nb_colonnes;
} Territoire;

// Prototypes des fonctions
void initialiser_territoire(Territoire *t);
void afficher_territoire(Territoire *t);
void saisir_configuration(Territoire *t);
int charger_configuration(Territoire *t, char *nom_fichier);
int sauvegarder_configuration(Territoire *t, char *nom_fichier);
void calculer_etape(Territoire *t);
void evoluer_environnement(Territoire *t, Territoire *nouveau);
void evoluer_animaux(Territoire *t, Territoire *nouveau);
void copier_territoire(Territoire *dest, Territoire *src);
int compter_voisins_env(Territoire *t, int ligne, int col, char type);
int compter_voisins_animal(Territoire *t, int ligne, int col, char type);
int est_voisin_animal(Territoire *t, int ligne, int col, char type);
void afficher_menu_principal(void);
void afficher_menu_observation(void);
void vider_buffer(void);

#endif
