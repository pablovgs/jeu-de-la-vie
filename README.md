# Jeu de la Vie (POO - C++)

Implémentation orientée objet en C++ du **Jeu de la Vie** de John Conway, avec mode console (sauvegarde dans `<nom_du_fichier>_out/`) et mode graphique (SFML).

## Diagrammes UML

Les diagrammes de conception sont stockés dans le dossier [`docs/`](docs/) :

- [Diagramme de classes](docs/class_diagram.mmd)
- [Diagramme d'activité](docs/activity_diagram.mmd)
- Diagramme de séquence *(en cours — `docs/sequence_diagram.mmd`)*

## Architecture prévue

- **Cœur métier (`Game`, `Grid`, `Cell`, `CellState`, `Rule`)** : logique du jeu découplée de l'affichage, grille stockée via `std::vector<std::vector<Cell>>`, polymorphisme sur `CellState` (`AliveState` / `DeadState`) et `Rule` (`ConwayRule`).
- **Mode Console (`Console`, `FileManager`)** : chargement de la grille depuis un fichier texte, affichage en console et écriture de chaque itération dans `<nom_du_fichier>_out/`.
- **Mode Graphique (`GUI`)** : affichage SFML interactif avec pause, réglage de la vitesse et avance pas-à-pas.
- **Tests unitaires (`Tests`)** : vérification automatique de l'état de la grille après `n` itérations.
