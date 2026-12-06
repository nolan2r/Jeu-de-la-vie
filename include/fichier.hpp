#ifndef FICHIER_HPP
#define FICHIER_HPP

#include <iostream>
#include <vector>
#include "../include/cellule.hpp"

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

    std::string getChemin() const; //Getter
    std::string getContenu() const;
    int getTaille() const;
    void setChemin(std::string nv_chemin); // Setter
    
    std::string Lire();
    void Ecrire(const std::string nv_text);
    std::vector<std::vector<Cellule>> convertirMatrice() const;
};
#endif