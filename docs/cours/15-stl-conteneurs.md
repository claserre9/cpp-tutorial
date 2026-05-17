# Chapitre 15 — STL : Conteneurs

## Table des matières

1. [Complexité algorithmique (Big-O)](#1-complexité-algorithmique-big-o)
2. [Conteneurs séquentiels](#2-conteneurs-séquentiels)
3. [Conteneurs associatifs ordonnés](#3-conteneurs-associatifs-ordonnés)
4. [Conteneurs non ordonnés (hash)](#4-conteneurs-non-ordonnés-hash)
5. [Adaptateurs de conteneurs](#5-adaptateurs-de-conteneurs)
6. [Choisir le bon conteneur](#6-choisir-le-bon-conteneur)
7. [Itérateurs — 5 catégories](#7-itérateurs--5-catégories)
8. [Exercices](#8-exercices)

---

## 1. Complexité algorithmique (Big-O)

La notation **Big-O** décrit la croissance du temps d'exécution (ou de la mémoire) d'un algorithme en fonction de la taille de l'entrée `n`, dans le pire cas.

```
O(1)       — Constant       : accès par index dans vector
O(log n)   — Logarithmique  : recherche dans un arbre équilibré (map, set)
O(n)       — Linéaire       : parcours d'une liste
O(n log n) — Quasilinéaire  : std::sort
O(n²)      — Quadratique    : tri par insertion naïf
O(2^n)     — Exponentiel    : problèmes NP-difficiles

Croissance comparée (n = 1 000 000) :
┌────────────┬────────────────────┐
│ O(1)       │ 1 opération        │
│ O(log n)   │ ~20 opérations     │
│ O(n)       │ 1 000 000          │
│ O(n log n) │ ~20 000 000        │
│ O(n²)      │ 10^12 (infaisable) │
└────────────┴────────────────────┘
```

### Complexité amortie

Certaines opérations sont parfois coûteuses mais rarement : on parle de **complexité amortie**. Exemple : `push_back` sur `vector` est O(1) amorti, bien qu'une réallocation soit O(n) occasionnellement.

---

## 2. Conteneurs séquentiels

Les conteneurs séquentiels maintiennent un ordre linéaire défini par l'utilisateur.

### std::vector

Le conteneur le plus utilisé en C++. Tableau dynamique contigu en mémoire.

```cpp
#include <vector>
#include <iostream>

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};

    // Accès
    std::cout << v[2]      << "\n"; // 3 (pas de vérification)
    std::cout << v.at(2)   << "\n"; // 3 (lève std::out_of_range si hors limites)
    std::cout << v.front() << "\n"; // 1
    std::cout << v.back()  << "\n"; // 5

    // Modification
    v.push_back(6);       // O(1) amorti
    v.pop_back();         // O(1)
    v.insert(v.begin() + 2, 99); // O(n) — décale les éléments suivants
    v.erase(v.begin() + 2);      // O(n)

    // Taille et capacité
    std::cout << "size = "     << v.size()     << "\n"; // éléments réels
    std::cout << "capacity = " << v.capacity() << "\n"; // capacité allouée

    // Réserver à l'avance (évite les réallocations)
    v.reserve(100);
    v.shrink_to_fit(); // libère la capacité excédentaire

    // emplace_back : construit directement (plus efficace pour les objets)
    std::vector<std::pair<int,int>> paires;
    paires.emplace_back(1, 2);   // construit pair{1,2} sur place
    paires.push_back({3, 4});    // construit puis déplace
}
```

**Complexités vector :**
| Opération | Complexité |
|-----------|-----------|
| Accès index | O(1) |
| push_back / pop_back | O(1) amorti |
| insert / erase (milieu) | O(n) |
| Recherche (find) | O(n) |

### std::deque

File double (double-ended queue). Permet l'insertion/suppression en O(1) aux deux extrémités.

```cpp
#include <deque>

std::deque<int> d = {3, 4, 5};
d.push_front(2);  // O(1) — contrairement à vector
d.push_back(6);   // O(1)
d.pop_front();    // O(1)
d.pop_back();     // O(1)

// Accès par index en O(1) (mais plus lent que vector en pratique)
std::cout << d[0] << "\n";
```

> **Inconvénient** : La mémoire n'est pas contiguë (blocs de blocs). Moins bon pour le cache que vector.

### std::list

Liste doublement chaînée. Insertion/suppression en O(1) n'importe où si on a l'itérateur.

```cpp
#include <list>

std::list<int> l = {1, 2, 3, 4, 5};

// Insertion en milieu en O(1) si on a l'itérateur
auto it = std::find(l.begin(), l.end(), 3);
l.insert(it, 99);   // insère avant 3

l.remove(99);       // supprime toutes les occurrences de 99
l.sort();           // tri intrinsèque (stable)
l.unique();         // supprime les doublons consécutifs
l.merge(l2);        // fusionne deux listes triées
l.splice(it, l2);   // déplace des éléments sans copie
```

> **Conseil** : Évitez std::list sauf si vous avez besoin de stabilité des itérateurs et d'insertions/suppressions fréquentes en milieu de liste. La mauvaise localité de cache la rend souvent plus lente que vector même pour ces opérations.

### std::forward_list

Liste simplement chaînée. Plus légère que `list` (1 pointeur par noeud au lieu de 2), mais accès seulement vers l'avant.

```cpp
#include <forward_list>

std::forward_list<int> fl = {1, 2, 3};
fl.push_front(0);
fl.insert_after(fl.begin(), 99); // insère après le premier élément
fl.remove_if([](int x){ return x % 2 == 0; }); // supprime les pairs
```

### std::array

Tableau de taille fixe connue à la compilation. Pas d'allocation dynamique.

```cpp
#include <array>

std::array<int, 5> a = {1, 2, 3, 4, 5};

std::cout << a.size()  << "\n";  // 5 (constexpr)
std::cout << a.front() << "\n";  // 1
std::cout << a.back()  << "\n";  // 5

// Entièrement compatible STL (sort, find, etc.)
std::sort(a.begin(), a.end());

// Passage à une fonction C (données contiguës)
void* ptr = a.data();
```

**Comparaison séquentiels :**
| | vector | deque | list | forward_list | array |
|---|--------|-------|------|--------------|-------|
| Accès index | O(1) | O(1) | O(n) | O(n) | O(1) |
| Insert début | O(n) | O(1) | O(1) | O(1) | N/A |
| Insert fin | O(1)* | O(1) | O(1) | O(1) | N/A |
| Insert milieu | O(n) | O(n) | O(1)† | O(1)† | N/A |
| Mémoire | Contiguë | Blocs | Chaînée | Chaînée | Contiguë |

*amorti, †avec itérateur

---

## 3. Conteneurs associatifs ordonnés

Ces conteneurs maintiennent leurs éléments triés et utilisent un arbre rouge-noir (généralement) pour offrir des opérations en O(log n).

### std::map

Dictionnaire clé-valeur trié par clé. Chaque clé est unique.

```cpp
#include <map>
#include <string>
#include <iostream>

std::map<std::string, int> ages = {
    {"Alice", 30},
    {"Bob",   25},
    {"Carol", 35}
};

// Accès et insertion
ages["David"] = 28;          // O(log n) — crée l'entrée si absente
ages.at("Alice");            // O(log n) — lève std::out_of_range si absent
ages.insert({"Eve", 22});    // O(log n)
ages.emplace("Frank", 40);   // O(log n) — construit sur place

// Recherche
auto it = ages.find("Bob");  // O(log n)
if (it != ages.end()) {
    std::cout << it->first << " : " << it->second << "\n";
}

// Suppression
ages.erase("Carol");         // O(log n)

// Parcours (trié par clé)
for (const auto& [nom, age] : ages) { // structured bindings C++17
    std::cout << nom << " -> " << age << "\n";
}
```

### Comparateur personnalisé

```cpp
// Trier les clés en ordre décroissant
std::map<int, std::string, std::greater<int>> decroissant;
decroissant[3] = "trois";
decroissant[1] = "un";
decroissant[2] = "deux";
// Itération : 3, 2, 1

// Comparateur sur struct personnalisée
struct Personne { std::string nom; int age; };

struct CompareParAge {
    bool operator()(const Personne& a, const Personne& b) const {
        return a.age < b.age;
    }
};

std::set<Personne, CompareParAge> parAge;
```

### std::set

Ensemble de clés uniques triées.

```cpp
#include <set>

std::set<int> s = {5, 3, 1, 4, 2};
// Itération : 1, 2, 3, 4, 5 (trié automatiquement)

s.insert(3);  // Ignoré, 3 est déjà présent
s.count(3);   // Renvoie 1 ou 0 (présence/absence)

// Bornes
auto it_low  = s.lower_bound(3); // Itérateur sur le premier >= 3
auto it_high = s.upper_bound(3); // Itérateur sur le premier > 3
```

### std::multimap et std::multiset

Permettent des clés dupliquées :

```cpp
#include <map>

std::multimap<std::string, int> notes = {
    {"Alice", 15},
    {"Alice", 17},  // Autorisé !
    {"Bob",   12}
};

// Récupérer toutes les entrées d'une clé
auto [debut, fin] = notes.equal_range("Alice");
for (auto it = debut; it != fin; ++it) {
    std::cout << it->second << "\n"; // 15, 17
}

std::cout << notes.count("Alice") << "\n"; // 2
```

---

## 4. Conteneurs non ordonnés (hash)

Les conteneurs `unordered_*` utilisent une table de hachage. Opérations en O(1) moyen, O(n) pire cas.

### std::unordered_map

```cpp
#include <unordered_map>

std::unordered_map<std::string, int> compteur;

std::vector<std::string> mots = {"le", "chat", "le", "chien", "chat"};
for (const auto& mot : mots) {
    ++compteur[mot]; // Crée avec valeur 0 si absent
}

for (const auto& [mot, compte] : compteur) {
    std::cout << mot << ": " << compte << "\n";
}

// Paramètres de la table de hachage
std::cout << compteur.bucket_count()   << "\n"; // Nombre de buckets
std::cout << compteur.load_factor()    << "\n"; // Éléments / buckets
std::cout << compteur.max_load_factor()<< "\n"; // Seuil de rehachage

compteur.reserve(1000); // Préparer pour 1000 éléments (évite rehachages)
```

### Hash function personnalisée

```cpp
#include <functional>

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// Hasher personnalisé
struct PointHash {
    std::size_t operator()(const Point& p) const {
        // Combinaison de hash standard
        auto h1 = std::hash<int>{}(p.x);
        auto h2 = std::hash<int>{}(p.y);
        return h1 ^ (h2 * 2654435761ULL); // FNV-inspired mixing
    }
};

std::unordered_map<Point, std::string, PointHash> carte;
carte[{0, 0}] = "origine";
carte[{1, 0}] = "droite";
```

### std::unordered_set

```cpp
#include <unordered_set>

std::unordered_set<int> vu;
std::vector<int> source = {1, 2, 2, 3, 1, 4};
std::vector<int> uniques;

for (int x : source) {
    if (vu.insert(x).second) { // insert() renvoie {it, bool}
        uniques.push_back(x);
    }
}
// uniques = {1, 2, 3, 4}
```

**Comparaison map/unordered_map :**
| | map | unordered_map |
|---|-----|---------------|
| Accès | O(log n) | O(1) moyen |
| Insertion | O(log n) | O(1) moyen |
| Itération | Trié | Non déterministe |
| Pire cas | O(log n) | O(n) |
| Mémoire | Plus faible | Plus élevée |
| Clé requiert | operator< | std::hash + operator== |

---

## 5. Adaptateurs de conteneurs

Les adaptateurs restreignent l'interface d'un conteneur sous-jacent.

### std::stack

LIFO (Last In, First Out). Basé sur `deque` par défaut.

```cpp
#include <stack>

std::stack<int> pile;
pile.push(1);
pile.push(2);
pile.push(3);

std::cout << pile.top() << "\n"; // 3
pile.pop();
std::cout << pile.top() << "\n"; // 2

// Changer le conteneur sous-jacent
std::stack<int, std::vector<int>> pileVec; // utilise vector
```

### std::queue

FIFO (First In, First Out). Basé sur `deque` par défaut.

```cpp
#include <queue>

std::queue<std::string> file;
file.push("premier");
file.push("deuxième");
file.push("troisième");

while (!file.empty()) {
    std::cout << file.front() << "\n"; // premier, deuxième, troisième
    file.pop();
}
```

### std::priority_queue

File de priorité. L'élément le plus grand (par défaut) est toujours au sommet.

```cpp
#include <queue>
#include <vector>

// Max-heap (par défaut)
std::priority_queue<int> pq;
pq.push(30);
pq.push(10);
pq.push(20);

while (!pq.empty()) {
    std::cout << pq.top() << " "; // 30 20 10
    pq.pop();
}

// Min-heap avec greater<T>
std::priority_queue<int, std::vector<int>, std::greater<int>> minPQ;
minPQ.push(30);
minPQ.push(10);
minPQ.push(20);
// Ordre d'extraction : 10 20 30

// Priorité sur struct personnalisée
struct Tache {
    int priorite;
    std::string nom;
    bool operator<(const Tache& other) const {
        return priorite < other.priorite; // plus grande priorité = au sommet
    }
};

std::priority_queue<Tache> taches;
taches.push({3, "Haute priorité"});
taches.push({1, "Basse priorité"});
taches.push({2, "Priorité moyenne"});
```

---

## 6. Choisir le bon conteneur

```
Tableau de décision :

Besoin de...                          | Conteneur recommandé
--------------------------------------|----------------------
Accès par index rapide, données       |
contiguës, usage général              | vector
                                      |
Insertion/suppression rapide aux      |
deux extrémités                       | deque
                                      |
Insertion/suppression rapide en       |
milieu, stabilité des itérateurs      | list
                                      |
Taille connue à la compilation,       |
pas d'allocation dynamique            | array
                                      |
Clé-valeur, itération triée,          |
performances prévisibles              | map
                                      |
Clé-valeur, accès rapide, ordre       |
non important                         | unordered_map
                                      |
Unicité, appartenance rapide (trié)   | set
                                      |
Unicité, appartenance rapide (hash)   | unordered_set
                                      |
Clés dupliquées                       | multimap / multiset
                                      |
Interface LIFO                        | stack (adapte vector)
                                      |
Interface FIFO                        | queue (adapte deque)
                                      |
Élément max/min toujours accessible   | priority_queue
```

> **Règle d'or** : En cas de doute, commencez avec `std::vector`. C'est presque toujours le choix optimal grâce à la localité de cache, même pour des opérations qui semblent plus efficaces sur d'autres structures.

---

## 7. Itérateurs — 5 catégories

Les itérateurs sont une abstraction sur les pointeurs permettant de parcourir n'importe quel conteneur avec une interface uniforme.

```
Hiérarchie des catégories (C++17 et antérieur) :

InputIterator ──┐
                ├──► ForwardIterator ──► BidirectionalIterator ──► RandomAccessIterator
OutputIterator ─┘

C++20 ajoute : ContiguousIterator (données contiguës en mémoire)
```

### Tableau des catégories

| Catégorie | Opérations | Exemples |
|-----------|-----------|---------|
| Input | ++, *, == (lecture une fois) | std::istream_iterator |
| Output | ++, * (écriture une fois) | std::ostream_iterator |
| Forward | ++, *, == (multi-passes) | std::forward_list::iterator |
| Bidirectional | Forward + -- | std::list::iterator, std::map::iterator |
| Random Access | Bi + +n, -n, [], < | std::vector::iterator, std::deque::iterator |
| Contiguous (C++20) | Random + mémoire contiguë | std::vector::iterator (aussi) |

### Utilisation des itérateurs

```cpp
#include <vector>
#include <list>
#include <algorithm>
#include <iostream>

int main() {
    std::vector<int> v = {5, 3, 1, 4, 2};

    // Itérateurs classiques
    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }

    // Range-for (utilise begin()/end() en coulisse)
    for (int x : v) {
        std::cout << x << " ";
    }

    // Itérateurs inverses
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        std::cout << *it << " "; // 2 4 1 3 5
    }

    // Arithmétique sur random access iterators
    auto debut = v.begin();
    auto milieu = debut + v.size() / 2; // OK pour vector (random access)
    auto fin = v.end();

    std::sort(debut, fin);
    std::cout << "\nTrouvé 3 : " << *std::find(debut, fin, 3) << "\n";
}
```

### Itérateurs d'insertion

```cpp
#include <iterator>
#include <vector>
#include <algorithm>

std::vector<int> source = {1, 2, 3, 4, 5};
std::vector<int> dest;

// back_inserter : appelle push_back
std::copy(source.begin(), source.end(), std::back_inserter(dest));

// front_inserter : appelle push_front (pour list, deque)
std::list<int> liste;
std::copy(source.begin(), source.end(), std::front_inserter(liste));

// inserter : appelle insert à une position
std::vector<int> milieu = {10, 20};
std::copy(milieu.begin(), milieu.end(),
          std::inserter(dest, dest.begin() + 2));
```

### Itérateurs de flux

```cpp
#include <iterator>
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

// Lire depuis un flux
std::istringstream iss("1 2 3 4 5");
std::vector<int> nombres(
    std::istream_iterator<int>(iss),
    std::istream_iterator<int>()
);

// Écrire dans un flux
std::copy(nombres.begin(), nombres.end(),
          std::ostream_iterator<int>(std::cout, ", "));
// Affiche : 1, 2, 3, 4, 5,
```

---

## 8. Exercices

### Exercice 1 — Compteur de mots
Lisez un texte depuis `std::cin` mot par mot. Stockez les fréquences dans un `unordered_map<string, int>`. Affichez les 5 mots les plus fréquents (utilisez une `priority_queue`).

### Exercice 2 — Comparaison de performances
Mesurez (avec `<chrono>`) le temps d'insertion de 1 million d'entiers aléatoires dans : `vector` (avec tri final), `set`, `unordered_set`. Comparez les temps et les mémoires utilisées.

### Exercice 3 — Cache LRU
Implémentez un cache LRU (Least Recently Used) de taille N en combinant `unordered_map` (accès O(1)) et `list` (ordre d'accès, suppression O(1)).

### Exercice 4 — Itérateur personnalisé
Écrivez une classe `Range` dont les itérateurs permettent d'utiliser `for (int x : Range(1, 10))` pour parcourir 1, 2, ..., 9. L'itérateur doit satisfaire `std::input_iterator` en C++20.

---

*Chapitre suivant : [16 — STL : Algorithmes](16-stl_algorithmes.md)*
