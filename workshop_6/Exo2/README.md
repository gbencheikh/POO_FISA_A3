# Le donjon : héritage + templates

Arthur le Guerrier doit traverser un donjon de 5 salles, ramasser des objets dans les coffres et vaincre le **Dragon** qui l'attend dans la dernière salle.

On repart de l'exercice sur l'héritage (`Personnage`, `Heros`, `Creature`, etc.) et on ajoute **un template** : un sac capable de contenir n'importe quel type d'objet.

---

## Objectifs

- Écrire une **classe template** `Sac<T>`
- L'utiliser avec **deux types différents** : `Sac<Arme>` et `Sac<Potion>`
- Faire collaborer templates et héritage dans un petit jeu

---

## Les fichiers

| Fichier | Contenu | À faire |
|---|---|---|
| `sac.h` | Le template `Sac<T>` |  **Partie 1** |
| `objets.h` | Les classes `Arme` et `Potion` | **Partie 2** |
| `personnages.h` | Déclarations des personnages | **Partie 3** (classe `Heros`) |
| `personnages.cpp` | Code des méthodes des personnages | **Partie 3** (méthodes du `Heros`) |
| `main.cpp` | La fonction `combat()` et le `main` | Fourni, ne pas modifier |

Les endroits à compléter sont marqués `A COMPLETER` dans les fichiers.

---

## Partie 1 : la classe template `Sac<T>` (`sac.h`)

Le sac stocke ses objets dans un `std::vector<T>` et propose les méthodes suivantes :

| Méthode | Rôle |
|---|---|
| `ajouter(objet)` | Met un objet dans le sac |
| `estVide()` | Renvoie `true` si le sac ne contient aucun objet |
| `taille()` | Renvoie le nombre d'objets dans le sac |
| `retirer()` | Retire le **dernier** objet du sac et le renvoie |
| `afficher()` | Affiche `  (vide)` si le sac est vide, sinon appelle la méthode `afficher()` de chaque objet |

---

## Partie 2 : les classes `Arme` et `Potion` (`objets.h`)

| Classe | Attributs (privés) | Méthodes |
|---|---|---|
| `Arme` | `nom`, `bonus` | constructeur, `getBonus()`, `afficher()` |
| `Potion` | `nom`, `soin` | constructeur, `getSoin()`, `afficher()` |

Exemple d'affichage :

```
  - Epee (+3 PA)
  - Grande potion (+20 PV)
```

---

## Partie 3 : compléter la classe `Heros`

### Dans `personnages.h`

Ajoutez au héros deux attributs :

```
Sac<Arme> armes;
Sac<Potion> potions;
```

et déclarez les méthodes du tableau ci-dessous.

### Dans `personnages.cpp`

Écrivez le code de ces méthodes :

| Méthode | Rôle |
|---|---|
| `afficheSac()` | Affiche `--- Inventaire de Arthur ---` puis le contenu des deux sacs |
| `ramasser(Arme a)` | Ajoute l'arme au sac, augmente `pa` du bonus de l'arme et affiche `Arthur ramasse une arme !` |
| `ramasser(Potion p)` | Ajoute la potion au sac et affiche `Arthur ramasse une potion !` |
| `boirePotion()` | Si le sac est vide, affiche `Plus de potion !`. Sinon, retire une potion, ajoute son soin aux `pv` et affiche `Arthur boit une potion : +20 PV` |

Exemple d'affichage de l'inventaire :

```
--- Inventaire de Arthur ---
Armes :
  - Epee (+3 PA)
Potions :
  (vide)
```

---

## Fourni : la fonction `combat` et le `main`

La fonction `combat(Heros& heros, Creature& creature)` fait combattre le héros et la créature tant qu'ils sont tous les deux vivants. À chaque tour, le joueur choisit :

```
1) Attaquer  2) Boire une potion  3) Voir mon inventaire
```

Le `main` fait traverser le donjon à Arthur :

| Salle | Contenu |
|---|---|
| Départ | Arthur reçoit une *Petite potion* (+10 PV) |
| 1 | Un coffre : une *Epee* (+3 PA) |
| 2 | Un Gobelin |
| 3 | Un coffre : une *Grande potion* (+20 PV) |
| 4 | Un Troll |
| 5 | Le **DRAGON** |

Si Arthur meurt : `GAME OVER`. S'il bat le Dragon : `VICTOIRE !`

---

## Compiler et jouer

Dans le terminal, depuis le dossier du projet :

```
g++ main.cpp personnages.cpp -o donjon
./donjon
```

---
