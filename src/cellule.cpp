#include <iostream>
#include <string>
#include "../include/cellule.hpp"

bool Vivant::estVivant() const{return true;}
bool Mort::estVivant() const{return false;}
bool ObstacleVivant::estVivant() const{return true;}
bool ObstacleMort::estVivant() const{return false;}

bool ObstacleVivant::estFixe() const{return true;}
bool ObstacleMort::estFixe() const{return true;}

bool Etat::estFixe() const { return false; }
Vivant* Vivant::instance() {
    static Vivant unique;
    return &unique;
}

Mort* Mort::instance() {
    static Mort unique;
    return &unique;
}

ObstacleVivant* ObstacleVivant::instance() {
    static ObstacleVivant unique;
    return &unique;
}

ObstacleMort* ObstacleMort::instance() {
    static ObstacleMort unique;
    return &unique;
}

Cellule::Cellule() : etat(Mort::instance()) {}

Cellule::Cellule(Etat* nv_etat) {etat = nv_etat;}

Etat* Cellule::getEtat() const{return etat;}

void Cellule::setEtat(Etat* nv_etat){
    etat = nv_etat;
}

bool Cellule :: estVivante() const {return etat->estVivant();}
bool Cellule :: estFixe() const {return etat->estFixe();}
