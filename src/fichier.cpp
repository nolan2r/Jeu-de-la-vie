#include <iostream>
#include <string>
#include <sstream>
#include <exception>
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

std::string Fichier:: getChemin(){return chemin;}
std::string Fichier::getContenu(){return contenu;}
int Fichier::getTaille(){return taille;}
void Fichier::setChemin(std::string nv_chemin){chemin=nv_chemin;}

std::string Fichier::Lire() {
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

void Fichier::Ecrire(const std::string nv_texte) { // & ou pas ?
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

void Fichier::convertirMatrice(std::vector<std::vector<Etat*>>& matrice) const {
    std::istringstream flux(contenu);

    int lignes = 0;
    int colonnes = 0;

    if (!(flux >> lignes >> colonnes)) {
        throw std::runtime_error("Dimensions illisibles");
    }

    matrice.assign(lignes, std::vector<Etat*>(colonnes, Mort::instance()));

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            char c;
            if (!(flux >> c)) {
                throw std::runtime_error("Il manque des cellules");
            }
            if (c == '1') {
                matrice[i][j] = Vivant::instance();  
            } else if (c != '0') {
                throw std::runtime_error("Caractere invalide dans la grille");
            }
        }
    }
}


