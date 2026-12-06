#ifndef CELLULE_HPP
#define CELLULE_HPP

class Etat{
    //Abstract
    public:
        virtual ~Etat()= default;   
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
    explicit Cellule(Etat* nv_etat); // pour eviter la creation d'un nouvelle objet lors de l'utilisation d'autre objet 
    ~Cellule()= default;

   
    Etat* getEtat() const; //Getter
    void setEtat(Etat* nv_etat); //Setter

    bool estVivante() const;
};
#endif