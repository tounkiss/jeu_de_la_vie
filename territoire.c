/*
 * Jeu de la vie 2.0 - Gestion du territoire
 * Fonctions pour initialiser, afficher, saisir et charger/sauvegarder
 */

#include "jeu_vie.h"

/* Initialise le territoire avec des valeurs par defaut */
void initialiser_territoire(Territoire *t) {
    int i, j;

    t->nb_lignes = 0;
    t->nb_colonnes = 0;

    // Mettre tout a zero
    for (i = 0; i < MAX_LIGNES; i++) {
        for (j = 0; j < MAX_COLONNES; j++) {
            t->environnement[i][j] = HERBE;  // herbe par defaut
            t->animaux[i][j] = VIDE;
        }
    }
}

/* Affiche le territoire (environnement + animaux combines) */
void afficher_territoire(Territoire *t) {
    int i, j;

    if (t->nb_lignes == 0 || t->nb_colonnes == 0) {
        printf("Territoire vide.\n");
        return;
    }

    for (i = 0; i < t->nb_lignes; i++) {
        for (j = 0; j < t->nb_colonnes; j++) {
            // Afficher la lettre de l'environnement
            printf("%c", t->environnement[i][j]);

            // Afficher l'animal s'il y en a un
            if (t->animaux[i][j] != VIDE) {
                printf("%c", t->animaux[i][j]);
            }

            // Tabulation pour separer les cases
            printf("\t");
        }
        printf("\n");
    }
}

/* Permet a l'utilisateur de saisir une configuration */
void saisir_configuration(Territoire *t) {
    int lignes, colonnes;
    int i, j;
    char c;

    printf("\n--- Saisie de la configuration ---\n");

    // Demander les dimensions
    do {
        printf("Nombre de lignes (1-%d) : ", MAX_LIGNES);
        if (scanf("%d", &lignes) != 1) {
            vider_buffer();
            lignes = 0;
        }
    } while (lignes < 1 || lignes > MAX_LIGNES);

    do {
        printf("Nombre de colonnes (1-%d) : ", MAX_COLONNES);
        if (scanf("%d", &colonnes) != 1) {
            vider_buffer();
            colonnes = 0;
        }
    } while (colonnes < 1 || colonnes > MAX_COLONNES);

    vider_buffer();

    t->nb_lignes = lignes;
    t->nb_colonnes = colonnes;

    // Initialiser avec des valeurs par defaut
    for (i = 0; i < lignes; i++) {
        for (j = 0; j < colonnes; j++) {
            t->environnement[i][j] = HERBE;
            t->animaux[i][j] = VIDE;
        }
    }

    printf("\n--- Types de surface ---\n");
    printf("r = rocher, e = eau, a = arbre, h = herbe, s = sable\n");
    printf("(Entrez les lettres sans espace pour chaque ligne)\n\n");

    // Saisie de l'environnement
    for (i = 0; i < lignes; i++) {
        printf("Ligne %d (%d caracteres) : ", i + 1, colonnes);

        for (j = 0; j < colonnes; j++) {
            c = getchar();
            if (c == '\n') {
                // Pas assez de caracteres, remplir avec herbe
                for (; j < colonnes; j++) {
                    t->environnement[i][j] = HERBE;
                }
                break;
            }
            // Verifier que c'est un type valide
            if (c == ROCHER || c == EAU || c == ARBRE || c == HERBE || c == SABLE) {
                t->environnement[i][j] = c;
            } else {
                t->environnement[i][j] = HERBE;  // defaut si invalide
            }
        }
        // Vider le reste de la ligne si necessaire
        if (c != '\n') {
            vider_buffer();
        }
    }

    printf("\n--- Types d'animaux ---\n");
    printf("E = ecureuil, P = poisson, H = hibou, espace ou . = vide\n");
    printf("(Entrez les lettres sans espace pour chaque ligne)\n\n");

    // Saisie des animaux
    for (i = 0; i < lignes; i++) {
        printf("Ligne %d (%d caracteres) : ", i + 1, colonnes);

        for (j = 0; j < colonnes; j++) {
            c = getchar();
            if (c == '\n') {
                // Pas assez de caracteres, laisser vide
                for (; j < colonnes; j++) {
                    t->animaux[i][j] = VIDE;
                }
                break;
            }
            // Verifier que c'est un animal valide
            if (c == ECUREUIL || c == POISSON || c == HIBOU) {
                t->animaux[i][j] = c;
            } else {
                t->animaux[i][j] = VIDE;
            }
        }
        if (c != '\n') {
            vider_buffer();
        }
    }
}

