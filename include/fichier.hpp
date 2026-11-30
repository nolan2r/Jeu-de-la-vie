#ifndef FICHIER_HPP
#define FICHIER_HPP

#include <iostream>
#include "grille.hpp"
#include "cellule.hpp"

class Fichier{
    private:
    std::string chemin;
    std::string contenu;

    public:
    //Constructeurs
    Fichier();
    Fichier(std::string nv_chemin);
    ~Fichier(); //Destructeur

    std::string getChemin(); //Getter
    void setChemin(std::string nv_chemin); // Setter
    
    std::string Lire();
    void Ecrire(std::string nv_text);
    std::vector<std::vector<Cellule>> convertirMatrice();
};
#endif