#include "jeu_vie.h"

int compter_voisins_env(Territoire *t, int ligne, int col, char type) {
    int count = 0;
    int di, dj;
    int ni, nj;

    // Parcourir les 8 voisins
    for (di = -1; di <= 1; di++) {
        for (dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) continue;  // ignorer la case elle-meme
            ni = ligne + di;
            nj = col + dj;
            // Verifier les limites
            if (ni >= 0 && ni < t->nb_lignes && nj >= 0 && nj < t->nb_colonnes) {
                if (t->environnement[ni][nj] == type) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* Compte les voisins d'un type d'animal donne */
int compter_voisins_animal(Territoire *t, int ligne, int col, char type) {
    int count = 0;
    int di, dj;
    int ni, nj;

    for (di = -1; di <= 1; di++) {
        for (dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) continue;

            ni = ligne + di;
            nj = col + dj;

            if (ni >= 0 && ni < t->nb_lignes && nj >= 0 && nj < t->nb_colonnes) {
                if (t->animaux[ni][nj] == type) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* Verifie si un type d'animal est voisin */
int est_voisin_animal(Territoire *t, int ligne, int col, char type) {
    return compter_voisins_animal(t, ligne, col, type) > 0;
}

/*
 * Fait evoluer l'environnement selon les regles suivantes :
 * - Un rocher voisin d'eau et d'arbre devient arbre
 * - Un arbre entoure de plus de 4 rochers devient rocher
 * - L'eau voisine de 2+ arbres devient herbe
 * - L'herbe voisine de 3+ eau devient eau
 * - Le sable voisin de 2+ arbres devient herbe
 */
void evoluer_environnement(Territoire *t, Territoire *nouveau) {
    int i, j;
    int nb_rochers, nb_eau, nb_arbres;
    for (i = 0; i < t->nb_lignes; i++)
    {
        for (j = 0; j < t->nb_colonnes; j++)
        {
            char actuel = t->environnement[i][j];
            char resultat = actuel;  // par defaut on garde le meme

            nb_rochers = compter_voisins_env(t, i, j, ROCHER);
            nb_eau = compter_voisins_env(t, i, j, EAU);
            nb_arbres = compter_voisins_env(t, i, j, ARBRE);

            switch (actuel) {
                case ROCHER:
                    // Rocher voisin d'eau ET d'arbre devient arbre
                    if (nb_eau >= 1 && nb_arbres >= 1) {
                        resultat = ARBRE;
                    }
                    break;

                case ARBRE:
                    // Arbre entoure de plus de 4 rochers devient rocher
                    if (nb_rochers > 4) {
                        resultat = ROCHER;
                    }
                    break;

                case EAU:
                    // Eau voisine de 2+ arbres devient herbe
                    if (nb_arbres >= 2) {
                        resultat = HERBE;
                    }
                    break;

                case HERBE:
                    // Herbe voisine de 3+ eau devient eau
                    if (nb_eau >= 3) {
                        resultat = EAU;
                    }
                    break;

                case SABLE:
                    // Sable voisin de 2+ arbres devient herbe
                    if (nb_arbres >= 2) {
                        resultat = HERBE;
                    }
                    break;
            }

            nouveau->environnement[i][j] = resultat;
        }
    }
}

/*
 * Fait evoluer les animaux selon les regles :
 *
 * ECUREUIL (E) :
 * - Vit sur herbe ou arbre
 * - Se reproduit si voisin d'un autre ecureuil et case en dessous libre sur herbe/arbre
 * - Meurt s'il est sur eau ou sable
 * - Se deplace vers le bas s'il y a de l'herbe
 *
 * POISSON (P) :
 * - Vit uniquement sur eau
 * - Se reproduit si voisin d'un autre poisson (case a droite libre sur eau)
 * - Meurt s'il n'est pas sur eau
 *
 * HIBOU (H) :
 * - Vit sur arbre ou rocher
 * - Se deplace d'une case vers le haut (wrap around si bord)
 * - Se reproduit si voisin d'un autre hibou et case libre sur arbre
 * - Mange les ecureuils voisins (l'ecureuil disparait)
 */
void evoluer_animaux(Territoire *t, Territoire *nouveau) {
    int i, j;
    int ni, nj;
    char animal;
    char env;

    // D'abord on initialise avec vide
    for (i = 0; i < t->nb_lignes; i++) {
        for (j = 0; j < t->nb_colonnes; j++) {
            nouveau->animaux[i][j] = VIDE;
        }
    }

    // Traiter chaque animal
    for (i = 0; i < t->nb_lignes; i++) {
        for (j = 0; j < t->nb_colonnes; j++) {
            animal = t->animaux[i][j];
            env = nouveau->environnement[i][j];  // utiliser le nouvel environnement

            if (animal == VIDE) continue;
            switch (animal)
            {
                case ECUREUIL:
                    // L'ecureuil meurt sur eau, rocher ou sable
                    if (env == EAU || env == ROCHER || env == SABLE) {
                        // Ecureuil meurt, on ne le met pas dans nouveau
                        break;
                    }

                    // Reproduction : si voisin d'un ecureuil et case en dessous libre
                    if (est_voisin_animal(t, i, j, ECUREUIL)) {
                        ni = i + 1;
                        if (ni < t->nb_lignes &&
                            t->animaux[ni][j] == VIDE &&
                            nouveau->animaux[ni][j] == VIDE &&
                            (nouveau->environnement[ni][j] == HERBE ||
                             nouveau->environnement[ni][j] == ARBRE))
                        {
                            nouveau->animaux[ni][j] = ECUREUIL;  // bebe ecureuil
                        }
                    }

                    // L'ecureuil reste en place (s'il n'est pas deja pris)
                    if (nouveau->animaux[i][j] == VIDE)
                    {
                        nouveau->animaux[i][j] = ECUREUIL;
                    }
                    break;

                case POISSON:
                    // Le poisson meurt s'il n'est pas sur eau
                    if (env != EAU) {
                        break;
                    }

                    // Reproduction : si voisin d'un poisson et case a droite libre sur eau
                    if (est_voisin_animal(t, i, j, POISSON)) {
                        nj = j + 1;
                        if (nj < t->nb_colonnes &&
                            t->animaux[i][nj] == VIDE &&
                            nouveau->animaux[i][nj] == VIDE &&
                            nouveau->environnement[i][nj] == EAU) {
                            nouveau->animaux[i][nj] = POISSON;
                        }
                    }

                    // Le poisson reste en place
                    if (nouveau->animaux[i][j] == VIDE) {
                        nouveau->animaux[i][j] = POISSON;
                    }
                    break;

                case HIBOU:
                    // Le hibou meurt s'il n'est pas sur arbre ou rocher
                    if (env != ARBRE && env != ROCHER) {
                        break;
                    }

                    // Le hibou mange les ecureuils voisins
                    // (on les supprime de la matrice animaux)
                    // Deja gere car les ecureuils sont traites avant

                    // Le hibou se deplace vers le haut
                    ni = i - 1;
                    if (ni < 0) {
                        // Wrap around : reapparait en bas a gauche
                        ni = t->nb_lignes - 1;
                        nj = j - 1;
                        if (nj < 0) {
                            nj = t->nb_colonnes - 1;  // si pas de colonne a gauche
                        }
                    } else {
                        nj = j;
                    }

                    // Verifier si la destination est valide
                    if (nouveau->animaux[ni][nj] == VIDE &&
                        (nouveau->environnement[ni][nj] == ARBRE ||
                         nouveau->environnement[ni][nj] == ROCHER)) {
                        nouveau->animaux[ni][nj] = HIBOU;
                    } else {
                        // Sinon reste en place
                        if (nouveau->animaux[i][j] == VIDE) {
                            nouveau->animaux[i][j] = HIBOU;
                        }
                    }

                    // Reproduction si voisin d'un hibou
                    if (est_voisin_animal(t, i, j, HIBOU)) {
                        // Chercher une case libre sur arbre
                        int di, dj;
                        for (di = -1; di <= 1 && nouveau->animaux[i][j] != HIBOU; di++) {
                            for (dj = -1; dj <= 1; dj++) {
                                if (di == 0 && dj == 0) continue;
                                int bi = i + di;
                                int bj = j + dj;
                                if (bi >= 0 && bi < t->nb_lignes &&
                                    bj >= 0 && bj < t->nb_colonnes &&
                                    nouveau->animaux[bi][bj] == VIDE &&
                                    nouveau->environnement[bi][bj] == ARBRE) {
                                    nouveau->animaux[bi][bj] = HIBOU;
                                    break;
                                }
                            }
                        }
                    }
                    break;
            }
        }
    }
}

/* Calcule une etape complete d'evolution */
void calculer_etape(Territoire *t) {
    Territoire nouveau;

    // Initialiser le nouveau territoire
    nouveau.nb_lignes = t->nb_lignes;
    nouveau.nb_colonnes = t->nb_colonnes;

    // D'abord l'environnement evolue
    evoluer_environnement(t, &nouveau);

    // Ensuite les animaux evoluent
    evoluer_animaux(t, &nouveau);

    // Copier le resultat dans le territoire original
    copier_territoire(t, &nouveau);
}
