# 🎵 Ma playlist : l'agrégation en C++

Vous allez coder le cœur d'une petite application musicale : des **chansons**, des **playlists** qui les regroupent et un **lecteur** qui joue une playlist.

## Rappel : agrégation ou composition ?

| | Agrégation ◇ | Composition ◆ |
|---|---|---|
| Relation | « utilise », « référence » | « est composé de » |
| Durée de vie | Les objets vivent **indépendamment** | La partie **naît et meurt** avec le tout |
| En C++ | Un **pointeur** : `Chanson*` | Un **attribut direct** : `Chanson` |
| Exemple | Une chanson peut être dans plusieurs playlists | Le moteur d'une voiture |

Une playlist ne « possède » pas ses chansons :
- la **même** chanson peut se trouver dans plusieurs playlists ;
- supprimer une playlist **ne supprime pas** les chansons de la bibliothèque.

---

## Diagramme de classes

```mermaid
classDiagram
    Lecteur o-- "0..1" Playlist : joue
    Playlist o-- "0..*" Chanson : contient
    class Chanson {
        -string titre
        -string artiste
        -int duree
        -int nbEcoutes
        +getTitre() string
        +getDuree() int
        +ecouter()
        +afficher()
    }
    class Playlist {
        -string nom
        -vector~Chanson*~ chansons
        +getNom() string
        +ajouter(Chanson* c)
        +dureeTotale() int
        +lireTout()
        +afficher()
    }
    class Lecteur {
        -Playlist* playlist
        +charger(Playlist* p)
        +ejecter()
        +jouer()
    }
```

💡 Pour voir ce diagramme dans VS Code, installez l'extension **Markdown Preview Mermaid Support**.

---

## Partie 1 : la classe `Chanson`

| Élément | Description |
|---|---|
| Attributs privés | `titre`, `artiste`, `duree` (en secondes) et `nbEcoutes` |
| Constructeur | `Chanson(string titre, string artiste, int duree)`, avec `nbEcoutes` à `0` |
| `getTitre()`, `getDuree()` | Accesseurs |
| `ecouter()` | Ajoute 1 écoute et affiche `  > Lecture : Mode Avion - Les Lucioles` |
| `afficher()` | Affiche `Mode Avion - Les Lucioles (3:18) 2 ecoute(s)` |

💡 Pour la durée : `duree / 60` donne les minutes et `duree % 60` les secondes.

💡 Pour afficher `3:02` et pas `3:2`, utilisez `setw(2) << setfill('0')` (`#include <iomanip>`).

---

## Partie 2 : la classe `Playlist`

| Élément | Description |
|---|---|
| Attributs privés | `nom` et `vector<Chanson*> chansons` |
| Constructeur | `Playlist(string nom)` |
| `getNom()` | Accesseur |
| `ajouter(Chanson* c)` | Ajoute une chanson à la playlist |
| `dureeTotale()` | Renvoie la somme des durées (en secondes) |
| `lireTout()` | Appelle `ecouter()` sur chaque chanson |
| `afficher()` | Affiche `[Sport] 2 chanson(s), 6 min` puis la liste des chansons |

---

## Partie 3 : la classe `Lecteur`

| Élément | Description |
|---|---|
| Attribut privé | `Playlist* playlist`, qui vaut `nullptr` au départ |
| `charger(Playlist* p)` | Met une playlist dans le lecteur et affiche `Playlist chargee : Sport` |
| `ejecter()` | Remet le pointeur à `nullptr` et affiche `Lecteur vide.` |
| `jouer()` | Si aucune playlist n'est chargée, affiche `Aucune playlist chargee !`. Sinon, lit toute la playlist |

⚠️ Avant d'utiliser un pointeur, vérifiez qu'il ne vaut pas `nullptr`.

---

## Programme de test

```cpp
int main() {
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
    chill.ajouter(&c4);     

    Lecteur lecteur;
    lecteur.jouer();

    cout << endl;
    lecteur.charger(&sport);
    lecteur.jouer();
    lecteur.jouer();

    cout << endl << "--- Etat des playlists ---" << endl;
    sport.afficher();
    chill.afficher();

    cout << endl << "--- Une playlist temporaire ---" << endl;
    {
        Playlist soiree("Soiree");
        soiree.ajouter(&c1);
        soiree.ajouter(&c2);
        lecteur.charger(&soiree);
        lecteur.jouer();
        lecteur.ejecter();
    }   
    cout << "Les chansons existent toujours :" << endl;
    c1.afficher();
    c2.afficher();

    return 0;
}
```

### Sortie attendue

```
Aucune playlist chargee !

Playlist chargee : Sport
Lecture de Sport :
  > Lecture : Turbo Croissant - DJ Baguette
  > Lecture : Mode Avion - Les Lucioles
Lecture de Sport :
  > Lecture : Turbo Croissant - DJ Baguette
  > Lecture : Mode Avion - Les Lucioles

--- Etat des playlists ---
[Sport] 2 chanson(s), 6 min
  - Turbo Croissant - DJ Baguette (3:02) 2 ecoute(s)
  - Mode Avion - Les Lucioles (3:18) 2 ecoute(s)
[Chill] 3 chanson(s), 11 min
  - Nuit Blanche - Les Lucioles (3:35) 0 ecoute(s)
  - Pluie d'ete - Clara Nova (4:07) 0 ecoute(s)
  - Mode Avion - Les Lucioles (3:18) 2 ecoute(s)

--- Une playlist temporaire ---
Playlist chargee : Soiree
Lecture de Soiree :
  > Lecture : Nuit Blanche - Les Lucioles
  > Lecture : Turbo Croissant - DJ Baguette
Lecteur vide.
Les chansons existent toujours :
Nuit Blanche - Les Lucioles (3:35) 1 ecoute(s)
Turbo Croissant - DJ Baguette (3:02) 3 ecoute(s)
```