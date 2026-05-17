# Exercices — Chapitre 5 : Structures de contrôle

Ces exercices portent sur `if/else if/else`, `switch/case`, l'opérateur ternaire et la logique conditionnelle. Vous apprendrez à structurer la prise de décision dans vos programmes.

---

## Exercice 1 — Classificateur de notes ⭐

**Objectif :** Utiliser `if/else if/else` pour catégoriser une valeur.

Lisez une note entre 0 et 20 et affichez la mention correspondante avec un message d'encouragement.

**Table des mentions :**

| Plage       | Mention        | Message                          |
|-------------|----------------|----------------------------------|
| < 0 ou > 20 | Invalide       | Note hors plage !                |
| 0 – 9.99    | Insuffisant    | Beaucoup de travail à fournir.   |
| 10 – 11.99  | Passable       | La moyenne est atteinte.         |
| 12 – 13.99  | Assez bien     | Bon travail, continuez !         |
| 14 – 15.99  | Bien           | Très bon résultat !              |
| 16 – 17.99  | Très bien      | Excellent travail !              |
| 18 – 20     | Félicitations  | Parfait, bravo !                 |

**Exemple d'exécution :**
```
Entrez votre note : 15.5
Mention : Bien
Très bon résultat !
```

---

## Exercice 2 — FizzBuzz enrichi ⭐⭐

**Objectif :** Combiner conditions multiples et opérateur modulo.

Demandez un entier N à l'utilisateur. Pour chaque nombre de 1 à N, affichez :
- `FizzBuzzBang` si divisible par 3, 5 et 7
- `FizzBuzz` si divisible par 3 et 5
- `FizzBang` si divisible par 3 et 7
- `BuzzBang` si divisible par 5 et 7
- `Fizz` si divisible seulement par 3
- `Buzz` si divisible seulement par 5
- `Bang` si divisible seulement par 7
- Le nombre lui-même sinon

**Exemple pour N = 21 :**
```
1 2 Fizz 4 Buzz Fizz Bang 8 Fizz Buzz 11 Fizz 13 Bang FizzBuzz 16 17 Fizz 19 Buzz FizzBang
```

**Contrainte :** Faites-le avec des `if/else if/else` (pas encore de boucle `for` — utilisez une boucle `while` ou notez que les boucles sont au chapitre 6 et attendez).

*Note : Pour cet exercice, vous pouvez anticiper l'utilisation d'une boucle simple, ou afficher seulement pour un seul nombre donné par l'utilisateur.*

---

## Exercice 3 — Année bissextile ⭐⭐

**Objectif :** Enchaîner des conditions logiques complexes.

Une année est bissextile si :
- Elle est divisible par 4 **ET**
- Pas divisible par 100, **OU** divisible par 400

Écrivez un programme qui lit une année et détermine si elle est bissextile. Affichez aussi le nombre de jours dans chaque mois pour cette année.

**Exemple :**
```
Entrez une année : 2024
2024 est une année bissextile.

Calendrier 2024 :
Janvier   : 31 jours
Février   : 29 jours
Mars      : 31 jours
...
Décembre  : 31 jours
Total     : 366 jours
```

**Exigences :**
- Utilisez des variables `const int` pour les jours de chaque mois.
- Gérez les années invalides (≤ 0).

---

## Exercice 4 — Pierre-Feuille-Ciseaux ⭐⭐⭐

**Objectif :** Utiliser `switch/case` et la logique de jeu.

Implémentez le jeu Pierre-Feuille-Ciseaux contre l'ordinateur.

**Déroulement :**
1. L'utilisateur entre `P` (Pierre), `F` (Feuille) ou `C` (Ciseaux).
2. L'ordinateur choisit aléatoirement (utilisez `std::rand() % 3`).
3. Affichez les choix et le résultat.

**Exemple :**
```
Pierre (P), Feuille (F) ou Ciseaux (C) ? P
Vous     : Pierre
Ordi     : Ciseaux
Résultat : Vous gagnez ! Pierre coupe les Ciseaux.
```

**Exigences :**
- Utilisez `switch` pour interpréter le choix du joueur.
- Utilisez `switch` (ou `if`) pour déterminer le gagnant.
- Gérez les entrées invalides.
- Utilisez `std::srand(std::time(nullptr))` pour randomiser.

**Starter code :**

```cpp
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    char choix_joueur;
    std::cout << "Pierre (P), Feuille (F) ou Ciseaux (C) ? ";
    std::cin >> choix_joueur;

    int choix_ordi = std::rand() % 3; // 0=Pierre, 1=Feuille, 2=Ciseaux

    // Déterminez et affichez le résultat
    return 0;
}
```

---

## Exercice 5 — Menu interactif avec switch ⭐⭐⭐⭐⭐

**Objectif :** Construire un menu complet avec validation et sous-menus.

Créez un gestionnaire de contacts simplifié (en mémoire, sans boucle persistante — juste une action par exécution) avec le menu suivant :

```
=== Gestionnaire de contacts ===
1. Ajouter un contact
2. Afficher tous les contacts
3. Rechercher un contact
4. Supprimer un contact
5. Statistiques
0. Quitter

Votre choix : _
```

**Implémentation :**
- Stockez jusqu'à 10 contacts dans un tableau de structures `Contact { string nom; string tel; string email; }`.
- Utilisez un `switch` principal pour router vers chaque fonctionnalité.
- Chaque case doit être une fonction séparée (anticipez le chapitre 7 ou intégrez directement).
- Validez toutes les entrées (numéro invalide, contact inexistant, liste pleine).

**Fonctionnalités :**
- **Ajouter** : vérifie que le nom n'existe pas déjà.
- **Afficher** : tableau formaté ou message "Aucun contact".
- **Rechercher** : par nom (insensible à la casse).
- **Supprimer** : par numéro dans la liste affichée.
- **Statistiques** : nombre de contacts, contacts avec email, contacts avec téléphone.

*Note : Le programme gère une seule action puis s'arrête — la boucle de menu sera vue au chapitre 6.*
