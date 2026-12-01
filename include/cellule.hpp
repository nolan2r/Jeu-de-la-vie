#ifndef CELLULE_HPP
#define CELLULE_HPP

class Etat{
    //Abstract
    public:
    virtual bool estVivant()=0;
};

class Vivant : public Etat {
    public:
    bool estVivant();
    Vivant* instance();
};

class Mort : public Etat {
    public:
    bool estVivant();
    Mort* instance();
};

class Cellule {
    private:
    Etat* etat;

    public:
    //Constructeurs
    Cellule();
    Cellule(Etat* nv_etat);
    ~Cellule();

   
    Etat getEtat(); //Getter
    void setEtat(Etat* nv_etat); //Setter

    bool estVivante();
};
#endif