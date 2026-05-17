# Chapitre 16 — STL : Algorithmes

## Table des matières

1. [Principes généraux](#1-principes-généraux)
2. [Algorithmes non-modifiants](#2-algorithmes-non-modifiants)
3. [Algorithmes modifiants](#3-algorithmes-modifiants)
4. [Algorithmes de tri et de recherche](#4-algorithmes-de-tri-et-de-recherche)
5. [Algorithmes numériques](#5-algorithmes-numériques)
6. [Ranges C++20 et views](#6-ranges-c20-et-views)
7. [Exercices](#7-exercices)

---

## 1. Principes généraux

La bibliothèque d'algorithmes `<algorithm>` et `<numeric>` fournit plus de 100 algorithmes génériques travaillant sur des **plages** (ranges) définies par deux itérateurs `[debut, fin)`.

```cpp
// Structure typique d'un algorithme STL :
//   ResultatType algorithme(IterateurDebut debut,
//                           IterateurFin   fin,
//                           [Predicat      p],
//                           [AutresParams  ...]);

#include <algorithm>
#include <vector>
#include <iostream>

std::vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};

// Les lambdas sont les prédicats les plus courants depuis C++11
auto estPair = [](int x){ return x % 2 == 0; };

auto it = std::find_if(v.begin(), v.end(), estPair);
if (it != v.end())
    std::cout << "Premier pair : " << *it << "\n"; // 4
```

> **Principe** : Les algorithmes STL ne connaissent pas les conteneurs — ils travaillent uniquement avec des itérateurs. Cela les rend génériques et réutilisables.

---

## 2. Algorithmes non-modifiants

Ces algorithmes lisent la plage sans la modifier.

### find, find_if, find_if_not

```cpp
#include <algorithm>
#include <vector>
#include <string>

std::vector<int> v = {1, 3, 5, 7, 2, 4, 6};

// Cherche la valeur exacte
auto it1 = std::find(v.begin(), v.end(), 5);         // itérateur sur 5

// Cherche avec prédicat
auto it2 = std::find_if(v.begin(), v.end(),
                        [](int x){ return x > 4; }); // premier > 4 : 5

// Cherche le premier qui ne satisfait pas
auto it3 = std::find_if_not(v.begin(), v.end(),
                             [](int x){ return x % 2 != 0; }); // 2 (premier pair)

// Vérifier si trouvé
if (it1 != v.end())
    std::cout << "Trouvé : " << *it1 << "\n";
```

### count, count_if

```cpp
std::vector<int> notes = {12, 15, 9, 18, 12, 14, 9};

int nb12  = std::count(notes.begin(), notes.end(), 12);       // 2
int nbSup = std::count_if(notes.begin(), notes.end(),
                           [](int n){ return n >= 15; });      // 2 (15, 18)
```

### any_of, all_of, none_of

```cpp
std::vector<int> v = {2, 4, 6, 8, 10};

bool tousPositifs = std::all_of(v.begin(), v.end(),
                                [](int x){ return x > 0; });   // true

bool auMoinsUnNegatif = std::any_of(v.begin(), v.end(),
                                    [](int x){ return x < 0; }); // false

bool aucunNul = std::none_of(v.begin(), v.end(),
                             [](int x){ return x == 0; });     // true
```

### search, search_n

```cpp
std::vector<int> haystack = {1, 2, 3, 4, 5, 3, 4, 5};
std::vector<int> needle   = {3, 4, 5};

// Cherche une sous-séquence
auto it = std::search(haystack.begin(), haystack.end(),
                      needle.begin(),   needle.end());
// it pointe sur le premier 3 (index 2)

// Cherche N occurrences consécutives de la valeur
auto it2 = std::search_n(haystack.begin(), haystack.end(),
                         2, 3); // 2 fois la valeur 3 (non trouvé ici)
```

### for_each, for_each_n

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};

// for_each retourne le prédicat (utile pour accumuler un état)
int somme = 0;
std::for_each(v.begin(), v.end(), [&somme](int x){ somme += x; });

// for_each_n (C++17) : s'arrête après n éléments
std::for_each_n(v.begin(), 3, [](int& x){ x *= 2; });
// v = {2, 4, 6, 4, 5}
```

### equal, mismatch

```cpp
std::vector<int> a = {1, 2, 3, 4};
std::vector<int> b = {1, 2, 9, 4};

bool sontEgaux = std::equal(a.begin(), a.end(), b.begin()); // false

auto [it_a, it_b] = std::mismatch(a.begin(), a.end(), b.begin());
std::cout << "Divergent en : " << *it_a << " vs " << *it_b << "\n";
// Divergent en : 3 vs 9
```

---

## 3. Algorithmes modifiants

Ces algorithmes transforment les éléments de la plage.

### copy, copy_if, copy_n

```cpp
#include <algorithm>
#include <vector>
#include <iterator>

std::vector<int> src = {1, 2, 3, 4, 5, 6, 7, 8};
std::vector<int> dest;

// copy — copie tous les éléments
std::copy(src.begin(), src.end(), std::back_inserter(dest));

// copy_if — copie selon prédicat
std::vector<int> pairs;
std::copy_if(src.begin(), src.end(), std::back_inserter(pairs),
             [](int x){ return x % 2 == 0; });
// pairs = {2, 4, 6, 8}

// copy_n — copie les n premiers
std::vector<int> premiers3(3);
std::copy_n(src.begin(), 3, premiers3.begin());
// premiers3 = {1, 2, 3}
```

### move

```cpp
std::vector<std::string> source = {"alpha", "beta", "gamma"};
std::vector<std::string> cible(3);

// Déplace les strings (source devient invalide après)
std::move(source.begin(), source.end(), cible.begin());
// cible = {"alpha", "beta", "gamma"}
// source = {"", "", ""} (état valide mais indéfini)
```

### transform

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
std::vector<int> result(v.size());

// Transformation unaire
std::transform(v.begin(), v.end(), result.begin(),
               [](int x){ return x * x; });
// result = {1, 4, 9, 16, 25}

// Transformation binaire (deux plages sources)
std::vector<int> a = {1, 2, 3};
std::vector<int> b = {10, 20, 30};
std::vector<int> sum(3);

std::transform(a.begin(), a.end(), b.begin(), sum.begin(),
               [](int x, int y){ return x + y; });
// sum = {11, 22, 33}
```

### replace, replace_if

```cpp
std::vector<int> v = {1, 2, 3, 2, 4, 2};

std::replace(v.begin(), v.end(), 2, 99);
// v = {1, 99, 3, 99, 4, 99}

std::replace_if(v.begin(), v.end(),
                [](int x){ return x > 50; }, 0);
// v = {1, 0, 3, 0, 4, 0}
```

### fill, fill_n, generate, generate_n

```cpp
std::vector<int> v(5);

std::fill(v.begin(), v.end(), 42);
// v = {42, 42, 42, 42, 42}

std::fill_n(v.begin(), 3, 0);
// v = {0, 0, 0, 42, 42}

// generate avec un état (compteur)
int compteur = 0;
std::generate(v.begin(), v.end(), [&compteur]{ return compteur++; });
// v = {0, 1, 2, 3, 4}

// Nombres aléatoires
#include <random>
std::mt19937 rng(42);
std::uniform_int_distribution<int> dist(1, 100);
std::generate(v.begin(), v.end(), [&]{ return dist(rng); });
```

### remove, remove_if, erase-remove idiom

> **Attention** : `std::remove` ne supprime pas les éléments — il les déplace vers la fin et retourne un itérateur "nouvelle fin".

```cpp
std::vector<int> v = {1, 2, 3, 2, 4, 2, 5};

// remove retourne le nouvel "end logique"
auto new_end = std::remove(v.begin(), v.end(), 2);
// v contient maintenant : {1, 3, 4, 5, ?, ?, ?} — les ? sont indéfinis

// Idiome erase-remove pour vraiment supprimer
v.erase(new_end, v.end());
// v = {1, 3, 4, 5}

// En une ligne (idiome classique)
std::vector<int> w = {1, 2, 3, 2, 4};
w.erase(std::remove_if(w.begin(), w.end(),
                       [](int x){ return x % 2 == 0; }),
        w.end());
// w = {1, 3}

// C++20 : std::erase et std::erase_if (plus simple)
std::erase(v, 3);                              // supprime toutes les valeurs 3
std::erase_if(v, [](int x){ return x > 3; }); // supprime si > 3
```

### unique

```cpp
std::vector<int> v = {1, 1, 2, 2, 2, 3, 1, 1};

// unique supprime les doublons CONSÉCUTIFS — trier d'abord si besoin
std::sort(v.begin(), v.end());
v.erase(std::unique(v.begin(), v.end()), v.end());
// v = {1, 2, 3}
```

### reverse, rotate

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};

std::reverse(v.begin(), v.end());
// v = {5, 4, 3, 2, 1}

std::rotate(v.begin(), v.begin() + 2, v.end());
// v = {3, 2, 1, 5, 4} (rotation : l'élément v[2] devient le premier)
```

---

## 4. Algorithmes de tri et de recherche

### sort et stable_sort

```cpp
#include <algorithm>
#include <vector>

std::vector<int> v = {5, 3, 1, 4, 2};

std::sort(v.begin(), v.end());                       // croissant — O(n log n)
std::sort(v.begin(), v.end(), std::greater<int>());  // décroissant

// Tri par critère personnalisé
struct Personne { std::string nom; int age; };
std::vector<Personne> gens = {{"Bob", 30}, {"Alice", 25}, {"Carol", 35}};

std::sort(gens.begin(), gens.end(),
          [](const Personne& a, const Personne& b){
              return a.age < b.age; // tri par âge croissant
          });

// stable_sort : préserve l'ordre relatif des éléments égaux — O(n log² n)
std::stable_sort(gens.begin(), gens.end(),
                 [](const Personne& a, const Personne& b){
                     return a.nom < b.nom; // tri par nom
                 });
```

### partial_sort et nth_element

```cpp
std::vector<int> v = {5, 1, 4, 2, 3};

// partial_sort : trie seulement les k premiers éléments
std::partial_sort(v.begin(), v.begin() + 3, v.end());
// Les 3 premiers sont triés : {1, 2, 3, ?, ?}

// nth_element : place l'élément qui serait en position n si trié
std::vector<int> w = {5, 1, 4, 2, 3};
std::nth_element(w.begin(), w.begin() + 2, w.end());
// w[2] est la médiane (3), les éléments < 3 sont avant, > 3 après
// Ordre des autres non garanti
```

### Recherche dans une plage triée

```cpp
std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

// binary_search : O(log n) — retourne bool
bool present = std::binary_search(v.begin(), v.end(), 7); // true

// lower_bound : premier élément >= valeur
auto lb = std::lower_bound(v.begin(), v.end(), 5);
std::cout << "lower_bound(5) = " << *lb << "\n";  // 5

// upper_bound : premier élément > valeur
auto ub = std::upper_bound(v.begin(), v.end(), 5);
std::cout << "upper_bound(5) = " << *ub << "\n";  // 6

// equal_range : paire (lower_bound, upper_bound)
auto [lo, hi] = std::equal_range(v.begin(), v.end(), 5);
std::cout << "Nombre d'occurrences de 5 : " << (hi - lo) << "\n"; // 1

// Utilisation pour insérer en maintenant l'ordre trié
std::vector<int> trié = {1, 3, 5, 7};
auto pos = std::lower_bound(trié.begin(), trié.end(), 4);
trié.insert(pos, 4); // {1, 3, 4, 5, 7}
```

### min, max, minmax, clamp

```cpp
std::vector<int> v = {3, 1, 4, 1, 5, 9};

auto it_max = std::max_element(v.begin(), v.end()); // itérateur sur 9
auto it_min = std::min_element(v.begin(), v.end()); // itérateur sur 1

auto [min_it, max_it] = std::minmax_element(v.begin(), v.end());

// Sur des valeurs directes
int m = std::max(3, 7);           // 7
int c = std::clamp(15, 0, 10);    // 10 (borne à [0,10])
```

---

## 5. Algorithmes numériques

### accumulate

```cpp
#include <numeric>
#include <vector>

std::vector<int> v = {1, 2, 3, 4, 5};

int somme = std::accumulate(v.begin(), v.end(), 0);     // 15
int produit = std::accumulate(v.begin(), v.end(), 1,
                               std::multiplies<int>());  // 120

// Avec opération personnalisée
std::string concat = std::accumulate(v.begin(), v.end(),
    std::string(""),
    [](std::string acc, int x){
        return acc + std::to_string(x) + " ";
    });
// concat = "1 2 3 4 5 "
```

### inner_product

```cpp
std::vector<int> a = {1, 2, 3};
std::vector<int> b = {4, 5, 6};

// Produit scalaire : 1*4 + 2*5 + 3*6 = 32
int dot = std::inner_product(a.begin(), a.end(), b.begin(), 0);

// Avec opérations personnalisées (ex : sum of absolute differences)
int sad = std::inner_product(a.begin(), a.end(), b.begin(), 0,
    std::plus<int>(),
    [](int x, int y){ return std::abs(x - y); });
```

### partial_sum et adjacent_difference

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
std::vector<int> result(5);

// Sommes cumulées : 1, 3, 6, 10, 15
std::partial_sum(v.begin(), v.end(), result.begin());

// Différences successives : 1, 1, 1, 1, 1
std::adjacent_difference(v.begin(), v.end(), result.begin());
// (v[0], v[1]-v[0], v[2]-v[1], ...)
```

### iota

```cpp
std::vector<int> v(10);
std::iota(v.begin(), v.end(), 0); // {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
std::iota(v.begin(), v.end(), 1); // {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}
```

---

## 6. Ranges C++20 et views

La bibliothèque Ranges (`<ranges>`) modernise la STL avec :
- Des algorithmes prenant le **conteneur directement** (pas de begin/end explicite).
- Des **vues** (views) qui sont des transformations paresseuses composables.
- L'opérateur `|` pour le chaînage de vues (style pipeline).

### Algorithmes de ranges

```cpp
#include <ranges>
#include <algorithm>
#include <vector>
#include <iostream>

std::vector<int> v = {5, 3, 1, 4, 2};

// Pas besoin de begin/end !
std::ranges::sort(v);                          // Tri croissant
std::ranges::sort(v, std::greater{});          // Tri décroissant

auto it = std::ranges::find(v, 3);             // Recherche
bool ok = std::ranges::binary_search(v, 4);   // Recherche binaire

std::vector<int> dest;
std::ranges::copy(v, std::back_inserter(dest));
```

### Views : transformations paresseuses

```cpp
#include <ranges>
#include <vector>
#include <iostream>

std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

// filter : vue paresseuse — aucun calcul n'est fait ici
auto pairs = v | std::views::filter([](int x){ return x % 2 == 0; });

// transform : transformation paresseuse
auto carres = v | std::views::transform([](int x){ return x * x; });

// Chaînage : paires carres des 4 premiers
auto pipeline = v
    | std::views::filter([](int x){ return x % 2 == 0; })
    | std::views::transform([](int x){ return x * x; })
    | std::views::take(3);

for (int x : pipeline) {
    std::cout << x << " "; // 4 16 36
}
```

### Views disponibles

```cpp
namespace views = std::views;

// take / drop
auto premiers3 = v | views::take(3);       // {1, 2, 3}
auto apres3    = v | views::drop(3);       // {4, 5, ...}

// take_while / drop_while
auto petits = v | views::take_while([](int x){ return x < 5; });

// reverse
auto inverse = v | views::reverse;         // {10, 9, ..., 1}

// iota (génération)
auto naturels = views::iota(1, 11);        // {1, 2, 3, ..., 10}
auto infini   = views::iota(0);            // {0, 1, 2, ...} (infini !)

// join (aplatissement)
std::vector<std::vector<int>> nested = {{1,2},{3,4},{5,6}};
auto plat = nested | views::join;          // {1, 2, 3, 4, 5, 6}

// zip (C++23)
// auto paires = views::zip(a, b);         // {{a[0],b[0]}, {a[1],b[1]}, ...}

// Matérialiser une vue en vector
auto result = v | views::filter([](int x){ return x % 3 == 0; })
                | std::ranges::to<std::vector>(); // C++23
// Avant C++23 :
std::vector<int> result_cpp20;
std::ranges::copy(pipeline, std::back_inserter(result_cpp20));
```

### Comparaison : style STL classique vs Ranges

```cpp
// Objectif : trouver la somme des carrés des nombres pairs <= 20

std::vector<int> nums(20);
std::iota(nums.begin(), nums.end(), 1);

// Style classique
std::vector<int> pairs;
std::copy_if(nums.begin(), nums.end(), std::back_inserter(pairs),
             [](int x){ return x % 2 == 0; });
int somme_classique = 0;
for (int p : pairs) somme_classique += p * p;

// Style Ranges — plus lisible, pas d'allocation intermédiaire
int somme_ranges = 0;
for (int x : nums | std::views::filter([](int x){ return x % 2 == 0; })
                  | std::views::transform([](int x){ return x * x; })) {
    somme_ranges += x;
}
```

---

## 7. Exercices

### Exercice 1 — Pipeline de traitement de données
Soit un `vector<string>` de noms. Construisez un pipeline ranges qui :
1. Filtre les noms de longueur >= 5.
2. Les transforme en majuscules.
3. Trie le résultat.
4. Prend les 3 premiers.

### Exercice 2 — Statistiques
Écrivez des fonctions calculant la moyenne, la variance et la médiane d'un `vector<double>` en utilisant les algorithmes STL (`accumulate`, `nth_element`, `partial_sort`).

### Exercice 3 — Algorithme personnalisé
Implémentez `zip_transform(v1, v2, func)` qui applique `func(v1[i], v2[i])` pour chaque paire d'éléments et retourne un `vector`. Utilisez `std::transform`.

### Exercice 4 — Recherche dichotomique personnalisée
Créez un `map<int, std::string>` de 10 000 entrées. Mesurez avec `<chrono>` le temps de 100 000 recherches avec `find()`, `lower_bound()` et `binary_search()`.

---

*Chapitre suivant : [17 — Exceptions](17-exceptions.md)*
