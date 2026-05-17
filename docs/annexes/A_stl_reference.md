# Annexe A — Référence STL

## Conteneurs séquentiels

| Conteneur | Accès | Insertion début | Insertion fin | Insertion milieu | Recherche |
|-----------|-------|-----------------|----------------|------------------|-----------|
| `vector<T>` | O(1) | O(n) | O(1) amorti | O(n) | O(n) |
| `deque<T>` | O(1) | O(1) | O(1) | O(n) | O(n) |
| `list<T>` | O(n) | O(1) | O(1) | O(1)* | O(n) |
| `forward_list<T>` | O(n) | O(1) | — | O(1)* | O(n) |
| `array<T,N>` | O(1) | — | — | — | O(n) |

*avec itérateur valide

## Conteneurs associatifs ordonnés (arbre rouge-noir)

| Conteneur | Recherche | Insertion | Suppression |
|-----------|-----------|-----------|-------------|
| `map<K,V>` | O(log n) | O(log n) | O(log n) |
| `set<T>` | O(log n) | O(log n) | O(log n) |
| `multimap<K,V>` | O(log n) | O(log n) | O(log n) |
| `multiset<T>` | O(log n) | O(log n) | O(log n) |

## Conteneurs associatifs non-ordonnés (table de hachage)

| Conteneur | Recherche moy. | Recherche pire | Insertion moy. |
|-----------|----------------|----------------|----------------|
| `unordered_map<K,V>` | O(1) | O(n) | O(1) |
| `unordered_set<T>` | O(1) | O(n) | O(1) |

## Adaptateurs de conteneurs

| Adaptateur | Conteneur sous-jacent | Opérations |
|------------|----------------------|------------|
| `stack<T>` | `deque` (par défaut) | push, pop, top |
| `queue<T>` | `deque` (par défaut) | push, pop, front, back |
| `priority_queue<T>` | `vector` (par défaut) | push, pop, top |

## Algorithmes STL courants

### Non-modifiants

```cpp
#include <algorithm>

// Recherche
auto it = std::find(begin, end, val);
auto it = std::find_if(begin, end, pred);
auto it = std::find_if_not(begin, end, pred);
bool b  = std::binary_search(begin, end, val); // trié requis

// Comptage
auto n = std::count(begin, end, val);
auto n = std::count_if(begin, end, pred);

// Vérifications
bool b = std::any_of(begin, end, pred);
bool b = std::all_of(begin, end, pred);
bool b = std::none_of(begin, end, pred);

// Min/Max
auto it = std::min_element(begin, end);
auto it = std::max_element(begin, end);
auto [lo, hi] = std::minmax_element(begin, end);
```

### Modifiants

```cpp
// Copie
std::copy(src_begin, src_end, dst_begin);
std::copy_if(src_begin, src_end, dst_begin, pred);
std::copy_n(src_begin, n, dst_begin);

// Transformation
std::transform(begin, end, dst, fn);
std::transform(begin1, end1, begin2, dst, fn2); // 2 sources

// Remplacement
std::replace(begin, end, old_val, new_val);
std::replace_if(begin, end, pred, new_val);
std::fill(begin, end, val);
std::generate(begin, end, gen);

// Suppression
auto new_end = std::remove(begin, end, val);
auto new_end = std::remove_if(begin, end, pred);
// Suivi de : v.erase(new_end, v.end());

// Unique (doublons consécutifs)
auto new_end = std::unique(begin, end);
```

### Tri

```cpp
std::sort(begin, end);
std::sort(begin, end, comp);
std::stable_sort(begin, end);
std::partial_sort(begin, middle, end);
std::nth_element(begin, nth, end);

// Recherche dans trié
auto it   = std::lower_bound(begin, end, val);
auto it   = std::upper_bound(begin, end, val);
auto [lo,hi] = std::equal_range(begin, end, val);
```

### Numérique

```cpp
#include <numeric>

auto sum  = std::accumulate(begin, end, init);
auto sum  = std::accumulate(begin, end, init, op);
auto res  = std::inner_product(b1, e1, b2, init);
std::partial_sum(begin, end, dst);
std::adjacent_difference(begin, end, dst);
std::iota(begin, end, start_val); // 0,1,2,3,...
```

## Smart pointers

| Type | Propriété | Copie | Déplacement | Cas d'usage |
|------|-----------|-------|-------------|-------------|
| `unique_ptr<T>` | Exclusive | Non | Oui | Propriétaire unique |
| `shared_ptr<T>` | Partagée | Oui | Oui | Propriété partagée |
| `weak_ptr<T>` | Aucune | Oui | Oui | Observer sans posséder |

```cpp
// Création
auto u = std::make_unique<T>(args...);
auto s = std::make_shared<T>(args...);
std::weak_ptr<T> w = s;

// Accès
*u, u->membre, u.get()
s.use_count(), s.unique()
w.lock()      // → shared_ptr ou nullptr
w.expired()   // → bool
```

## Itérateurs — catégories

| Catégorie | Opérations | Exemples |
|-----------|-----------|---------|
| Input | ++, *, == | istream_iterator |
| Output | ++, * (écriture) | ostream_iterator |
| Forward | Input + multipass | forward_list::iterator |
| Bidirectionnel | Forward + -- | list::iterator |
| Accès aléatoire | Bidirec. + +, -, [] | vector::iterator |
| Contiguous (C++17) | Accès aléatoire + contigu | vector, array |
