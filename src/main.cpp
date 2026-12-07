#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

#include "../include/fichier.hpp"
#include "../include/grille.hpp"
#include "../include/jeu.hpp"
#include "../include/mode.hpp"
#include "../include/regle.hpp"
#include "../include/tests.hpp"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc == 2 && string(argv[1]) == "-test") {
        return lancerTests() ? 0 : 1;
    }
    if (argc != 1) {
        cerr << "Usage : " << argv[0] << "          (mode interactif)\n"
             << "        " << argv[0] << " -test    (lancer les tests)\n";
        return 1;
    }
    try {
        string chemin;
        int choix;
        int iterations;
        int delai = 200;
        int torique=0;
        cout << "Bienvenue dans le Jeu de la Vie" << endl;
        cout << "Quel mode voulez-vous utiliser ? (Pour choisir taper 1 ou 2)" << endl;
        cout << "1. Mode Console"<< endl;
        cout << "2. Mode Interface"<< endl;

        cin >> choix;
        if (typeid(choix) != typeid(int)) {
            throw runtime_error("Saisie invalide pour le mode");
        }
        if (choix!=1&&choix!=2) {
            throw runtime_error("Saisie invalide pour le mode");
        }
        cout << "Entrez le chemin vers le fichier initial (qui contient la dimention et une suite de nombre binaire représentant la grille initiale)" << endl;
        cin >> chemin;
        cout << "Combien d'iterations vous voulez ? " << endl;

        cin >> iterations;
        if (iterations<=0) {
            throw runtime_error("Saisie invalide pour le nombre d'iterations");
        }
        if (choix == 2){
            cout << "Combien de delai voulez-vous entre 2 affichages ?" << endl;
            cin >> delai;

            if (delai<0) {
                throw runtime_error("Saisie invalide pour le delai");
            }                                                                       
        }
        cout << "Grille torique ? (1 = oui, 0 = non)" << endl;
        cin>>torique;
        if (typeid(torique) != typeid(int)) {
            throw runtime_error("Saisie invalide pour le choix torique");
        }
        if (torique!=1&&torique!=0) {
            throw runtime_error("Saisie invalide pour le choix torique");
        }
        // Lecture du fichier
        const int taille = static_cast<int>(filesystem::file_size(chemin));
        Fichier fichier(chemin, taille);
        fichier.lire();

        Grille grille;
        grille.setMatrice(fichier.convertirMatrice());
        grille.setTorique(torique == 1);
        unique_ptr<Mode> mode;
        if (choix == 1) {
            const std::string dossier = std::filesystem::path(chemin).stem().string() + "_out";
            mode = std::make_unique<Console>(dossier);
        } else if (choix == 2) {
            mode = make_unique<Interface>(delai);
        }

        Conway regle;
        Jeu jeu(grille, regle, *mode, iterations);
        jeu.executer();
    } catch (const exception& e) {
        cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
    return 0;
}

