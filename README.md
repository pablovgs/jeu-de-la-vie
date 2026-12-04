# Jeu de la Vie (POO - C++)

Implémentation orientée objet en C++17 du **Jeu de la Vie** de John Conway, avec mode console (sauvegarde dans `<nom_du_fichier>_out/`) et mode graphique interactif (SFML).

## Diagrammes UML

Les diagrammes de conception sont stockés dans le dossier [`docs/`](docs/) :

- [Diagramme de classes](docs/class_diagram.mmd)
- [Diagramme d'activité](docs/activity_diagram.mmd)
- [Diagramme de séquence](docs/sequence_diagram.mmd)

## Structure du projet

```text
.
├── docs/               # Diagrammes UML (Mermaid)
├── grids/              # Grilles d'entrée et grilles de référence pour les tests
├── src/
│   ├── core/           # Cœur métier (CellState, Cell, Rule, ConwayRule, Grid, Game)
│   ├── console/        # Gestion des fichiers (FileManager) et affichage console (Console)
│   ├── gui/            # Interface graphique SFML (GUI)
│   └── tests/          # Tests unitaires (Tests)
├── main.cpp            # Point d'entrée
└── Makefile            # Compilation du jeu et des tests
```

## Architecture

- **Cœur métier (`src/core/`)** : logique du jeu découplée de l'affichage, grille stockée via `std::vector<std::vector<Cell>>`, polymorphisme sur `CellState` (`AliveState` / `DeadState`) et `Rule` (`ConwayRule`).
- **Mode Console (`src/console/`)** : chargement de la grille depuis un fichier texte, affichage dans le terminal et écriture de chaque itération dans `<nom_du_fichier>_out/iter_N.txt`. La simulation s'arrête automatiquement si la grille devient stable ou si le nombre maximal d'itérations est atteint.
- **Mode Graphique (`src/gui/`)** : affichage SFML interactif avec pause, réglage de la vitesse et avance pas-à-pas.
- **Tests unitaires (`src/tests/`)** : vérification des règles de Conway, du comptage des voisins et de l'état de la grille après `n` itérations (`block`, `blinker`, `glider`).

## Prérequis

- Compilateur C++17 (`g++`)
- Bibliothèque **SFML** :
  ```bash
  sudo apt-get install libsfml-dev
  ```

## Compilation et exécution

### Lancer le jeu
```bash
make
./gameoflife
```
Vous pouvez aussi passer directement le chemin du fichier en argument :
```bash
./gameoflife grids/glider.txt
```

### Contrôles en mode graphique (SFML)
- `Espace` : Pause / Reprendre
- `Haut` ou `+` : Accélérer la simulation
- `Bas` ou `-` : Ralentir la simulation
- `Droite` ou `N` : Avancer d'une génération manuellement
- `Échap` : Quitter

### Lancer les tests unitaires
```bash
make test
```

### Nettoyer les exécutables
```bash
make clean
```

## Format des fichiers de grille

Première ligne : `lignes colonnes`, suivie de la matrice de `0` (morte) et `1` (vivante) :

```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```
