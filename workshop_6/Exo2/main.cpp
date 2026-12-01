// =====================================================================
//  FICHIER FOURNI : la fonction combat() et le main. Ne pas modifier.
// =====================================================================
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "personnages.h"

using namespace std;

// ====================== Combat ======================
bool combat(Heros& heros, Creature& creature) {
    while (heros.estVivant() && creature.estVivant()) {
        cout << endl;
        heros.affiche();
        creature.affiche();
        cout << "1) Attaquer  2) Boire une potion  3) Voir mon inventaire > ";
        int choix;
        cin >> choix;

        if (choix == 3) {
            heros.afficheSac();
            continue;   // regarder son sac ne fait pas perdre de tour
        }

        if (choix == 2) {
            heros.boirePotion();
        } else {
            creature.subitDegats(heros.attaque());
        }

        if (creature.estVivant()) {
            heros.subitDegats(creature.attaque());
        }
    }
    return heros.estVivant();
}

// ====================== Le jeu ======================
int main() {
    srand(time(0));

    Guerrier arthur{40, 6, 2, "Arthur"};
    arthur.ramasser(Potion{"Petite potion", 10});
    arthur.afficheSac();

    cout << endl << "=== Salle 1 : un coffre ! ===" << endl;
    arthur.ramasser(Arme{"Epee", 3});
    arthur.afficheSac();

    cout << endl << "=== Salle 2 : un Gobelin ! ===" << endl;
    Gobelin gobelin{10, 4, 1};
    if (!combat(arthur, gobelin)) { cout << "GAME OVER" << endl; return 0; }

    cout << endl << "=== Salle 3 : un coffre ! ===" << endl;
    arthur.ramasser(Potion{"Grande potion", 20});
    arthur.afficheSac();

    cout << endl << "=== Salle 4 : un Troll ! ===" << endl;
    Troll troll{25, 5, 2};
    if (!combat(arthur, troll)) { cout << "GAME OVER" << endl; return 0; }

    cout << endl << "=== Salle 5 : le DRAGON ! ===" << endl;
    Dragon dragon{40, 5, 3};
    if (!combat(arthur, dragon)) { cout << "GAME OVER" << endl; return 0; }

    cout << endl << "VICTOIRE ! Arthur a vaincu le Dragon !" << endl;
    return 0;
}
