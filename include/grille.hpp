#ifndef GRILLE_HPP
#define GRILLE_HPP
#include <vector>

#include "cellule.hpp"
#include "regle.hpp"

class Grille{
    private:
    int nb_lignes;
    int nb_colonnes;
    std::vector<std::vector<Cellule>> matrice;

    public :
    //Constructeurs
    Grille();
    Grille(int nv_nb_lignes, int nv_nb_colonnes, std::vector<std::vector<Cellule*>> nv_matrice);
    Grille(const Grille& autre);
    ~Grille()=default; //Destructeur

    //Getters
    int getNblignes();
    int getNbcolonnes();
    std::vector<std::vector<Cellule>>& getMatrice();
    Cellule getCellule( int ligne, int colonne);

    //Setters
    void setNblignes(int nv_nb_lignes);
    void setNbcolonnes(int nv_nb_colonnes);
    void setMatrice(std::vector<std::vector<Cellule>>& nv_matrice);
    void setEtatCellule(int nv_ligne, int nv_colonne, Etat* nv_etat);

    int compterVoisinsVivants(int ligne, int colonne);
    Grille calculerSuivante(Regle regle);
    bool Comparaison(Grille autre);
};
#endif