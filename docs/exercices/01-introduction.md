# Exercices — Chapitre 1 : Introduction au C++

Ces exercices vous permettent de prendre en main la compilation et l'écriture de vos premiers programmes C++. Chaque exercice s'appuie sur les notions vues dans le cours : structure d'un programme, `#include`, `main()`, `std::cout` et `std::cin`.

---

## Exercice 1 — Bonjour, Monde ! ⭐

**Objectif :** Écrire et compiler votre tout premier programme C++.

Écrivez un programme qui affiche exactement les trois lignes suivantes :

```
Bonjour, Monde !
Je programme en C++.
C'est parti !
```

**Contraintes :**
- Utilisez `std::cout` pour chaque ligne.
- Terminez chaque ligne avec `std::endl` ou `"\n"`.
- Le programme doit compiler sans avertissement avec :

```bash
g++ -std=c++20 -Wall -Wextra ex01.cpp -o ex01
```

**Starter code :**

```cpp
#include <iostream>

int main() {
    // Votre code ici
    return 0;
}
```

---

## Exercice 2 — Plusieurs sorties formatées ⭐⭐

**Objectif :** Maîtriser l'affichage de différents types de données.

Écrivez un programme qui affiche une petite fiche d'identité en utilisant des valeurs codées en dur (pas encore de variables) :

```
=== Fiche d'identité ===
Nom    : Dupont
Prénom : Marie
Age    : 28
Ville  : Lyon
```

Puis, sur une nouvelle ligne, affichez le résultat de deux calculs :

```
2 + 3 = 5
10 / 4 = 2.5
```

**Exigences :**
- `2 + 3 = 5` doit afficher le résultat calculé par C++, pas la chaîne `"5"`.
- `10 / 4 = 2.5` doit afficher `2.5` (pensez au type des opérandes).

---

## Exercice 3 — Salutation personnalisée ⭐⭐

**Objectif :** Lire une entrée utilisateur avec `std::cin`.

Écrivez un programme qui :
1. Affiche `Entrez votre prénom : `
2. Lit le prénom saisi par l'utilisateur
3. Affiche `Bonjour, <prénom> ! Bienvenue en C++.`

**Exemple d'exécution :**

```
Entrez votre prénom : Alice
Bonjour, Alice ! Bienvenue en C++.
```

**Bonus :** Demandez ensuite l'âge et affichez `Vous avez X ans.`

**Starter code :**

```cpp
#include <iostream>
#include <string>

int main() {
    std::string prenom;
    std::cout << "Entrez votre prénom : ";
    // Complétez ici
    return 0;
}
```

---

## Exercice 4 — Art ASCII ⭐⭐⭐

**Objectif :** Construire un affichage élaboré avec `std::cout`.

Affichez un sapin de Noël en art ASCII d'au moins 7 étages, suivi d'un tronc, comme ci-dessous :

```
       *
      ***
     *****
    *******
   *********
  ***********
 *************
***************
      |||
      |||
```

**Exigences :**
- Le sapin doit être centré (utilisez des espaces).
- Chaque étage est plus large de 2 étoiles que le précédent.
- Le tronc fait 2 lignes de `|||` centré sous la pointe.
- N'utilisez **aucune boucle** (elles seront vues au chapitre 6) — écrivez chaque ligne manuellement.

**Réflexion :** Comment changer facilement la hauteur du sapin sans modifier beaucoup de lignes ?

---

## Exercice 5 — Calculatrice de voyage ⭐⭐⭐⭐

**Objectif :** Combiner entrées/sorties et calculs arithmétiques.

Écrivez un programme de calcul de coût de voyage qui :
1. Demande la distance en kilomètres (entier)
2. Demande la consommation du véhicule en litres/100 km (décimal)
3. Demande le prix du carburant en €/litre (décimal)
4. Demande le nombre de passagers (entier)

Puis affiche :

```
=== Résumé du voyage ===
Distance         : 450 km
Consommation     : 6.5 L/100km
Prix carburant   : 1.85 €/L
Carburant total  : 29.25 L
Coût total       : 54.11 €
Coût par pers.   : 13.53 €
```

**Exigences :**
- Utilisez `double` pour tous les calculs intermédiaires.
- Affichez les euros avec exactement 2 décimales (`std::fixed` et `std::setprecision(2)` de `<iomanip>`).
- Gérez correctement le cas où le nombre de passagers est 0 (affichez `N/A` à la place du coût par personne).

**Starter code :**

```cpp
#include <iostream>
#include <iomanip>
#include <string>

int main() {
    int distance_km, nb_passagers;
    double conso_l100, prix_litre;

    // Lire les données
    // ...

    // Calculer
    // ...

    // Afficher
    std::cout << std::fixed << std::setprecision(2);
    // ...

    return 0;
}
```
