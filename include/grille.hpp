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
    Grille(int nv_nb_lignes, int nv_nb_colonnes, const std::vector<std::vector<Cellule>>& nv_matrice);
    Grille(const Grille& autre);
    ~Grille()=default; //Destructeur

    //Getters
    int getNblignes() const;
    int getNbcolonnes() const;
    const std::vector<std::vector<Cellule>>& getMatrice() const;
    Cellule getCellule( int ligne, int colonne) const;

    //Setters
    void setNblignes(int nv_nb_lignes);
    void setNbcolonnes(int nv_nb_colonnes);
    void setMatrice(const std::vector<std::vector<Cellule>>& nv_matrice);
    void setEtatCellule(int ligne, int colonne, Etat* etat);

    int compterVoisinsVivants(int ligne, int colonne) const;
    Grille calculerSuivante(const Regle& regle) const;
    bool Comparaison(const Grille& autre) const;
};
#endif