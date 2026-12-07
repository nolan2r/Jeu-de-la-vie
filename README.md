```
    ░█████                                 ░██               ░██                          ░██           
      ░██                                  ░██               ░██                                        
      ░██   ░███████  ░██    ░██     ░████████  ░███████     ░██  ░██████      ░██    ░██ ░██ ░███████  
      ░██  ░██    ░██ ░██    ░██    ░██    ░██ ░██    ░██    ░██       ░██     ░██    ░██ ░██░██    ░██ 
░██   ░██  ░█████████ ░██    ░██    ░██    ░██ ░█████████    ░██  ░███████      ░██  ░██  ░██░█████████ 
░██   ░██  ░██        ░██   ░███    ░██   ░███ ░██           ░██ ░██   ░██       ░██░██   ░██░██
 ░██████    ░███████   ░█████░██     ░█████░██  ░███████     ░██  ░█████░██       ░███    ░██ ░███████  
```

## Présentation

Ce projet est une implémentation en C++ du **jeu de la vie** de John Conway, réalisée dans le cadre du projet de POO. Le programme lit un fichier décrivant la taille de la grille et l'état initial des cellules, puis fait évoluer la population selon les règles de Conway : une cellule morte avec exactement trois voisines vivantes devient vivante, et une cellule vivante avec deux ou trois voisines vivantes le reste, sinon elle meurt.

Deux modes de fonctionnement sont disponibles :

- **Mode console** : chaque itération est affichée et écrite dans un fichier du dossier `<nom_du_fichier_dentree>_out`.
- **Mode interface** : la grille est affichée avec SFML, et le délai entre deux itérations se règle avec les flèches haut et bas.

La simulation s'arrête lorsque le nombre d'itérations demandé est atteint ou lorsque la grille ne change plus.


**Extensions réalisées :** grille torique et cellules obstacles (`2` = obstacle mort, `3` = obstacle vivant dans le fichier d'entrée).

### Utilisation

```bash
make            # compile le projet
./jeu           # lance le programme (mode interactif)
./jeu -test     # lance les tests unitaires
make clean      # supprime build/ et l'exécutable
```
### Exemple : tester le mode interface

Le dépôt contient un fichier `test.txt` : une grille de 25x25 avec un motif de départ et des obstacles. Pour voir le jeu en action :

```bash
make
./jeu
```

Puis répondre aux questions du programme avec les valeurs suivantes :

| Question | Réponse |
|---|---|
| Mode | `2` (Mode Interface) |
| Chemin du fichier | `test.txt` |
| Nombre d'itérations | `500` |
| Délai entre 2 affichages (ms) | `150` |
| Grille torique ? | `1` (oui) |

**Ce que tu peux observer :**

- Le petit motif au centre évolue de génération en génération selon les règles de Conway.
- Les cases **rouges** sont des obstacles morts : ils ne changent jamais et ne comptent jamais comme voisins vivants.
- Les cases **grises** sont des obstacles vivants : ils ne changent jamais mais comptent comme voisins vivants, ce qui influence les cellules autour d'eux.
- Avec la **grille torique**, une cellule qui sort par un bord réapparaît du côté opposé : le motif peut donc traverser la grille et revenir, au lieu de s'arrêter au bord.
- Le titre de la fenêtre indique le numéro de l'itération en cours.
- Les flèches **↑** et **↓** permettent d'accélérer ou de ralentir la simulation.

La simulation s'arrête après 500 itérations, ou plus tôt si la grille ne change plus. La fenêtre reste ouverte jusqu'à ce que tu la fermes.

Tu peux ensuite essayer d'autres combinaisons (sans torique, plus ou moins d'itérations, ton propre fichier) pour comparer le comportement.
# Diagramme de classe

