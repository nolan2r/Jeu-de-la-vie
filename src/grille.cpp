#include <vector>
#include <stdexcept>
#include "../include/grille.hpp"


Grille::Grille(){
    nb_lignes = 5;
    nb_colonnes = 5;
    matrice.assign(nb_lignes,std::vector<Cellule>(nb_colonnes));
}


Grille::Grille(int nv_nb_lignes, int nv_nb_colonnes, const std::vector<std::vector<Cellule>>& nv_matrice){
    setMatrice(nv_matrice);
}

Grille::Grille(const Grille& autre){
    this->nb_lignes = autre.getNblignes();
    this->nb_colonnes = autre.getNbcolonnes();
    this->matrice = autre.getMatrice();
}

int Grille::getNblignes() const {
    return nb_lignes;
}

int Grille::getNbcolonnes() const {
    return nb_colonnes;
}

const std::vector<std::vector<Cellule>>& Grille::getMatrice() const {
    return matrice;
}

Cellule Grille::getCellule(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= nb_lignes){
        throw std::invalid_argument("Cette ligne dépasse la taille de la grille");
    }
    else if (colonne < 0 || colonne >= nb_colonnes){
        throw std::invalid_argument("Cette colonne dépasse la taille de la grille");
    }
    return matrice[ligne][colonne];
}

void Grille::setNblignes(int nv_nb_lignes){
    if(nv_nb_lignes<=0){
        throw std::invalid_argument("Nombre de lignes invalide");
    }
    nb_lignes = nv_nb_lignes;
    matrice.resize(nb_lignes, std::vector<Cellule>(nb_colonnes));

}

void Grille::setNbcolonnes(int nv_nb_colonnes){
    if(nv_nb_colonnes<=0){
        throw std::invalid_argument("Nombre de colonnes invalide");
    }
    nb_colonnes = nv_nb_colonnes;
    for (std::vector<Cellule>& ligne : matrice) {
        ligne.resize(nb_colonnes);
    }
}

void Grille::setMatrice(const std::vector<std::vector<Cellule>>& nv_matrice) {
    if (nv_matrice.empty() || nv_matrice[0].empty()) {
        throw std::invalid_argument("Matrice vide");
    }
    for (const std::vector<Cellule>& ligne : nv_matrice) {
        if (ligne.size() != nv_matrice[0].size()) {
            throw std::invalid_argument("Lignes de tailles differentes");
        }
    }
    matrice = nv_matrice;
    nb_lignes = static_cast<int>(matrice.size());
    nb_colonnes = static_cast<int>(matrice[0].size());
}

void Grille::setEtatCellule(int ligne, int colonne, Etat* etat){
    matrice[ligne][colonne].setEtat(etat);
}

int Grille::compterVoisinsVivants(int ligne, int colonne) const{
    int compteur = 0;

    for(int decalage_i = -1; decalage_i <=1; decalage_i++){
        for(int decalage_j = -1; decalage_j <=1; decalage_j++){
            if(decalage_i==0 && decalage_j ==0){
                continue;
            }
            int i = ligne + decalage_i;
            int j = colonne + decalage_j;

            if(i<0 || i>=nb_lignes || j<0 || j>=nb_colonnes){
                continue;
            }

            if(matrice[i][j].estVivante()){
                compteur+=1;
            }
        }
    }
    return compteur;
}


Grille Grille::calculerSuivante(const Regle& regle) const {
    Grille suivante(nb_lignes, nb_colonnes, matrice);

    for (int i = 0; i < nb_lignes; i++) {
        for (int j = 0; j < nb_colonnes; j++) {
            int voisins = compterVoisinsVivants(i, j);                    
            Etat* nouvelEtat = regle.calculerEtat(matrice[i][j], voisins);
            suivante.setEtatCellule(i, j, nouvelEtat);                    
        }
    }
    return suivante;
}

bool Grille::comparaison(const Grille& autre) const {
    if (nb_lignes != autre.nb_lignes || nb_colonnes != autre.nb_colonnes) {
        return false;
    }

    for (int i = 0; i < nb_lignes; i++) {
        for (int j = 0; j < nb_colonnes; j++) {
            if (matrice[i][j].estVivante() != autre.matrice[i][j].estVivante()) {
                return false;       
        }
    }
    }
    return true;
}