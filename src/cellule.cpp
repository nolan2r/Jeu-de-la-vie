#include <iostream>
#include <string>
#include "../include/cellule.hpp"

bool Vivant::estVivant() const{return true;}
bool Mort::estVivant() const{return false;}

Vivant* Vivant::instance() {
    static Vivant unique;
    return &unique;
}

Mort* Mort::instance() {
    static Mort unique;
    return &unique;
}

Cellule::Cellule() : etat(Mort::instance()) {}

Cellule::Cellule(Etat* nv_etat) {Etat* etat = nv_etat;}


Cellule::~Cellule(){}

Etat* Cellule::getEtat() const{return etat;}

void Cellule::setEtat(Etat* nv_etat){
    etat = nv_etat;
}

bool Cellule :: estVivante() const {return etat->estVivant();}
bool Cellule::estVivant(){}
