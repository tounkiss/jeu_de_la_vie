/*
 * Jeu de la vie 2.0 - Programme principal
 * Gestion du menu et de l'interface utilisateur
 */

#include "jeu_vie.h"

int main(void) {
    Territoire territoire;
    int choix;
    int config_chargee = 0;
    char nom_fichier[MAX_NOM_FICHIER];
    int etape_cible;
    int i;

   /// printf("\n========================================\n");
    printf("     JEU DE LA VIE 2.0\n");
    printf("     Simulation de territoire\n");
    printf("========================================\n\n");

    initialiser_territoire(&territoire);

    do {
        afficher_menu_principal();
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            vider_buffer();
            printf("\nErreur : entrez un nombre valide.\n");
            continue;
        }
        vider_buffer();

        switch(choix) {
            case 1:
                // Saisie manuelle
                saisir_configuration(&territoire);
                config_chargee = 1;
                printf("\nConfiguration creee avec succes !\n");
                break;
            case 2:
                // Affichage territoire
                afficher_territoire(&territoire);
                break;

            case 3:
                // Charger depuis fichier
                printf("\nNom du fichier a charger : ");
                if (fgets(nom_fichier, MAX_NOM_FICHIER, stdin) != NULL) {
                    // Enlever le \n
                    nom_fichier[strcspn(nom_fichier, "\n")] = '\0';

                    if (charger_configuration(&territoire, nom_fichier) == 0)
                    {
                        config_chargee = 1;
                        printf("Configuration chargee depuis %s\n", nom_fichier);
                    } else {
                        printf("Erreur lors du chargement.\n");
                    }
                }
                break;

            case 4:
                // Sauvegarder
                if (!config_chargee) {
                    printf("\nAucune configuration a sauvegarder.\n");
                    break;
                }
                printf("\nNom du fichier de sauvegarde : ");
                if (fgets(nom_fichier, MAX_NOM_FICHIER, stdin) != NULL) {
                    nom_fichier[strcspn(nom_fichier, "\n")] = '\0';

                    if (sauvegarder_configuration(&territoire, nom_fichier) == 0) {
                        printf("Configuration sauvegardee dans %s\n", nom_fichier);
                    } else {
                        printf("Erreur lors de la sauvegarde.\n");
                    }
                }
                break;

            case 5:
                // Afficher etat actuel
                if (!config_chargee) {
                    printf("\nAucune configuration chargee.\n");
                    break;
                }
                printf("\n--- Etat actuel du territoire ---\n");
                afficher_territoire(&territoire);
                break;

            case 6:
                // Observer etape par etape
                if (!config_chargee) {
                    printf("\nAucune configuration chargee.\n");
                    break;
                }
                printf("\n--- Mode observation etape par etape ---\n");
                printf("Appuyez sur Entree pour passer a l'etape suivante (q pour quitter)\n\n");

                i = 0;
                while (1) {
                    printf("=== ETAPE %d ===\n", i);
                    afficher_territoire(&territoire);

                    printf("\n[Entree = etape suivante, q = quitter] ");
                    int c = getchar();
                    if (c == 'q' || c == 'Q') {
                        vider_buffer();
                        break;
                    }
                    if (c != '\n') {
                        vider_buffer();
                    }

                    calculer_etape(&territoire);
                    i++;
                }
                break;

            case 7:
                // Aller directement a une etape
                if (!config_chargee) {
                    printf("\nAucune configuration chargee.\n");
                    break;
                }
                printf("\nNumero de l'etape cible : ");
                if (scanf("%d", &etape_cible) != 1 || etape_cible < 0) {
                    vider_buffer();
                    printf("Numero d'etape invalide.\n");
                    break;
                }
                vider_buffer();

                printf("\nCalcul en cours...\n");
                for (i = 0; i < etape_cible; i++) {
                    calculer_etape(&territoire);
                }

                printf("\n=== ETAPE %d ===\n", etape_cible);
                afficher_territoire(&territoire);
                break;

            case 0:
                printf("\nAu revoir !\n\n");
                break;

            default:
                printf("\nChoix invalide, reessayez.\n");
        }

    } while (choix != 0);

    return 0;
}

/* Affiche le menu principal */
void afficher_menu_principal(void) {
    printf("\n-------- MENU --------\n");
    printf("1. Saisir une nouvelle configuration\n");
    printf("2. Afficher territoire\n");
    printf("3. Charger une configuration depuis un fichier\n");
    printf("4. Sauvegarder la configuration actuelle\n");
    printf("5. Afficher l'etat actuel\n");
    printf("6. Observer l'evolution etape par etape\n");
    printf("7. Aller directement a une etape donnee\n");
    printf("0. Quitter\n");
    printf("----------------------\n");
}

/* Vide le buffer d'entree */
void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
