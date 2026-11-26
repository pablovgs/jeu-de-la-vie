
```mermaid
---
title: Jeu de la vie - diagramme de classes
---
classDiagram
    direction TB

    class Application {
        -mode
        -cheminFichier
        +executer()
    }

    class Jeu {
        -grille
        -regle
        -iteration
        -iterationMax
        +lancer()
        +iterationSuivante() bool
        +estTermine() bool
        +ajouterObservateur()
    }

    class Grille {
        -lignes
        -colonnes
        -cellules
        +compterVoisinesVivantes() int
        +calculerGenerationSuivante() bool
    }

    class Cellule {
        -etat
        +estVivante() bool
    }

    class EtatCellule {
        <<abstract>>
        +estVivante()* bool
    }
    class EtatVivant
    class EtatMort

    class Regle {
        <<abstract>>
        +etatSuivant()* EtatCellule
    }
    class RegleConway

    class IObservateur {
        <<interface>>
        +miseAJour()*
    }
    class ModeConsole
    class ModeGraphique {
        -fenetre
        -delai
    }

    class LecteurFichier {
        +lire()$ Grille
    }
    class EcrivainFichier {
        +ecrire()
    }

    class TestsUnitaires {
        +verifierGrille()$ bool
    }

    Application ..> Jeu : crée
    Application ..> LecteurFichier
    LecteurFichier ..> Grille : crée

    Jeu *-- Grille
    Jeu *-- Regle
    Jeu o-- IObservateur

    Grille *-- Cellule
    Cellule --> EtatCellule
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort

    Regle <|-- RegleConway

    IObservateur <|.. ModeConsole
    IObservateur <|.. ModeGraphique
    ModeConsole *-- EcrivainFichier

    TestsUnitaires ..> Jeu
```