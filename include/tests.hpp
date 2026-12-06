#ifndef TESTS_HPP
#define TESTS_HPP

#include "grille.hpp"
#include "regle.hpp"

// Fait avancer 'depart' de nbIterations generations et la compare a 'attendue'. Renvoie true si les deux grilles sont identiques.
bool testerIterations(const Grille& depart, const Grille& attendue, int nbIterations, const Regle& regle);

// Lance tous les tests, affiche le detail et le bilan. Renvoie true si TOUS les tests reussissent.
bool lancerTests();

#endif