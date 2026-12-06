#ifndef FICHIER_HPP
#define FICHIER_HPP

#include <string>
#include <vector>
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

    std::string getChemin() const; //Getters
    std::string getContenu() const;
    int getTaille() const;
    void setChemin(std::string nv_chemin); // Setter

    std::string lire();
    void ecrire(const std::string& nv_texte);
    std::vector<std::vector<Cellule>> convertirMatrice() const;
};
#endif