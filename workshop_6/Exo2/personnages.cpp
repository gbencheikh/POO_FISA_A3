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

// =====================================================================
//  PARTIE 3 : methodes du Heros               >>> A COMPLETER <<<
// =====================================================================
//  afficheSac()        affiche "--- Inventaire de <nom> ---" puis le
//                      contenu du sac d'armes et du sac de potions
//  ramasser(Arme a)    ajoute l'arme au sac, augmente pa du bonus,
//                      affiche "<nom> ramasse une arme !"
//  ramasser(Potion p)  ajoute la potion au sac,
//                      affiche "<nom> ramasse une potion !"
//  boirePotion()       si le sac est vide : affiche "Plus de potion !"
//                      sinon : retire une potion, ajoute son soin aux pv,
//                      affiche "<nom> boit une potion : +<soin> PV"
// =====================================================================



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
