#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include "../include/tests.hpp"
#include "../include/fichier.hpp"

bool testerIterations(const Grille& depart, const Grille& attendue, int nbIterations, const Regle& regle) {
    Grille courante = depart;
    for (int n = 0; n < nbIterations; n++) {
        courante = courante.calculerSuivante(regle);
    }
    return courante.comparaison(attendue);
}

// Fonctions privees a ce fichier
namespace {

    struct Rapport {
        int total = 0;
        std::vector<std::string> echecs;
    };

    void verifier(Rapport& rapport, const std::string& nom, bool reussi) {
        rapport.total++;
        if (reussi) {
            std::cout << "[OK]     " << nom << '\n';
        } else {
            std::cout << "[ECHEC]  " << nom << '\n';
            rapport.echecs.push_back(nom);
        }
    }

    // Construit une grille a partir de lignes de texte ('1' = vivante, autre = morte)
    Grille creerGrille(const std::vector<std::string>& motif) {
        std::vector<std::vector<Cellule>> matrice;
        for (const std::string& ligne : motif) {
            std::vector<Cellule> rangee;
            for (char c : ligne) {
                Etat* etat = Mort::instance();
                if (c == '1') {
                    etat = Vivant::instance();
                }
                rangee.emplace_back(etat);
            }
            matrice.push_back(rangee);
        }
        Grille grille;
        grille.setMatrice(matrice);
        return grille;
    }

    // Ecrit 'texte' dans un fichier temporaire puis le lit et le convertit.
    // Renvoie true si aucune exception n'est levee.
    bool conversionReussit(const std::string& texte) {
        const std::filesystem::path chemin =
            std::filesystem::temp_directory_path() / "jeu_de_la_vie_test.txt";
        bool reussi = true;
        try {
            Fichier fichier(chemin.string(), static_cast<int>(texte.size()));
            fichier.ecrire(texte);
            fichier.lire();
            fichier.convertirMatrice();
        } catch (const std::exception&) {
            reussi = false;
        }
        std::filesystem::remove(chemin);
        return reussi;
    }
}

bool lancerTests() {
    Conway regle;
    Rapport rapport;

    std::cout << "=== Tests du jeu de la vie ===\n";

    // Clignotant (periode 2), au centre d'une grille 5x5 
    const Grille horizontal = creerGrille({"00000", "00000", "01110", "00000", "00000"});
    const Grille vertical   = creerGrille({"00000", "00100", "00100", "00100", "00000"});
    verifier(rapport, "Clignotant : 1 iteration (horizontal -> vertical)",
             testerIterations(horizontal, vertical, 1, regle));
    verifier(rapport, "Clignotant : 2 iterations (retour a l'etat initial)",
             testerIterations(horizontal, horizontal, 2, regle));

    // Bloc (structure stable) 
    const Grille bloc = creerGrille({"00000", "01100", "01100", "00000", "00000"});
    verifier(rapport, "Bloc : stable apres 5 iterations",
             testerIterations(bloc, bloc, 5, regle));

    // Planeur : decale d'une case en bas a droite apres 4 iterations
    const Grille planeur = creerGrille({"000000", "001000", "000100", "011100", "000000", "000000"});
    const Grille planeurApres4 = creerGrille({"000000", "000000", "000100", "000010", "001110", "000000"});
    verifier(rapport, "Planeur : decalage (+1,+1) apres 4 iterations",
             testerIterations(planeur, planeurApres4, 4, regle));

    // Bordures : clignotant colle au bord gauche
    const Grille bord        = creerGrille({"00000", "10000", "10000", "10000", "00000"});
    const Grille bordApres1  = creerGrille({"00000", "00000", "11000", "00000", "00000"});
    const Grille toutMort    = creerGrille({"00000", "00000", "00000", "00000", "00000"});
    verifier(rapport, "Bordure : motif colle au bord, 1 iteration",
             testerIterations(bord, bordApres1, 1, regle));
    verifier(rapport, "Bordure : motif colle au bord, 2 iterations (tout meurt)",
             testerIterations(bord, toutMort, 2, regle));

    //Grille rectangulaire (lignes != colonnes)
    const Grille rectH = creerGrille({"00000", "01110", "00000"});
    const Grille rectV = creerGrille({"00100", "00100", "00100"});
    verifier(rapport, "Grille 3x5 : clignotant, 1 iteration",
             testerIterations(rectH, rectV, 1, regle));

    // Le test doit pouvoir echouer (sinon il ne prouve rien)
    verifier(rapport, "Detection d'une difference (horizontal != vertical apres 1 iteration)",
             !testerIterations(horizontal, horizontal, 1, regle));

    // Lecture de fichier
    verifier(rapport, "Fichier valide accepte",
             conversionReussit("2 3\n0 1 0\n1 0 1\n"));
    verifier(rapport, "Fichier : dimensions negatives refusees",
             !conversionReussit("-2 3\n0 1 0\n1 0 1\n"));
    verifier(rapport, "Fichier : trop de donnees refuse",
             !conversionReussit("2 3\n0 1 0\n1 0 1\n1\n"));
    verifier(rapport, "Fichier : cellules manquantes refusees",
             !conversionReussit("2 3\n0 1 0\n1 0\n"));
    verifier(rapport, "Fichier : caractere invalide refuse",
             !conversionReussit("2 3\n0 1 0\n1 0 x\n"));

    // Bilan
    const int nbEchecs = static_cast<int>(rapport.echecs.size());
    std::cout << "\n=== Bilan : " << (rapport.total - nbEchecs) << "/" << rapport.total
              << " tests reussis ===\n";
    if (nbEchecs > 0) {
        std::cout << "Tests en echec :\n";
        for (const std::string& nom : rapport.echecs) {
            std::cout << "  - " << nom << '\n';
        }
    }
    return nbEchecs == 0;
}