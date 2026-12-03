#include <iostream>
#include <string>
#include "include/cellule.hpp"

Cellule :: Cellule() {}

Cellule :: Cellule(Etat* nv_etat) {
    Etat* etat = nv_etat;
}

Cellule :: ~Cellule(){}

Etat* Cellule::getEtat() const{
    return etat;
}

void Cellule::setEtat(Etat* nv_etat){
    etat = nv_etat;
}

bool estVivant(){}