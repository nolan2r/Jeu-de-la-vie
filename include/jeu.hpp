#ifndef JEU_HPP
#define JEU_HPP
#include "grille.hpp"
#include "mode.hpp"
#include "regle.hpp"

class Jeu {
private:
    Grille grille;
    const Regle& regle;
    Mode& mode;
    int nb_iteration;

public:
    Jeu(const Grille& nv_grille, const Regle& nv_regle, Mode& nv_mode, int nv_nb_iteration);

    const Grille& getGrille() const;
    int getNbiteration() const;
    void setGrille(const Grille& nv_grille);
    void setNbiteration(int nv_nb_iteration);

    void executer();
};
#endif