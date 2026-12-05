#ifndef REGLE_HPP
#define REGLE_HPP
#include "cellule.hpp"

class Regle {
    public : 
    virtual ~Regle() = default;
    virtual Etat* calculerEtat(Cellule* cel, int nbVoisin) const =0;
};

class Conway : public Regle{
    public : 
    Etat* calculerEtat(Cellule* cel, int nbVoisin) const override;
};

#endif