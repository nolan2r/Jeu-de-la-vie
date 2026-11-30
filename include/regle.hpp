#ifndef REGLE_HPP
#define REGLE_HPP

class Regle {
    public : 
    virtual Etat calculerEtat(Cellule cel, int nbVoisin)=false;
}

class Conway {
    public : 
    Etat calculerEtat(Cellule cel, int nbVoisin) override;
}