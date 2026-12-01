#pragma once
#include <string>
#include "sac.h"
#include "objets.h"

// ====================== Personnage ======================
class Personnage {
protected:
    int pv;
    int pa;
    int niveau;

public:
    Personnage(int pv, int pa, int niveau);
    virtual ~Personnage() {}

    virtual void affiche() = 0;
    virtual int attaque() = 0;

    void subitDegats(int degats);
    bool estVivant();
};

// ====================== Heros ======================
class Heros : public Personnage {
protected:
    std::string nom;

    // ----- PARTIE 3 >>> A COMPLETER <<< -----
    // Ajouter deux attributs : un sac d'armes et un sac de potions


public:
    Heros(int pv, int pa, int niveau, std::string nom);

    void affiche() override;
    int attaque() override;

    // ----- PARTIE 3 >>> A COMPLETER <<< -----
    // Declarer : afficheSac(), ramasser(Arme a), ramasser(Potion p), boirePotion()

};

class Guerrier : public Heros {
public:
    Guerrier(int pv, int pa, int niveau, std::string nom);
};

// ====================== Creature ======================
class Creature : public Personnage {
public:
    Creature(int pv, int pa, int niveau);

    void affiche() override;
    int attaque() override;
};

class Gobelin : public Creature {
public:
    Gobelin(int pv, int pa, int niveau);
};

class Troll : public Creature {
public:
    Troll(int pv, int pa, int niveau);
};

class Dragon : public Creature {
public:
    Dragon(int pv, int pa, int niveau);
};
