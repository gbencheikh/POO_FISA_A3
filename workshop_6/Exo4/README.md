# Les namespaces : combien pèses-tu sur Mars ?

Vous allez écrire un petit programme qui calcule ce que l'on ressentirait sur la **Terre**, la **Lune**, **Mars** et **Jupiter** : son poids et la hauteur de ses sauts.

Chaque planète a **sa propre** gravité et **ses propres** fonctions. Elles portent toutes le même nom, mais grâce aux **namespaces**, elles ne se mélangent pas.

---

## Objectifs

- Créer des **namespaces**, y compris des namespaces **imbriqués**
- Utiliser **le même nom** dans plusieurs namespaces sans conflit
---

## Rappel

Un **namespace** (espace de noms) regroupe des noms sous une étiquette :

```cpp
namespace mars {
    const double GRAVITE = 3.71;
}

namespace lune {
    const double GRAVITE = 1.62;   // même nom, aucun conflit
}

std::cout << mars::GRAVITE;        // 3.71
std::cout << lune::GRAVITE;        // 1.62
```

L'opérateur `::` (opérateur de résolution de portée) indique dans quel namespace chercher le nom.

| Technique | Exemple | Effet |
|---|---|---|
| Nom qualifié | `espace::mars::nom()` | On précise le chemin complet à chaque fois |
| using-déclaration | `using espace::lune::nom;` | Rend visible **un seul** nom |
| using-directive | `using namespace espace::mars;` | Rend visibles **tous** les noms du namespace |
| Alias | `namespace jup = espace::jupiter;` | Donne un nom court à un namespace |

---

## 🌍 Partie 1 : le namespace `espace`

Créez un namespace `espace` qui contient **4 namespaces imbriqués** : `terre`, `lune`, `mars` et `jupiter`.

Chacun contient **exactement les mêmes noms** :

| Élément | Rôle |
|---|---|
| `const double GRAVITE` | La gravité de la planète (voir le tableau ci-dessous) |
| `std::string nom()` | Renvoie le nom de la planète |
| `double ressenti(double masse)` | Poids ressenti, en « kg terrestres » : `masse * GRAVITE / terre::GRAVITE` |
| `double saut(double hauteur)` | Hauteur d'un saut qui fait `hauteur` mètres sur Terre : `hauteur * terre::GRAVITE / GRAVITE` |

| Planète | Gravité (m/s²) |
|---|---|
| Terre | `9.81` |
| Lune | `1.62` |
| Mars | `3.71` |
| Jupiter | `24.79` |

💡 Dans le namespace `mars`, `GRAVITE` tout court désigne `mars::GRAVITE`. Pour utiliser la gravité terrestre, il faut écrire `terre::GRAVITE`.

---

## 🖨️ Partie 2 : le namespace `affichage`

Créez un namespace `affichage` avec deux fonctions :

| Fonction | Rôle |
|---|---|
| `titre(std::string texte)` | Affiche `===== texte =====` |
| `ligne(std::string planete, double ressenti, double saut)` | Affiche une ligne du tableau (voir la sortie attendue) |

💡 Pour aligner les colonnes, utilisez `std::setw`, `std::left`, `std::right`, `std::fixed` et `std::setprecision` (`#include <iomanip>`).

⚠️ N'utilisez **pas** `using namespace std;` dans cet exercice : écrivez `std::cout`, `std::string`, etc.

---

## 🚀 Partie 3 : le `main`

Avec une masse de `60` kg et un saut de `0.5` m sur Terre, affichez une ligne par planète, en utilisant **une technique différente pour chacune** :

| Planète | Technique à utiliser |
|---|---|
| Terre | **Nom complètement qualifié** : `espace::terre::ressenti(...)` |
| Lune | **using-déclaration**, placée en dehors du `main` : `using espace::lune::nom;` |
| Mars | **`using namespace`**, limité à un bloc `{ }` |
| Jupiter | **Alias de namespace** : `namespace jup = espace::jupiter;` |

Affichez enfin la gravité de Mars.

---

## 🧪 Sortie attendue

```
===== Voyage dans le systeme solaire =====
Terre    | tu peses comme  60.0 kg | tu sautes 0.50 m
Lune     | tu peses comme   9.9 kg | tu sautes 3.03 m
Mars     | tu peses comme  22.7 kg | tu sautes 1.32 m
Jupiter  | tu peses comme 151.6 kg | tu sautes 0.20 m
Gravite de Mars : 3.71 m/s2
```

---

## ▶️ Compiler et exécuter

```
g++ -std=c++17 planetes.cpp -o planetes
./planetes
```

---

## ❓ Questions

1. Dans le bloc de Mars, après `using namespace espace::mars;`, écrivez `nom()` au lieu de `espace::mars::nom()`. Le compilateur répond :
   ```
   error: call of overloaded 'nom()' is ambiguous
   ```
   Pourquoi ?
2. Que se passe-t-il si on écrit `using namespace espace::terre;` puis `using namespace espace::mars;` en haut du fichier, et qu'on appelle `ressenti(60)` ?
3. Pourquoi, dans `espace::mars`, peut-on écrire `terre::GRAVITE` au lieu de `espace::terre::GRAVITE` ?
4. Pourquoi est-il déconseillé d'écrire `using namespace std;` dans un fichier `.h` ?
5. C++17 permet d'écrire `namespace espace::mars { ... }`. Que fait cette écriture ?

---

## ⭐ Pour aller plus loin

- Ajoutez une planète (`venus`, gravité `8.87`) **sans modifier** les autres namespaces.
- Demandez à l'utilisateur sa masse et la hauteur de son saut avec `std::cin`.
- Ajoutez dans chaque planète une fonction `chute(double hauteur)` qui renvoie le temps de chute d'un objet, avec la formule `sqrt(2 * hauteur / GRAVITE)` (`#include <cmath>`).
- Découpez le programme en fichiers : `espace.h`, `affichage.h` et `main.cpp`.
