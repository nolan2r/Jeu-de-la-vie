#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "../include/fichier.hpp"

Fichier::Fichier(){
    chemin=" ";
    contenu=" ";
    taille=0;
}

Fichier::Fichier(std::string nv_chemin, int nv_taille){
    chemin=nv_chemin;
    contenu=" ";
    taille= nv_taille;
}

std::string Fichier::getChemin() const {return chemin;}
std::string Fichier::getContenu() const {return contenu;}
int Fichier::getTaille() const {return taille;}
void Fichier::setChemin(std::string nv_chemin){chemin=nv_chemin;}

std::string Fichier::lire() {
    FILE* fichier = fopen(chemin.c_str(), "rb");
    if (fichier == nullptr) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }
    fseek(fichier, 0, SEEK_SET);
    std::string message = "";

    for (int i = 0; i < taille; i++) {
        int c = fgetc(fichier);
        if (c == EOF) {
            break;
        }
        message += static_cast<char>(c);
    }
    fclose(fichier);
    contenu=message;
    return message;
}

void Fichier::ecrire(const std::string& nv_texte) {
    contenu=nv_texte;
    FILE* fichier = fopen(chemin.c_str(), "wb");

    if (fichier == nullptr) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }

    for (int i = 0; i < taille && i < static_cast<int>(nv_texte.size()); i++) {
        fprintf(fichier, "%c", nv_texte[i]);
    }
    fclose(fichier);
}

std::vector<std::vector<Cellule>> Fichier::convertirMatrice() const {
    std::istringstream flux(contenu);

    int lignes = 0;
    int colonnes = 0;

    if (!(flux >> lignes >> colonnes)) {
        throw std::runtime_error("Dimensions illisibles");
    }
    if (lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Dimensions invalides : doivent etre positives");
    }

    std::vector<std::vector<Cellule>> matrice(lignes, std::vector<Cellule>(colonnes));

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            char c;
            if (!(flux >> c)) {
                throw std::runtime_error("Il manque des cellules");
            }
            if (c == '1') {
                matrice[i][j].setEtat(Vivant::instance());
            } else if (c=='2'){
                matrice[i][j].setEtat(ObstacleMort::instance());
            } else if (c=='3'){
                matrice[i][j].setEtat(ObstacleVivant::instance());
            } else if (c != '0') {
                throw std::runtime_error("Caractere invalide dans la grille");
            }
        }
    }

    char reste;
    if (flux >> reste) {
        throw std::runtime_error("Trop de donnees dans le fichier");
    }
    return matrice;
}