```mermaid
classDiagram

    class Jeu{
        -grille : Grille
        -regle : Regle&
        -mode : Mode&
        -nb_iteration : int

        Jeu(const Grille& nv_grille, const Regle& nv_regle, Mode& nv_mode, int nv_nb_iteration)

        +getGrille() : Grille&
        +getNbiteration() : int

        +setGrille(const Grille& nv_grille) : void
        +setNbiteration(int nv_nb_iteration) : void

        +executer() : void
    }

    class Grille{
        -nb_lignes : int
        -nb_colonnes : int
        -matrice : vector~vector~Cellule~~
        -torique : bool

        Grille()
        Grille(const vector~vector~Cellule~~& nv_matrice)
        ~Grille()

        +getNblignes() : int
        +getNbcolonnes() : int
        +getTorique() : bool
        +getMatrice() : vector~vector~Cellule~~&
        +getCellule(int ligne, int colonne) : Cellule

        +setNblignes(int nv_nb_lignes) : void
        +setNbcolonnes(int nv_nb_colonnes) : void
        +setMatrice(const vector~vector~Cellule~~& nv_matrice) : void
        +setEtatCellule(int ligne, int colonne, Etat* etat) : void
        +setTorique(bool nv_torique) : void

        +compterVoisinsVivants(int ligne, int colonne) : int
        +calculerSuivante(const Regle& regle) : Grille
        +comparaison(const Grille& autre) : bool
    }

    class Cellule{
        -etat : Etat*

        Cellule()
        Cellule(Etat* nv_etat)
        ~Cellule()

        +getEtat() : Etat*
        +setEtat(Etat* nv_etat) : void
        +estVivante() : bool
        +estFixe() : bool
    }

    class Etat{
        <<Abstract>>
        ~Etat() virtual
        +estVivant()* : bool
        +estFixe() : bool
    }

    class Vivant{
        -Vivant()
        +estVivant() : bool
        +instance()$ : Vivant*
    }

    class Mort{
        -Mort()
        +estVivant() : bool
        +instance()$ : Mort*
    }

    class ObstacleVivant{
        -ObstacleVivant()
        +estVivant() : bool
        +estFixe() : bool
        +instance()$ : ObstacleVivant*
    }

    class ObstacleMort{
        -ObstacleMort()
        +estVivant() : bool
        +estFixe() : bool
        +instance()$ : ObstacleMort*
    }

    class Fichier{
        -chemin : string
        -contenu : string
        -taille : int

        Fichier()
        Fichier(string nv_chemin, int nv_taille)
        ~Fichier()

        +getChemin() : string
        +getContenu() : string
        +getTaille() : int
        +setChemin(string nv_chemin) : void

        +lire() : string
        +ecrire(const string& nv_texte) : void
        +convertirMatrice() : vector~vector~Cellule~~
    }

    class Mode{
        <<Abstract>>
        ~Mode() virtual
        +afficher(const Grille& grille, int iteration)* : void
        +estActif() : bool
        +terminer(const Grille& grille, int iteration) : void
    }

    class Console{
        -dossierSortie : string

        Console()
        Console(const string& nv_dossierSortie)
        Console(const Console& autre)

        +getDossier() : string
        +setDossier(const string& nv_dossierSortie) : void
        +afficher(const Grille& grille, int iteration) : void
    }

    class Interface{
        -delaisMs : int
        -fenetre : sf::RenderWindow
        -TAILLE_CELLULE$ : int

        Interface()
        Interface(int nv_delaisMs)
        Interface(const Interface& autre)

        +getDelai() : int
        +setDelai(int nv_delaisMs) : void
        +afficher(const Grille& grille, int iteration) : void
        +estActif() : bool
        +terminer(const Grille& grille, int iteration) : void
    }

    class Regle{
        <<Abstract>>
        ~Regle() virtual
        +calculerEtat(const Cellule& cellule, int nbVoisins)* : Etat*
    }

    class Conway{
        +calculerEtat(const Cellule& cellule, int nbVoisins) : Etat*
    }

Jeu *-- Grille
Jeu --> Mode
Jeu --> Regle
Mode <|-- Console
Mode <|-- Interface
Fichier ..> Cellule
Console ..> Fichier
Cellule --> Etat
Etat <|-- Vivant
Etat <|-- Mort
Etat <|-- ObstacleVivant
Etat <|-- ObstacleMort
Regle <|-- Conway
Grille "1" *-- "n x m" Cellule
Mode ..> Grille
Grille ..> Regle
Regle ..> Etat
```


