#ifndef JEU_HPP
#define JEU_HPP

class Jeu {
    private : 
        Grille *grille;
        Regle *regle;
        Mode *mode;
        int nb_iteration;

    public :
        Jeu();
        Jeu(Grille* nv_grille, Regle* nv_regle, Mode *nv_mode, int nv_nb_iterations);
        Jeu(const Jeu& autre);
        ~Jeu();
        Grille getGrille();
        int getNbiteration();
        void setGrille(Grille* nv_grille);
        void setNbiteration(int nv_nb_iteration);
        void debut();
        void milieu();
        void fin();

};

#ifndef