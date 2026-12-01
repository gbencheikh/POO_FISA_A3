#include "personnages.h"
#include <iostream>
#include <cstdlib>

using namespace std;

// ====================== Personnage ======================
Personnage::Personnage(int pv, int pa, int niveau)
    : pv(pv), pa(pa), niveau(niveau) {}

void Personnage::subitDegats(int degats) {
    pv -= degats;
    cout << "subit " << degats << " degats" << endl;
}

bool Personnage::estVivant() {
    return pv > 0;
}

// ====================== Heros ======================
Heros::Heros(int pv, int pa, int niveau, string nom)
    : Personnage(pv, pa, niveau), nom(nom) {}

void Heros::affiche() {
    cout << "HEROS " << nom << " PV: " << pv
         << " PA: " << pa << " Niveau: " << niveau << endl;
}

int Heros::attaque() {
    int facteurAleatoire = rand() % 10 + 1;
    int degats = (pa * niveau * facteurAleatoire) / 10;
    cout << "HEROS " << nom << " attaque et inflige " << degats << " degats" << endl;
    return degats;
}

void Heros::afficheSac() {
    cout << "--- Inventaire de " << nom << " ---" << endl;
    cout << "Armes :" << endl;
    armes.afficher();
    cout << "Potions :" << endl;
    potions.afficher();
}

void Heros::ramasser(Arme a) {
    armes.ajouter(a);
    pa += a.getBonus();
    cout << nom << " ramasse une arme !" << endl;
}

void Heros::ramasser(Potion p) {
    potions.ajouter(p);
    cout << nom << " ramasse une potion !" << endl;
}

void Heros::boirePotion() {
    if (potions.estVide()) {
        cout << "Plus de potion !" << endl;
        return;
    }
    Potion p = potions.retirer();
    pv += p.getSoin();
    cout << nom << " boit une potion : +" << p.getSoin() << " PV" << endl;
}

Guerrier::Guerrier(int pv, int pa, int niveau, string nom)
    : Heros(pv, pa, niveau, nom) {}

// ====================== Creature ======================
Creature::Creature(int pv, int pa, int niveau)
    : Personnage(pv, pa, niveau) {}

void Creature::affiche() {
    cout << "CREATURE PV: " << pv << " PA: " << pa << " Niveau: " << niveau << endl;
}

int Creature::attaque() {
    int facteurAleatoire = rand() % 10 + 1;
    int degats = (pa * niveau * facteurAleatoire) / 10;
    cout << "CREATURE attaque et inflige " << degats << " degats" << endl;
    return degats;
}

Gobelin::Gobelin(int pv, int pa, int niveau) : Creature(pv, pa, niveau) {}
Troll::Troll(int pv, int pa, int niveau)     : Creature(pv, pa, niveau) {}
Dragon::Dragon(int pv, int pa, int niveau)   : Creature(pv, pa, niveau) {}