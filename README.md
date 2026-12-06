# Jeu de la Vie — Projet POO (C++ / SFML)

Implémentation orientée objet en C++ du **Jeu de la Vie** de John Conway (1970), réalisée en binôme dans le cadre du projet de Programmation Orientée Objet.

Le programme propose un **mode console** (affichage terminal + export de chaque génération dans un dossier dédié) et un **mode graphique interactif** via la librairie **SFML**, avec support en bonus de la **grille torique**.

---

## Fonctionnalités

- **Règles standard de Conway** : naissance (3 voisines), survie (2 ou 3 voisines), mort par isolement (< 2) ou surpopulation (> 3).
- **Double grille (`currentGrid` / `nextGrid`)** : mise à jour simultanée de toutes les cellules et détection automatique de la stabilisation.
- **Mode Console** : exécution sur `N` itérations (ou arrêt anticipé si la grille est stable) avec sauvegarde de chaque état dans `<nom_du_fichier>_out/iter_N.txt`.
- **Mode Graphique (SFML)** : fenêtre dimensionnée dynamiquement selon la taille de la grille, pause, contrôle de la vitesse et avance pas-à-pas au clavier.
- **Extension bonus - Grille torique (`--toric`)** : les bords opposés de la grille sont reliés (haut ↔ bas, gauche ↔ droite).
- **Tests unitaires automatisés** : 8 tests vérifiant les règles, le voisinage (standard et torique), la stabilité et l'évolution de motifs classiques.

---

## Structure du projet

```text
.
├── docs/                           # Diagrammes UML (Mermaid)
│   ├── class_diagram.mmd           # Diagramme de classes
│   ├── activity_diagram.mmd        # Diagramme d'activité
│   └── sequence_diagram.mmd        # Diagramme de séquence
├── grids/                          # Grilles d'entrée et de référence pour les tests
│   ├── block.txt                   # Motif stable (2×2)
│   ├── blinker.txt                 # Oscillateur période 2 (état initial)
│   ├── blinker_iter1.txt           # Oscillateur après 1 itération
│   ├── glider.txt                  # Planeur (état initial)
│   └── glider_iter4.txt            # Planeur après 4 itérations
├── src/
│   ├── core/                       # Cœur métier (découplé de tout affichage)
│   │   ├── cell_state.hpp / .cpp   # Hiérarchie CellState (AliveState, DeadState)
│   │   ├── cell.hpp / .cpp         # Classe Cell (polymorphisme + Règle des Trois)
│   │   ├── rule.hpp                # Classe abstraite Rule (Strategy Pattern)
│   │   ├── conway_rule.hpp / .cpp  # Implémentation des règles de Conway
│   │   ├── grid.hpp / .cpp         # Grille 2D (std::vector), mode standard & torique
│   │   └── game.hpp / .cpp         # Orchestration (saisie, boucles console & SFML)
│   ├── console/                    # Entrées / sorties texte et fichiers
│   │   ├── file_manager.hpp / .cpp # Lecture/validation .txt, création _out/, sauvegarde
│   │   └── console.hpp / .cpp      # Affichage terminal + délégation sauvegarde
│   ├── gui/                        # Interface graphique SFML
│   │   └── gui.hpp / .cpp          # Rendu fenêtre et gestion clavier non-bloquante
│   └── tests/                      # Suite de tests unitaires
│       └── tests.hpp / .cpp        # Tests paramétrés (grille attendue + N itérations)
├── main.cpp                        # Point d'entrée (délègue à Game)
└── Makefile                        # Automatisation de la compilation et des tests
```

---

## Architecture POO et Conception UML

Les diagrammes de conception sont disponibles dans [`docs/`](docs/) :

