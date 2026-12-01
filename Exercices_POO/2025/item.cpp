#include <iostream>
using namespace std;

/*
Ecrire la classe Item ici.
*/


int main()
{
    /*
    ===============================
    TEST du constructeur par défaut
    ===============================
    */

    // 1. TODO : item1 doit être instancié avec le constructeur par défaut et l'allocation automatique


    cout << "=== Default constructor ===" << endl;
    if (item1.getPrix() == 1 && item1.getTVA() == 0.2) {
        cout << "[OK] Default attributs : prix = 1 and TVA = 20% " << endl;
    } else {
        cout << "[FAIL] Default attributs : prix = 1 and TVA = 20% " << endl;
    }
    
    // valeur attendue pour la méthode getPrixTTC
    double prixTTC = 1 * (1 + 0.2);
    if (item1.getPrixTTC() == prixTTC) {
        cout << "[OK] Default prix TTC = 1.2 (default TVA = 20%)" << endl;
    } else {
        cout << "[FAIL] Default prix TTC = 1.2 (default TVA = 20%)" << endl;
    }


    /*
    =========================
    TEST de la méthode setTVA
    =========================
    */
    double tva = 0.5;

    // 2. TODO : appeler la méthode setTVA sur item1 avec le paramètre tva déclaré ci-dessus


    if (item1.getTVA() == tva) {
        cout << "[OK] TVA = " << tva * 100 << "%" << endl;
    } else {
        cout << "[FAIL] TVA = " << tva * 100 << "%" << endl;
    }

    /*
    ====================================
    TEST du constructeur avec paramètres
    ====================================
    */

    // Valeur attendue pour les attributs
    double prix = 100;
    tva = 0.1;

    // 3. TODO : item2 doit être instancié avec le constructeur surchargé et l'allocation dynamique.
    // Les paramètres à utiliser sont prix et tva (déclarés ci-dessus)


    cout << "=== Custom constructor ===" << endl;

    if (item2->getPrix() == prix && item2->getTVA() == tva) {
        cout << "[OK] Custom attributs : prix = "<< prix <<" and TVA = " << tva * 100 <<"% " << endl;
    } else {
        cout << "[FAIL] Custom attributs : prix = prix ="<< prix <<" and TVA = "<< tva * 100 <<"% " << endl;
    }

    /*  
    =============================
    TEST de la méthode getPrixTTC
    =============================
    */
    
    // valeur attendue pour la méthode getPrixTTC
    prixTTC = (1 + tva) * prix;


    if (item2->getPrixTTC() == prixTTC) {
        cout << "[OK] Prix TTC = " << prixTTC << " (custom TVA = " << tva * 100 <<"%)" << endl;
    } else {
        cout << "[FAIL] Prix TTC = " << prixTTC << " (custom TVA = " << tva * 100 <<"%)" << endl;
    }


    /*  
    ==========================
    TEST de la méthode setPrix
    ==========================
    */

    prix = 200;

    // 4. TODO : appeler la méthode setPrix sur item2 avec le paramètre prix déclaré ci-dessus


    if (item2->getPrix() == prix) {
        cout << "[OK] Prix = " << prix << endl;
    } else {
        cout << "[FAIL] Prix = " << prix << endl;
    }

    // 5. TODO : libérer la mémoire allouée pour item2


    return 0;
}
