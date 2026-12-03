#ifndef CELLULE_HPP
#define CELLULE_HPP

class Etat{
    //Abstract
    public:
        ~Etat()= default;   
        virtual bool estVivant() const =0;
};

class Vivant : public Etat {
    public:
        bool estVivant() const override;
        static Vivant* instance();
    private:
        Vivant()=default;
};

class Mort : public Etat {
    public:
        bool estVivant() const override;
        static Mort* instance();
    private : 
        Mort()=default;
};

class Cellule {
    private:
    Etat* etat;

    public:
    //Constructeurs
    Cellule();
    Cellule(Etat* nv_etat);
    ~Cellule();

   
    Etat* getEtat() const; //Getter
    void setEtat(Etat* nv_etat); //Setter

    bool estVivante();
};
#endif