- [Diagramme de classes](docs/class_diagram.mmd)
- [Diagramme d'activité](docs/activity_diagram.mmd)
- [Diagramme de séquence](docs/sequence_diagram.mmd)

### Choix de conception clés (SOLID)
- **Séparation des responsabilités** : le cœur métier (`src/core/`) ne dépend ni de la console ni de SFML. La cible `make test` compile d'ailleurs les tests sans lier SFML.
- **Polymorphisme d'héritage** :
  - `CellState` (classe abstraite) → `AliveState` / `DeadState`, avec `clone()` et destructeur virtuel pour garantir une gestion mémoire sûre dans `std::vector<std::vector<Cell>>`.
  - `Rule` (classe abstraite) → `ConwayRule`, permettant d'ajouter de nouvelles règles sans modifier `Grid`.
- **Robustesse** : vérification stricte des fichiers d'entrée (dimensions > 0, valeurs `0`/`1`, gestion par exceptions `try/catch`) et sécurisation des saisies clavier (`std::cin`).

---

## Prérequis

- Compilateur C++ (`g++` avec support `std::filesystem`)
- `make`
- Bibliothèque **SFML** :
  ```bash
  sudo apt-get update && sudo apt-get install libsfml-dev
  ```

---

## Compilation et exécution

### 1. Compiler le jeu
```bash
make
```
Compile sans aucun warning (`-Wall -Wextra`) et génère l'exécutable `./gameoflife`.

### 2. Lancer le jeu

**Lancement interactif (le programme demande le fichier et le mode) :**
```bash
./gameoflife
```

**Lancement direct avec un fichier de grille :**
```bash
./gameoflife grids/glider.txt
```

**Activer la grille torique (bonus) :**
```bash
./gameoflife grids/glider.txt --toric
```
> En mode torique, un planeur qui sort par un bord réapparaît immédiatement par le bord opposé (et retrouve sa position initiale au bout de 24 itérations sur `grids/glider.txt`).

### 3. Contrôles en mode graphique (SFML)

| Touche | Action |
| :--- | :--- |
| `Espace` | Pause / Reprendre la simulation |
| `Flèche Haut` ou `+` | Accélérer (réduire le délai, min. `0,02 s`) |
| `Flèche Bas` ou `-` | Ralentir (augmenter le délai, max. `2,0 s`) |
| `Flèche Droite` ou `N` | Avancer manuellement d'une génération |
| `Échap` | Fermer la fenêtre et quitter |

### 4. Lancer les tests unitaires
```bash
make test
```
Exécute **8 tests unitaires** (sans dépendance SFML) :
1. Transitions `ConwayRule` (naissance, survie, isolement, surpopulation)
2. Comptage des voisins en mode standard (`Grid::countAliveNeighbors`)
3. Comptage des voisins en mode torique (`Grid::countAliveNeighbors` avec bords reliés)
4. Stabilité du bloc (`grids/block.txt` après 5 itérations)
5. Oscillateur *blinker* après 1 itération (`grids/blinker.txt` → `grids/blinker_iter1.txt`)
6. Oscillateur *blinker* après 2 itérations (`grids/blinker.txt` → `grids/blinker.txt`)
7. Déplacement du planeur après 4 itérations (`grids/glider.txt` → `grids/glider_iter4.txt`)
8. Boucle complète du planeur en mode torique (`grids/glider.txt` → retour identique après 24 itérations)

### 5. Nettoyer les fichiers compilés
```bash
make clean
```

---

## Format des fichiers de grille

Première ligne : `lignes colonnes`, suivie de la matrice de `0` (cellule morte) et `1` (cellule vivante) :

```text
6 6
0 1 0 0 0 0
0 0 1 0 0 0
1 1 1 0 0 0
0 0 0 0 0 0
0 0 0 0 0 0
0 0 0 0 0 0
```

En mode console, chaque itération `i` est enregistrée au même format dans `<nom_du_fichier>_out/iter_i.txt`.

---

## Auteurs

- **Pablo Villegas-Alvarez** (`pablovgs`)
- **Amaury** (`Am0L0`)
