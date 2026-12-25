# Jeu de la vie 2.0 – Simulation d'un territoire

Simulation en **C**, inspirée du jeu de la vie : un territoire en forme de grille évolue étape par étape. Chaque case contient un **type de terrain** et éventuellement un **animal**, et les deux changent selon des règles de voisinage.

Projet de programmation en C – UPSSITECH, 2025/2026.

## Fonctionnalités

- Créer un territoire à la main ou le **charger depuis un fichier** texte
- **Sauvegarder** la configuration actuelle dans un fichier
- **Observer l'évolution étape par étape** (touche Entrée) ou **aller directement** à une étape donnée
- Territoire jusqu'à 50 × 50 cases

## Notions de C mises en œuvre

- Tableaux à deux dimensions et structures (`struct Territoire`)
- Calcul d'une nouvelle génération à partir d'une **copie** de la grille, pour que toutes les cases évoluent en même temps
- Comptage des voisins (8 cases autour) avec gestion des bords
- Lecture et écriture de fichiers, menus interactifs, contrôle des saisies
- Code découpé en modules (`main.c`, `territoire.c`, `evolution.c`) et compilé avec un **Makefile**

## Les règles

À chaque étape, le terrain évolue d'abord, puis les animaux s'adaptent au nouveau terrain.

**Terrains** (lettres minuscules)

| Terrain | Devient… | Si… |
|---|---|---|
| Rocher `r` | Arbre | il a de l'eau ET un arbre parmi ses voisins |
| Arbre `a` | Rocher | il a plus de 4 rochers voisins |
| Eau `e` | Herbe | elle a au moins 2 arbres voisins |
| Herbe `h` | Eau | elle a au moins 3 cases d'eau voisines |
| Sable `s` | Herbe | il a au moins 2 arbres voisins |

**Animaux** (lettres majuscules)

| Animal | Habitat | Reproduction | Autre règle |
|---|---|---|---|
| Écureuil `E` | herbe ou arbre (meurt ailleurs) | si un autre écureuil est voisin, un petit naît en dessous | — |
| Poisson `P` | eau uniquement (meurt ailleurs) | si un autre poisson est voisin, un petit naît à droite | — |
| Hibou `H` | arbre ou rocher | si un autre hibou est voisin, un petit naît sur un arbre libre | monte d'une case à chaque étape (et repasse en bas de la grille quand il atteint le haut), mange les écureuils voisins |

## Compilation et exécution

```bash
make
./jeu_vie
```

Sans `make` :

```bash
gcc -Wall -o jeu_vie main.c territoire.c evolution.c
./jeu_vie
```

Dans le menu, choisis `3` puis tape `config_initiale.txt` pour charger l'exemple fourni.

## Format du fichier de configuration

```
4 4        <- nombre de lignes et de colonnes
ahse       <- terrain, une ligne par ligne de la grille
hraa
rhhh
ehss
PHPP       <- animaux ('.' = case vide)
EEPP
HHPE
.E.P
```

## Exemple d'exécution

Chaque case affiche le terrain suivi de l'animal (`hE` = un écureuil sur de l'herbe).

```
--- Etat actuel du territoire ---
aP   hH   sP   eP
hE   rE   aP   aP
rH   hH   hP   hE
e    hE   s    sP

=== ETAPE 2 ===
a    h    h    h
hE   r    a    a
rH   h    h    hE
e    hE   s    s
```

Les poissons qui ne sont pas dans l'eau et les animaux mal placés disparaissent dès la première étape. Le terrain se transforme ensuite petit à petit.

## Autrice

Aissata Tounkara – élève ingénieure en Systèmes Robotiques et Interactifs à l'UPSSITECH
