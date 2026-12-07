#include <filesystem>
#include <iostream>
#include <stdexcept>
#include "../include/mode.hpp"
#include "../include/fichier.hpp"

//Console
Console::Console() {
    setDossier("sortie");
}

Console::Console(const std::string& nv_dossierSortie) {
    setDossier(nv_dossierSortie);
}

Console::Console(const Console& autre) : dossierSortie(autre.dossierSortie) {}

std::string Console::getDossier() const { return dossierSortie; }

void Console::setDossier(const std::string& nv_dossierSortie) {
    if (nv_dossierSortie.empty()) {
        throw std::invalid_argument("Nom de dossier vide");
    }
    dossierSortie = nv_dossierSortie;
    std::filesystem::create_directories(dossierSortie);
}

void Console::afficher(const Grille& grille, int iteration) {
    std::string texte = std::to_string(grille.getNblignes()) + " "
                      + std::to_string(grille.getNbcolonnes()) + "\n";

    for (const std::vector<Cellule>& ligne : grille.getMatrice()) {
        for (size_t j = 0; j < ligne.size(); j++) {
                if (j > 0) texte += ' ';
                const Cellule& cellule = ligne[j];
                if (cellule.estFixe()) {
                    texte += cellule.estVivante() ? '3' : '2';
                } else {
                    texte += cellule.estVivante() ? '1' : '0';
                }
            }
            texte += '\n';
    }

    std::cout << "Iteration " << iteration << '\n' << texte << std::endl;

    std::string chemin = dossierSortie + "/iteration_" + std::to_string(iteration) + ".txt";
    Fichier fichier(chemin, static_cast<int>(texte.size()));
    fichier.ecrire(texte);
}

// Interface
Interface::Interface() { delaisMs = 200; }

Interface::Interface(int nv_delaisMs) {
    setDelai(nv_delaisMs);
}

// une fenetre SFML ne se copie pas : on copie seulement le delai
Interface::Interface(const Interface& autre) { setDelai(autre.delaisMs);}

int Interface::getDelai() const { return delaisMs; }

void Interface::setDelai(int nv_delaisMs) {
    if (nv_delaisMs < 0) {
        throw std::invalid_argument("Delai invalide");
    }
    delaisMs = nv_delaisMs;
}

bool Interface::estActif() const { return fenetre.isOpen(); }

// la fenetre reste affichee jusqu'a ce que l'utilisateur la ferme
void Interface::terminer(const Grille& grille, int iteration) {
    while (fenetre.isOpen()) {
        afficher(grille, iteration);
    }
}

void Interface::afficher(const Grille& grille, int iteration) {
    if (iteration == 0 && !fenetre.isOpen()) {
        fenetre.create(sf::VideoMode(grille.getNbcolonnes() * TAILLE_CELLULE+1,
                                     grille.getNblignes() * TAILLE_CELLULE+1),
                       "Jeu de la vie");
    }

    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        }
        if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::Up && delaisMs >= 50) {
                delaisMs -= 50;                 // plus rapide
            }
            if (evenement.key.code == sf::Keyboard::Down) {
                delaisMs += 50;                 // plus lent
            }
        }
    }
    if (!fenetre.isOpen()) {
        return;
    }

    fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(iteration));
    //fenetre.clear(sf::Color::White);
    fenetre.clear(sf::Color(190, 190, 190));
    sf::RectangleShape carre(sf::Vector2f(TAILLE_CELLULE - 1, TAILLE_CELLULE - 1));

    for (int i = 0; i < grille.getNblignes(); i++) {
        for (int j = 0; j < grille.getNbcolonnes(); j++) {
            bool vivante = grille.getCellule(i, j).estVivante();
            bool fixe = grille.getCellule(i, j).estFixe(); 
            if (fixe){
                carre.setFillColor(vivante ? sf::Color(128, 128, 128) : sf::Color::Red);
            }
            else{
                carre.setFillColor(vivante ? sf::Color::Black : sf::Color::White);
            }
            carre.setPosition(j * TAILLE_CELLULE +1, i * TAILLE_CELLULE+1);
            fenetre.draw(carre);
        }
    }

    fenetre.display();
    sf::sleep(sf::milliseconds(delaisMs));
}