/* Charge une configuration depuis un fichier */
int charger_configuration(Territoire *t, char *nom_fichier)
{
    FILE *fichier;
    int lignes, colonnes;
    int i, j;
    char ligne[MAX_COLONNES + 10];
    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL)
    {
        printf("Impossible d'ouvrir le fichier %s\n", nom_fichier);
        return -1;
    }

    // Lire les dimensions
    if (fscanf(fichier, "%d %d\n", &lignes, &colonnes) != 2)
    {
        printf("Format de fichier invalide.\n");
        fclose(fichier);
        return -1;
    }
    if (lignes < 1 || lignes > MAX_LIGNES || colonnes < 1 || colonnes > MAX_COLONNES) {
        printf("Dimensions invalides dans le fichier.\n");
        fclose(fichier);
        return -1;
    }
    t->nb_lignes = lignes;
    t->nb_colonnes = colonnes;

    // Lire l'environnement
    for (i = 0; i < lignes; i++)
    {
        if (fgets(ligne, sizeof(ligne), fichier) == NULL)
        {
            printf("Erreur de lecture environnement ligne %d.\n", i + 1);
            fclose(fichier);
            return -1;
        }
        for (j = 0; j < colonnes && ligne[j] != '\0' && ligne[j] != '\n'; j++)
        {
            t->environnement[i][j] = ligne[j];
        }
        // Remplir le reste avec herbe si necessaire
        for (; j < colonnes; j++)
        {
            t->environnement[i][j] = HERBE;
        }
    }

    // Lire les animaux
    for (i = 0; i < lignes; i++)
    {
        if (fgets(ligne, sizeof(ligne), fichier) == NULL)
        {
            // Pas d'animaux definis, laisser vide
            for (j = 0; j < colonnes; j++)
            {
                t->animaux[i][j] = VIDE;
            }
            continue;
        }
        for (j = 0; j < colonnes && ligne[j] != '\0' && ligne[j] != '\n'; j++) {
            if (ligne[j] == '.' || ligne[j] == ' ')
            {
                t->animaux[i][j] = VIDE;
            }
            else
            {
                t->animaux[i][j] = ligne[j];
            }
        }
        for (; j < colonnes; j++) {
            t->animaux[i][j] = VIDE;
        }
    }

    fclose(fichier);
    return 0;
}

/* Sauvegarde la configuration dans un fichier */
int sauvegarder_configuration(Territoire *t, char *nom_fichier) {
    FILE *fichier;
    int i, j;
    fichier = fopen(nom_fichier, "w");
    if (fichier == NULL)
    {
        printf("Impossible de creer le fichier %s\n", nom_fichier);
        return -1;
    }

    // Ecrire les dimensions
    fprintf(fichier, "%d %d\n", t->nb_lignes, t->nb_colonnes);

    // Ecrire l'environnement
    for (i = 0; i < t->nb_lignes; i++) {
        for (j = 0; j < t->nb_colonnes; j++) {
            fprintf(fichier, "%c", t->environnement[i][j]);
        }
        fprintf(fichier, "\n");
    }

    // Ecrire les animaux (. pour vide)
    for (i = 0; i < t->nb_lignes; i++)
    {
        for (j = 0; j < t->nb_colonnes; j++) {
            if (t->animaux[i][j] == VIDE) {
                fprintf(fichier, ".");
            } else {
                fprintf(fichier, "%c", t->animaux[i][j]);
            }
        }
        fprintf(fichier, "\n");
    }

    fclose(fichier);
    return 0;
}

/* Copie un territoire dans un autre */
void copier_territoire(Territoire *dest, Territoire *src) {
    int i, j;

    dest->nb_lignes = src->nb_lignes;
    dest->nb_colonnes = src->nb_colonnes;

    for (i = 0; i < src->nb_lignes; i++) {
        for (j = 0; j < src->nb_colonnes; j++) {
            dest->environnement[i][j] = src->environnement[i][j];
            dest->animaux[i][j] = src->animaux[i][j];
        }
    }
}
