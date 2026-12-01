#include <iostream>

/*

Partie 1 : fonction template maximum

Écrivez une fonction template maximum qui prend deux valeurs du même type et renvoie la plus grande.

*/


// À compléter
template<typename T, typename U>
auto maximum(T a, U b){
    if(a<b) return b; 
    return a; 
}


// Que se passe-t-il si vous écrivez maximum(3, 7.5) ? Pourquoi, et comment corriger ?



/*****************************************************************************************************/
int main() {
    std::cout << maximum(3, 7.5) << "\n";          // 7
    std::cout << maximum(2.5, 1) << "\n";      // 2.5
    std::cout << maximum(std::string("abc"), std::string("abd")) << "\n"; // abd
}