#include "../include/regle.hpp"

Etat* Conway::calculerEtat(const Cellule& cellule, int nbVoisins) const {
    if (cellule.estVivante()) {
        if (nbVoisins == 2 || nbVoisins == 3) {
            return Vivant::instance();  
        }
        return Mort::instance();         
    }

    if (nbVoisins == 3) {
        return Vivant::instance();       
    }
    return Mort::instance();
}