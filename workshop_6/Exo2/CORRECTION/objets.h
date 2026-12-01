#pragma once
#include <iostream>
#include <string>

class Arme {
private:
    std::string nom;
    int bonus;

public:
    Arme(std::string nom, int bonus) : nom(nom), bonus(bonus) {}

    int getBonus() { return bonus; }

    void afficher() {
        std::cout << "  - " << nom << " (+" << bonus << " PA)" << std::endl;
    }
};

class Potion {
private:
    std::string nom;
    int soin;

public:
    Potion(std::string nom, int soin) : nom(nom), soin(soin) {}

    int getSoin() { return soin; }

    void afficher() {
        std::cout << "  - " << nom << " (+" << soin << " PV)" << std::endl;
    }
};
