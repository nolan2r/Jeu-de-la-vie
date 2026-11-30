#ifndef MODE_HPP
#define MODE_HPP

#include <string>

class Mode {
    public : 
    virtual void afficher(Grille grille, int iteration)=0;   
}

class Console : public Mode {
    private :
    string dossierSortie;
    public :
    Console();
    Console(string nv_dossierSortie);
    Console(const Console& autre);
    string getDossier();
    void setDossier(string nv_dossierSortie);
    void afficher(Grille grille, int iteration) override;
        
}

class Interface : public Mode {
    private :
    int delaisMs;

    public : 
    Interface();
    Interface(int nv_delaisMs);
    Interface(const Interface& autre)
    int getDelai();
    void setDelai(int delaisMs);
    void afficher(Grille grille, int iteration) override;

}

#endif