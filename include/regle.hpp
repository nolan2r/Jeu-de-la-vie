#ifndef REGLE_HPP
#define REGLE_HPP

#include "cellule.hpp"

class Regle {
public:
    virtual ~Regle() = default;
    virtual Etat* calculerEtat(const Cellule& cellule, int nbVoisins) const = 0;
};

class Conway : public Regle {
public:
    Etat* calculerEtat(const Cellule& cellule, int nbVoisins) const override;
};

#endif