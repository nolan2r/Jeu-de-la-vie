#include "jeu.hpp"
#include "grille.hpp"
#include "mode.hpp"
#include "regle.hpp"

Jeu::Jeu(){
    grille = nullptr;
    regle = nullptr;
    mode = nullptr;
    nb_iteration = 0;
}

Jeu::Jeu(Grille* nv_grille, Regle* nv_regle, Mode *nv_mode, int nv_nb_iteration){
    setGrille(nv_grille);
    Regle::setRegle(nv_regle);
    Mode::setMode(nv_mode);
    setNbiteration(nv_nb_iteration);
}


Jeu::Jeu(const Jeu& autre){
    this->grille = getGrille();
    this->regle = Regle::getRegle();
    this->nv_mode = Mode::getMode();
    this->nv_nb_iteration = getNbiteration();
}

Jeu::~Jeu(){
    delete grille;
    delete regle;
    delete mode;
}


const Grille& Jeu::getGrille() const {
    return *grille;
}

const int Jeu::getNbiteration() const {
    return nb_iteration;
}

        
void Jeu::setGrille(Grille* nv_grille){
    grille = nv_grille;
}

void Jeu:: setNbiteration(int nv_nb_iteration){
    nb_iteration = nv_nb_iteration;
}

void Jeu::debut(){}

void Jeu::milieu(){}

void Jeu::fin(){}
