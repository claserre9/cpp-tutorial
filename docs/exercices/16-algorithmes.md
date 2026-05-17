# Exercices — Chapitre 16 : Algorithmes et ranges

Ces exercices couvrent les algorithmes STL (`<algorithm>`), les ranges C++20 (`<ranges>`), les vues paresseuses et la programmation fonctionnelle avec les algorithmes.

---

## Exercice 1 — Pipeline avec ranges ⭐⭐

**Objectif :** Composer des vues ranges pour transformer des données de manière déclarative.

Partez d'un vecteur d'entiers de 1 à 100 et construisez des pipelines :

```cpp
std::vector<int> nombres(100);
std::iota(nombres.begin(), nombres.end(), 1); // 1..100
```

**Pipelines à implémenter :**

1. Les carrés des nombres impairs inférieurs à 50 :
   ```
   filter(impair) | filter(<50) | transform(carré) → [1, 9, 25, ...]
   ```

2. Les 5 premiers multiples de 7 en ordre décroissant.

3. La somme des nombres divisibles par 3 ou par 5 jusqu'à 1000 (Problème d'Euler #1).

4. Les nombres premiers entre 2 et 100 (en utilisant un prédicat).

**Syntaxe attendue (C++20 ranges) :**
```cpp
auto resultat = nombres
    | std::views::filter([](int n){ return n % 2 != 0; })
    | std::views::transform([](int n){ return n * n; })
    | std::views::take(10);
```

---

## Exercice 2 — Algorithme personnalisé ⭐⭐

**Objectif :** Écrire des algorithmes génériques compatibles avec la STL.

Implémentez ces algorithmes qui ne font pas partie de la STL standard :

```cpp
// Aplatit un vecteur de vecteurs en un seul vecteur
template<typename T>
std::vector<T> aplatir(const std::vector<std::vector<T>>& vvec);

// Groupe les éléments consécutifs identiques
template<typename T>
std::vector<std::pair<T, int>> encoder_longueur(const std::vector<T>& v);
// [1,1,2,3,3,3] → [(1,2),(2,1),(3,3)]

// Fenêtre glissante : retourne toutes les sous-séquences de taille k
template<typename T>
std::vector<std::vector<T>> fenetres(const std::vector<T>& v, int k);

// Partition stable préservant l'ordre relatif dans chaque groupe
template<typename T, typename Key>
std::map<Key, std::vector<T>> grouper_par(
    const std::vector<T>& v,
    std::function<Key(const T&)> extracteur_cle);
```

**Tests :**
```cpp
aplatir({{1,2},{3,4},{5}})   → {1,2,3,4,5}
encoder_longueur({1,1,2,3,3})→ {(1,2),(2,1),(3,2)}
fenetres({1,2,3,4,5}, 3)    → {{1,2,3},{2,3,4},{3,4,5}}
```

---

## Exercice 3 — Statistiques sur conteneurs ⭐⭐⭐

**Objectif :** Utiliser les algorithmes STL pour des calculs statistiques.

Créez un template de fonction qui calcule des statistiques complètes sur n'importe quel conteneur d'éléments numériques :

```cpp
template<typename Container>
struct Statistiques {
    using T = typename Container::value_type;
    T minimum;
    T maximum;
    double moyenne;
    double variance;
    double ecart_type;
    T mediane;
    std::map<T, int> frequences;
};

template<typename Container>
Statistiques<Container> calculer_stats(Container v); // Copie intentionnelle
```

**Utilisez exclusivement les algorithmes STL :**
- `std::min_element`, `std::max_element`
- `std::accumulate` (ou `std::reduce`)
- `std::sort` (pour la médiane)
- `std::transform`
- `std::inner_product`

**Test avec des données réelles :** Lisez un fichier de notes et calculez les statistiques.

---

## Exercice 4 — Chaîne de transformation fonctionnelle ⭐⭐⭐

**Objectif :** Construire un pipeline de traitement de données avec des fonctions d'ordre supérieur.

```cpp
// map, filter, reduce génériques
template<typename T, typename U>
std::vector<U> map_fn(const std::vector<T>& v, std::function<U(const T&)> f);

template<typename T>
std::vector<T> filter_fn(const std::vector<T>& v, std::function<bool(const T&)> pred);

template<typename T, typename Acc>
Acc reduce_fn(const std::vector<T>& v, Acc initial,
              std::function<Acc(Acc, const T&)> f);

// Composition de fonctions
template<typename F, typename G>
auto composer(F f, G g) {
    return [f, g](auto x) { return f(g(x)); };
}
```

**Application :** Traitez une liste de transactions bancaires :
- Filtrez les transactions > 100 €
- Convertissez en euros nets (après taxe de 20%)
- Groupez par catégorie
- Calculez le total par catégorie

---

## Exercice 5 — Opérations ensemblistes ⭐⭐⭐⭐⭐

**Objectif :** Maîtriser les algorithmes ensemblistes et les comprendre en profondeur.

Implémentez sans utiliser les algorithmes STL correspondants (utilisez uniquement `std::sort`) :

```cpp
// Union de deux ensembles triés
template<typename T>
std::vector<T> mon_union(std::vector<T> a, std::vector<T> b);

// Intersection
template<typename T>
std::vector<T> mon_intersection(const std::vector<T>& a, const std::vector<T>& b);

// Différence (a - b : éléments dans a mais pas dans b)
template<typename T>
std::vector<T> ma_difference(const std::vector<T>& a, const std::vector<T>& b);

// Différence symétrique
template<typename T>
std::vector<T> difference_symetrique(const std::vector<T>& a, const std::vector<T>& b);
```

**Application — Analyse de réseaux sociaux :**
```
Alice suit : {Bob, Chloé, David, Eva}
Bob suit   : {Alice, Chloé, Frank}

Amis communs d'Alice et Bob : intersection → {Chloé}
Suggestions pour Alice : Bob suit mais pas Alice → {Frank}
```

Puis comparez vos implémentations avec `std::set_union`, `std::set_intersection`, etc. en termes de performance.

**Bonus :** Implémentez un `BloomFilter` probabiliste avec `std::bitset` pour tester rapidement l'appartenance à un ensemble.