# Diagramme de séquence

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Main
    participant Fichier
    participant Grille
    participant Cellule
    participant Regle as Regle (Conway)
    participant Mode as Mode (Console ou Interface)
    participant Jeu

    Utilisateur->>Main: lance ./jeu
    Main->>Utilisateur: demande mode, chemin, itérations, délai (mode 2), torique
    Utilisateur-->>Main: saisies

    Main->>Fichier: new Fichier(chemin, taille)
    Main->>Fichier: lire()
    Main->>Fichier: convertirMatrice()
    Fichier-->>Main: matrice de Cellule
    Main->>Grille: new Grille()
    Main->>Grille: setMatrice(matrice)
    Main->>Grille: setTorique(torique)

    Main->>Mode: new Console(dossier) ou new Interface(delai)
    Main->>Regle: new Conway()
    Main->>Jeu: new Jeu(grille, regle, mode, nbIterations)
    Main->>Jeu: executer()

    Jeu->>Mode: afficher(grille, 0)

    loop tant que iteration inférieure à nbIterations et mode actif
        Jeu->>Mode: estActif()
        Jeu->>Grille: calculerSuivante(regle)

        Note over Grille: crée une copie de la grille, on lit l'originale et on écrit dans la copie

        loop pour chaque cellule (ligne, colonne)
            Grille->>Cellule: estFixe()
            opt la cellule n'est pas fixe
                Grille->>Grille: compterVoisinsVivants(ligne, colonne)
                Grille->>Regle: calculerEtat(cellule, nbVoisins)
                Regle-->>Grille: Vivant ou Mort
                Grille->>Grille: setEtatCellule(ligne, colonne, etat) sur la copie
            end
        end

        Grille-->>Jeu: grille suivante
        Jeu->>Grille: comparaison(grille suivante)

        alt la grille a changé
            Jeu->>Jeu: grille = grille suivante, iteration + 1
            Jeu->>Mode: afficher(grille, iteration)
        else la grille est identique
            Note over Jeu: état stable, sortie de la boucle
        end
    end

    Jeu->>Mode: terminer(grille, iteration)
    Jeu-->>Main: fin de l'exécution
    Main-->>Utilisateur: résultats (dossier _out ou fenêtre)
    Note over Main: toute exception levée est attrapée dans main, message d'erreur puis arrêt
```


# Diagramme d'activité

```mermaid
flowchart TD
    A(["Début : ./jeu"]) --> B{"Argument -test ?"}
    B -- Oui --> T1["Lancer tous les tests"]
    T1 --> T2["Afficher OK ou ECHEC pour chaque test, puis le bilan"]
    T2 --> T3{"Tous les tests réussis ?"}
    T3 -- Oui --> T4["Code retour 0"]
    T3 -- Non --> T5["Code retour 1"]
    T4 --> Z(["Fin"])
    T5 --> Z
    B -- Non --> B2{"Autre argument ?"}
    B2 -- Oui --> E0["Afficher l'usage"]
    E0 --> Z
    B2 -- Non --> C["Demander le mode, le chemin du fichier et le nombre d'itérations"]
    C --> C2{"Mode 2 Interface ?"}
    C2 -- Oui --> C3["Demander le délai entre deux affichages"]
    C2 -- Non --> C4["Demander : grille torique ?"]
    C3 --> C4
    C4 --> C5{"Saisies valides ?"}
    C5 -- Non --> E1["Afficher l'erreur de saisie"]
    E1 --> Z
    C5 -- Oui --> D["Fichier.lire() : ouvrir et lire le fichier"]
    D --> F{"Fichier valide ?"}
    F -- Non --> E2["Afficher l'erreur : fichier introuvable ou format invalide"]
    E2 --> Z
    F -- Oui --> G["Construire la Grille et les Cellules (vivantes, mortes, obstacles)"]
    G --> G2["Grille.setTorique(choix)"]
    G2 --> H{"Quel mode ?"}
    H -- "1 Console" --> I["Créer Console : dossier nom_entree_out"]
    H -- "2 Interface" --> J["Créer Interface avec le délai choisi"]
    H -- Autre --> E3["Afficher : mode inconnu"]
    E3 --> Z
    I --> K["Créer Conway et Jeu(grille, regle, mode, nbIterations)"]
    J --> K
    K --> L["Jeu.executer()"]
    L --> M["Mode.afficher(grille, 0)"]
    M --> N{"iteration inférieure à nbIterations et mode actif ?"}
    N -- Non --> S["Mode.terminer(grille, iteration)"]
    N -- Oui --> O["Grille.calculerSuivante(regle) : pour chaque cellule non fixe, compter les voisins vivants (bords ou torique) puis appliquer la règle"]
    O --> P{"Grille.comparaison : grille identique ?"}
    P -- Oui --> S
    P -- Non --> Q["Remplacer la grille par la suivante, iteration + 1"]
    Q --> R["Mode.afficher(grille, iteration)"]
    R --> N
    S --> S2["Interface : garder la fenêtre ouverte jusqu'à sa fermeture. Console : rien"]
    S2 --> Z
```
