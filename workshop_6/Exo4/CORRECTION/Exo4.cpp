#include <iostream>
#include <iomanip>
#include <string>

// =================== Partie 1 : le namespace espace ===================
namespace espace {

    namespace terre {
        const double GRAVITE = 9.81;
        std::string nom() { return "Terre"; }
        double ressenti(double masse) { return masse * GRAVITE / terre::GRAVITE; }
        double saut(double hauteur) { return hauteur * terre::GRAVITE / GRAVITE; }
    }

    namespace lune {
        const double GRAVITE = 1.62;
        std::string nom() { return "Lune"; }
        double ressenti(double masse) { return masse * GRAVITE / terre::GRAVITE; }
        double saut(double hauteur) { return hauteur * terre::GRAVITE / GRAVITE; }
    }

    namespace mars {
        const double GRAVITE = 3.71;
        std::string nom() { return "Mars"; }
        double ressenti(double masse) { return masse * GRAVITE / terre::GRAVITE; }
        double saut(double hauteur) { return hauteur * terre::GRAVITE / GRAVITE; }
    }

    namespace jupiter {
        const double GRAVITE = 24.79;
        std::string nom() { return "Jupiter"; }
        double ressenti(double masse) { return masse * GRAVITE / terre::GRAVITE; }
        double saut(double hauteur) { return hauteur * terre::GRAVITE / GRAVITE; }
    }
}

// =================== Partie 2 : le main ===================
namespace jup = espace::jupiter;      // alias de namespace
using espace::lune::nom;              // using-declaration : nom() designe lune::nom()

int main() {
    double masse = 60;      // kg
    double hauteur = 0.5;   // m (saut sur Terre)

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "===== Voyage dans le systeme solaire =====" << std::endl;

    // 1) Nom completement qualifie
    std::cout << espace::terre::nom() << " : tu peses " << espace::terre::ressenti(masse)
              << " kg et tu sautes " << espace::terre::saut(hauteur) << " m" << std::endl;

    // 2) Grace a la using-declaration
    std::cout << nom() << " : tu peses " << espace::lune::ressenti(masse)
              << " kg et tu sautes " << espace::lune::saut(hauteur) << " m" << std::endl;

    // 3) using namespace limite a un bloc
    {
        using namespace espace::mars;
        std::cout << espace::mars::nom() << " : tu peses " << ressenti(masse)
                  << " kg et tu sautes " << saut(hauteur) << " m" << std::endl;
    }

    // 4) Grace a l'alias
    std::cout << jup::nom() << " : tu peses " << jup::ressenti(masse)
              << " kg et tu sautes " << jup::saut(hauteur) << " m" << std::endl;

    std::cout << "Gravite de Mars : " << std::setprecision(2) << espace::mars::GRAVITE << " m/s2" << std::endl;
    return 0;
}