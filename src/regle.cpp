#include "../include/regle.hpp"

Etat* Conway ::calculerEtat(Cellule* cel, int nbVoisin) const {
    if (cel->estVivante()==false){
        if (nbVoisin == 3){
            return Vivant::instance();
        }
        else{
            return Mort::instance();
        }
    }
    else{
        if (nbVoisin <= 3 && nbVoisin > 1){
            return Vivant::instance();
        }
        else{
            return Mort::instance();
        }
    }
} 