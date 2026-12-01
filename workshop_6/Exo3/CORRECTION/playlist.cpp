#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

// ---------- Partie 1 ----------
class Chanson {
private:
    string titre;
    string artiste;
    int duree;        // en secondes
    int nbEcoutes;

public:
    Chanson(string titre, string artiste, int duree)
        : titre(titre), artiste(artiste), duree(duree), nbEcoutes(0) {}

    string getTitre() { return titre; }
    int getDuree() { return duree; }

    void ecouter() {
        nbEcoutes++;
        cout << "  > Lecture : " << titre << " - " << artiste << endl;
    }

    void afficher() {
        cout << titre << " - " << artiste << " ("
             << duree / 60 << ":" << setw(2) << setfill('0') << duree % 60 << setfill(' ')
             << ") " << nbEcoutes << " ecoute(s)" << endl;
    }
};

// ---------- Partie 2 ----------
class Playlist {
private:
    string nom;
    vector<Chanson*> chansons;   // AGREGATION : la playlist reference des chansons qui existent sans elle

public:
    Playlist(string nom) : nom(nom) {}

    string getNom() { return nom; }

    void ajouter(Chanson* c) {
        chansons.push_back(c);
    }

    int dureeTotale() {
        int total = 0;
        for (Chanson* c : chansons) {
            total += c->getDuree();
        }
        return total;
    }

    void lireTout() {
        for (Chanson* c : chansons) {
            c->ecouter();
        }
    }

    void afficher() {
        cout << "[" << nom << "] " << chansons.size() << " chanson(s), "
             << dureeTotale() / 60 << " min" << endl;
        for (Chanson* c : chansons) {
            cout << "  - ";
            c->afficher();
        }
    }
};

// ---------- Partie 3 ----------
class Lecteur {
private:
    Playlist* playlist;   // AGREGATION : le lecteur joue une playlist, il ne la possede pas

public:
    Lecteur() : playlist(nullptr) {}

    void charger(Playlist* p) {
        playlist = p;
        cout << "Playlist chargee : " << p->getNom() << endl;
    }

    void ejecter() {
        playlist = nullptr;
        cout << "Lecteur vide." << endl;
    }

    void jouer() {
        if (playlist == nullptr) {
            cout << "Aucune playlist chargee !" << endl;
            return;
        }
        cout << "Lecture de " << playlist->getNom() << " :" << endl;
        playlist->lireTout();
    }
};

int main() {
    // Les chansons existent dans la bibliotheque, independamment des playlists
    Chanson c1("Nuit Blanche", "Les Lucioles", 215);
    Chanson c2("Turbo Croissant", "DJ Baguette", 182);
    Chanson c3("Pluie d'ete", "Clara Nova", 247);
    Chanson c4("Mode Avion", "Les Lucioles", 198);

    Playlist sport("Sport");
    sport.ajouter(&c2);
    sport.ajouter(&c4);

    Playlist chill("Chill");
    chill.ajouter(&c1);
    chill.ajouter(&c3);
    chill.ajouter(&c4);     // Mode Avion est dans les DEUX playlists

    Lecteur lecteur;
    lecteur.jouer();

    cout << endl;
    lecteur.charger(&sport);
    lecteur.jouer();
    lecteur.jouer();

    cout << endl << "--- Etat des playlists ---" << endl;
    sport.afficher();
    chill.afficher();       // Mode Avion a aussi 2 ecoutes ici : c'est la MEME chanson

    cout << endl << "--- Une playlist temporaire ---" << endl;
    {
        Playlist soiree("Soiree");
        soiree.ajouter(&c1);
        soiree.ajouter(&c2);
        lecteur.charger(&soiree);
        lecteur.jouer();
        lecteur.ejecter();
    }   // soiree est detruite ici
    cout << "Les chansons existent toujours :" << endl;
    c1.afficher();
    c2.afficher();

    return 0;
}
