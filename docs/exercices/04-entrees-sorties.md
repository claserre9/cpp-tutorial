# Exercices — Chapitre 4 : Entrées et sorties

Ces exercices couvrent la mise en forme avec `<iomanip>`, la lecture de données structurées, les flux de fichiers (`<fstream>`) et la gestion des erreurs de saisie. Vous apprendrez à produire des sorties professionnelles et à lire des données réelles.

---

## Exercice 1 — Tableau de produits formaté ⭐

**Objectif :** Maîtriser `std::setw`, `std::left`, `std::right`, `std::fixed` et `std::setprecision`.

Affichez le tableau de produits suivant avec un alignement parfait :

```
┌─────────────────────────────────────────────────────┐
│ N°  │ Produit             │ Quantité │ Prix unit. │ Total     │
├─────────────────────────────────────────────────────┤
│  1  │ Café arabica        │       12 │      8.50 € │    102.00 € │
│  2  │ Thé vert            │        5 │      6.90 € │     34.50 € │
│  3  │ Chocolat noir 70%   │       20 │      3.25 € │     65.00 € │
│  4  │ Miel de lavande     │        8 │     12.00 € │     96.00 € │
├─────────────────────────────────────────────────────┤
│                               TOTAL :    297.50 € │
└─────────────────────────────────────────────────────┘
```

**Exigences :**
- Tous les prix affichés avec exactement 2 décimales.
- Le nom du produit est aligné à gauche, les nombres à droite.
- La ligne TOTAL est calculée automatiquement.

**Starter code :**

```cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

struct Produit {
    int id;
    std::string nom;
    int quantite;
    double prix_unitaire;
};

int main() {
    std::vector<Produit> produits = {
        {1, "Café arabica",      12,  8.50},
        {2, "Thé vert",           5,  6.90},
        {3, "Chocolat noir 70%", 20,  3.25},
        {4, "Miel de lavande",    8, 12.00},
    };

    std::cout << std::fixed << std::setprecision(2);
    // Affichez le tableau formaté
    return 0;
}
```

---

## Exercice 2 — Lecture d'une ligne CSV ⭐⭐

**Objectif :** Utiliser `std::getline` et `std::istringstream` pour parser des données.

Lisez une ligne CSV (valeurs séparées par des virgules) et décomposez-la en champs individuels.

**Exemple d'entrée :**
```
Alice,Dupont,28,Paris,Informatique
```

**Sortie attendue :**
```
Champ 1 : Alice
Champ 2 : Dupont
Champ 3 : 28
Champ 4 : Paris
Champ 5 : Informatique
Nombre de champs : 5
```

**Ensuite**, lisez plusieurs lignes CSV jusqu'à une ligne vide et affichez-les sous forme de tableau.

**Starter code :**

```cpp
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> parse_csv(const std::string& ligne) {
    std::vector<std::string> champs;
    std::istringstream iss(ligne);
    std::string champ;
    while (std::getline(iss, champ, ',')) {
        champs.push_back(champ);
    }
    return champs;
}

int main() {
    std::string ligne;
    std::cout << "Entrez une ligne CSV : ";
    std::getline(std::cin, ligne);

    auto champs = parse_csv(ligne);
    // Affichez les résultats
    return 0;
}
```

---

## Exercice 3 — Calculatrice REPL ⭐⭐⭐

**Objectif :** Créer une boucle d'interaction (Read-Eval-Print Loop) avec gestion d'état.

Écrivez une calculatrice interactive qui maintient un **accumulateur** (valeur courante). L'utilisateur tape des commandes de la forme `op valeur` (ex : `+ 5`, `* 3`) ou des commandes spéciales.

**Commandes supportées :**
- `+ N`, `- N`, `* N`, `/ N` — opérations sur l'accumulateur
- `= N` — réinitialise l'accumulateur à N
- `sqrt` — racine carrée de l'accumulateur
- `sq` — carré de l'accumulateur
- `reset` — remet à 0
- `quit` ou `q` — quitte

**Exemple de session :**
```
Calculatrice REPL (tapez 'quit' pour quitter)
Accumulateur = 0
> = 10
Accumulateur = 10
> + 5
Accumulateur = 15
> * 3
Accumulateur = 45
> sqrt
Accumulateur = 6.7082
> quit
Au revoir !
```

**Exigences :**
- Affichez 4 décimales pour les résultats non entiers.
- Gérez la division par zéro et la racine de nombre négatif.

---

## Exercice 4 — Affichage d'une matrice ⭐⭐⭐

**Objectif :** Lire et afficher une matrice avec un formatage soigné.

Lisez les dimensions d'une matrice (n lignes, m colonnes) puis ses valeurs. Affichez-la joliment avec séparateurs.

**Exemple pour une matrice 3×4 :**
```
Taille (lignes colonnes) : 3 4
Entrez 12 valeurs :
1.0 2.5 -3.0 4.0
0.5 -1.0 2.0 3.5
7.0 8.0 9.0 -10.5

Matrice 3×4 :
┌                              ┐
│   1.00   2.50  -3.00   4.00 │
│   0.50  -1.00   2.00   3.50 │
│   7.00   8.00   9.00 -10.50 │
└                              ┘
```

**Exigences :**
- Chaque cellule occupe exactement 7 caractères.
- Les valeurs négatives s'alignent avec les positives.
- Affichez aussi la trace (somme des éléments diagonaux) si la matrice est carrée.

---

## Exercice 5 — Lecture et écriture de fichiers ⭐⭐⭐⭐⭐

**Objectif :** Utiliser `std::ifstream`, `std::ofstream`, et gérer les erreurs d'E/S.

**Partie A — Écriture :**

Générez un fichier `notes.csv` contenant les données de 5 étudiants (nom, note1, note2, note3) :
```
Alice,14.5,16.0,13.5
Bob,11.0,9.5,12.0
Chloé,18.0,17.5,19.0
David,8.0,11.0,7.5
Eva,15.0,14.0,16.5
```

**Partie B — Lecture et statistiques :**

Lisez le fichier `notes.csv` et affichez :
```
Nom     │ Note 1 │ Note 2 │ Note 3 │ Moyenne │ Mention
--------|--------|--------|--------|---------|--------
Alice   │  14.50 │  16.00 │  13.50 │   14.67 │ Bien
Bob     │  11.00 │   9.50 │  12.00 │   10.83 │ Passable
Chloé   │  18.00 │  17.50 │  19.00 │   18.17 │ Très bien
David   │   8.00 │  11.00 │   7.50 │    8.83 │ Insuffisant
Eva     │  15.00 │  14.00 │  16.50 │   15.17 │ Bien

Meilleur étudiant : Chloé (18.17)
Moyenne de classe : 13.53
```

**Mentions :** < 10 = Insuffisant, 10–11.99 = Passable, 12–13.99 = Assez bien, 14–15.99 = Bien, >= 16 = Très bien.

**Partie C — Gestion des erreurs :**
- Si le fichier n'existe pas, affichez un message d'erreur clair.
- Si une ligne est mal formée, ignorez-la et affichez un avertissement.
