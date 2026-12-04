#include <vector>

#include "grille.hpp"
#include "regle.hpp"


Grille::Grille(){
    nb_lignes = 5;
    nb_colonnes = 5;
}


Grille::Grille(int nv_nb_lignes, int nv_nb_colonnes, std::vector<std::vector<Cellule*>> nv_matrice){
    nb_lignes = nv_nb_lignes;
    nb_colonnes = nv_nb_colonnes;
    matrice = nv_matrice;
}

Grille::Grille(const Grille& autre){
    this->nb_lignes = autre.getNblignes();
    this->nb_colonnes = autre.getNbcolonnes();
    this->matrice = autre.getMatrice();
}

int Grille::getNblignes(){
    return nb_lignes;
}

int getNbcolonnes(){
    return nb_colonnes;
}

std::vector<std::vector<Cellule>>& Grille::getMatrice() const {
    return matrice;
}

Cellule getCellule(int ligne, int colonne){
    return matrice[ligne][colonne];
}

void setNblignes(int nv_nb_lignes){
    if(nv_nb_ligne<=0){
        nv_nb_lignes=5}
    nb_lignes = nv_nb_lignes;
}

void setNbcolonnes(int nv_nb_colonnes){
    if(nv_nb_colonnes<=0){
        nv_nb_colonnes=5;
    }
    nb_colonnes = nv_nb_colonnes;
}

void setMatrice(std::vector<std::vector<Cellule>>& nv_matrice){
    if (nv_matrice.empty() || nv_matrice[0].empty()) {
        throw std::invalid_argument("Matrice vide");
    }
    matrice = nv_matrice;
}
void setEtatCellule(int nv_ligne, int nv_colonne, Etat* nv_etat);

int compterVoisinsVivants(int ligne, int colonne);
Grille calculerSuivante(Regle regle);
bool Comparaison(Grille autre);
