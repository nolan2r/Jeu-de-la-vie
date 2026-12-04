#ifndef FICHIER_HPP
#define FICHIER_HPP

#include <iostream>
#include "grille.hpp"
#include "cellule.hpp"

class Fichier{
    private:
    std::string chemin;
    std::string contenu;
    int taille;

    public:
    //Constructeurs
    Fichier();
    Fichier(std::string nv_chemin, int nv_taille);
    ~Fichier() = default; //Destructeur

    std::string getChemin(); //Getter
    std::string getContenu();
    int getTaille();
    void setChemin(std::string nv_chemin); // Setter
    
    std::string Lire();
    void Ecrire(const std::string nv_text);
    std::vector<std::vector<Cellule>> convertirMatrice();
};
#endif