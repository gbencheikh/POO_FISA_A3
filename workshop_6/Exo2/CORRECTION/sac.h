#pragma once
#include <iostream>
#include <vector>

// Un sac qui peut contenir n'importe quel type d'objet.
// Un template doit etre ecrit ENTIEREMENT dans le .h
template <typename T>
class Sac {
private:
    std::vector<T> objets;

public:
    void ajouter(T objet) {
        objets.push_back(objet);
    }

    bool estVide() {
        return objets.empty();
    }

    int taille() {
        return objets.size();
    }

    // Precondition : le sac ne doit pas etre vide
    T retirer() {
        T objet = objets.back();
        objets.pop_back();
        return objet;
    }

    // T doit avoir une methode afficher()
    void afficher() {
        if (estVide()) {
            std::cout << "  (vide)" << std::endl;
        }
        for (T& objet : objets) {
            objet.afficher();
        }
    }
};