# Jeu_De_La_Vie

# Diagramme de classe

```mermaid
classDiagram

    class Jeu{
        -grille : Grille
        -regle : Regle&
        -mode : Mode&;
        -nb_iteration : int
        
        Jeu(Grille& grille,Regle& regle,Mode& mode, int nv_nb_iteration)

        getGrille() : Grille&
        getNbiteration() : int

        setGrille(Grille nv_grille) : void
        setNbiteration(int nb_interation) : void

        void executer()
    }

    class Grille{
        -nb_lignes : int
        -nb_colonnes : int 
        -matrice : vector~vector~Cellule~~
        -torique : bool

        Grille()
        Grille(vector~vector~Cellule~~ nv_matrice)
        ~Grille()

        +getNblignes() : int
        +getNbcolonnes() : int
        +getTorique() : bool
        +getMatrice() : vector~vector~Cellule~~&
        +getCellule(int ligne, int colonne) : Cellule
        
        +setNblignes(int nv_nb_lignes) : void
        +setNbcolonnes(int nv_nb_colonnes) : void
        +setMatrice(vector~vector~Cellule~~& nv_matrice) : void
        +setEtatCellule(int ligne, int colonne, Etat* etat) : void
        +setTorique(bool nv_torique) : void

        +compterVoisinsVivants(int ligne, int colonne) : int
        +calculerSuivante(Regle& regle) : Grille
        +comparaison(Grille& autre) bool
    }

    class Cellule{
        -etat : Etat* 
        Cellule
        Cellule(Etat* nv_etat)
        ~Cellule()
        +getEtat() : Etat*
        +setEtat(Etat* nv_etat) : void
        +estVivante() : bool
        +estFixe() : bool
    }

    class Vivant {
        +estVivant() : bool
        +instance() : Vivant*
        -Vivant()
    }

    class Mort {
        +estVivant() : bool
        +instance() : Mort*
        -Mort()
    }

    class ObstacleVivant {
        +estVivant() : bool
        +instance() : ObstacleVivant*
        +estFixe() : bool
        -ObstacleVivant()
    } 

    class ObstacleMort {
        +estVivant() : bool
        +instance() : ObstacleMort*
        +estFixe() : bool
        -ObstacleMort()
    } 
    class Etat{
        <<Abstract>>
        ~Etat() virtual
        +estVivant() : bool=0
        +estFixe() : bool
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
        +setChemin(string _chemin) : void

        +lire() : string
        +ecrire(string Text) : void
        +convertirMatrice() : vector~vector~Cellule~~
    }

    class Mode{
        ~Mode()
        +afficher(const Grille& grille, int iteration) : void
        +estActif() : bool
        +terminer(Grille&, int) : void
    }

    class Console{
        -dossierSortie : string
        Console()
        Console(string nv_dossierSortie)
        Console(const Console& autre)

        +getDossier() : string
        +setDossier(string& nv_dossierSortie) : void
        +afficher(Grille& grille, int iteration) : void
    }

    class Interface{
        -delaisMs : int
        fenetre : RenderWindow
        -TAILLE_CELLULE$ : int

        Interface()
        Interface(int nv_delaisMs)
        Interface(Interface& autre)
        +getDelai() : int
        +setDelai(int nv_delaiMs) : void
        +afficher(Grille& grille, int iteration) : void
        +estActif() : bool
        +terminer(Grille& grille, int iteration) : void
    }

    class Regle{
        <<Abstract>>
        ~Regle()
        +calculerEtat(Cellule& cellule, int nbVoisins) : Etat*
    }

    class Conway{
        +calculerEtat(Cellule& cellule, int nbVoisins) : Etat*
    }


Jeu *--Grille
Jeu-->Mode
Jeu-->Regle
Mode<|--Console
Mode<|--Interface
Fichier ..> Cellule
Console ..> Fichier
Cellule-->Etat
Etat<|--Vivant
Etat<|--Mort
Etat<|--ObstacleVivant
Etat<|--ObstacleMort
Regle<|--Conway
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
    participant Mode as Mode (Console ou Interface)
    participant Jeu
    participant Regle as Regle (Conway)
 
    Utilisateur->>Main: lance ./jeu
    Main->>Utilisateur: demande mode, chemin, itérations, délai (mode 2), torique
    Utilisateur-->>Main: saisies
 
    Main->>Fichier: new Fichier(chemin, taille)
    Main->>Fichier: lire()
    Main->>Fichier: convertirMatrice()
    Fichier-->>Main: matrice de Cellule
    Main->>Grille: setMatrice(matrice)
    Main->>Grille: setTorique(torique)
 
    Main->>Mode: new Console(dossier) ou new Interface(delai)
    Main->>Jeu: new Jeu(grille, regle, mode, nbIterations)
    Main->>Jeu: executer()
 
    Jeu->>Mode: afficher(grille, 0)
 
    loop tant que iteration inférieure à nbIterations et mode actif
        Jeu->>Mode: estActif()
        Jeu->>Grille: calculerSuivante(regle)
 
        loop pour chaque cellule (ligne, colonne)
            Grille->>Cellule: estFixe()
            opt la cellule n'est pas fixe
                Grille->>Grille: compterVoisinsVivants(ligne, colonne)
                Grille->>Regle: calculerEtat(cellule, nbVoisins)
                Regle-->>Grille: Vivant ou Mort
                Grille->>Grille: setEtatCellule(ligne, colonne, etat)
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