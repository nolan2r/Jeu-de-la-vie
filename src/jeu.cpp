#include <stdexcept>
#include "../include/jeu.hpp"

Jeu::Jeu(const Grille& nv_grille, const Regle& nv_regle, Mode& nv_mode, int nv_nb_iteration)
    : grille(nv_grille), regle(nv_regle), mode(nv_mode), nb_iteration(0) {
    setNbiteration(nv_nb_iteration);
}

const Grille& Jeu::getGrille() const { return grille; }
int Jeu::getNbiteration() const { return nb_iteration; }
void Jeu::setGrille(const Grille& nv_grille) { grille = nv_grille; }

void Jeu::setNbiteration(int nv_nb_iteration) {
    if (nv_nb_iteration < 0) {
        throw std::invalid_argument("Nombre d'iterations invalide");
    }
    nb_iteration = nv_nb_iteration;
}

void Jeu::executer() {
    int iteration = 0;
    mode.afficher(grille, iteration);

    while (iteration < nb_iteration && mode.estActif()) {
        Grille suivante = grille.calculerSuivante(regle);
        if (grille.comparaison(suivante)) {
            break;
        }
        grille = suivante;
        iteration++;
        mode.afficher(grille, iteration);
    }

    mode.terminer(grille, iteration);
}