#ifndef MODE_HPP
#define MODE_HPP

#include <string>
#include <SFML/Graphics.hpp>
#include "grille.hpp"

class Mode {
    public:
    virtual ~Mode() = default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
    virtual bool estActif() const { return true; }              // faux : le jeu doit s'arreter
    virtual void terminer(const Grille&, int) {}                // appele a la fin de la simulation
};

class Console : public Mode {
    private:
    std::string dossierSortie;

    public:
    Console();
    Console(const std::string& nv_dossierSortie);
    Console(const Console& autre);
    std::string getDossier() const;
    void setDossier(const std::string& nv_dossierSortie);
    void afficher(const Grille& grille, int iteration) override;
};

class Interface : public Mode {
    private:
    int delaisMs;
    sf::RenderWindow fenetre;
    // static (un veleur pour tt objet) 
    // constexpr (défini à la compilation et pas changable)
    static constexpr int TAILLE_CELLULE = 25; 

    public:
    Interface();
    Interface(int nv_delaisMs);
    Interface(const Interface& autre);
    int getDelai() const;
    void setDelai(int nv_delaisMs);
    void afficher(const Grille& grille, int iteration) override;
    bool estActif() const override;
    void terminer(const Grille& grille, int iteration) override;
};

#endif