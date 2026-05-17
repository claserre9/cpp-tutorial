# Exercices — Chapitre 20 : Lambdas et foncteurs

## Exercice 1 ⭐ — Trier par critère

Triez ce vecteur de paires par le second élément en ordre décroissant en utilisant une lambda :

```cpp
std::vector<std::pair<std::string, int>> scores = {
    {"Alice", 85}, {"Bob", 92}, {"Charlie", 78}, {"Diana", 95}
};
// Trier par score décroissant
```

## Exercice 2 ⭐⭐ — Système d'événements

Implémentez un système d'événements simple avec `std::function` :

```cpp
class BoutonUI {
    std::vector<std::function<void()>> onClic;
    std::vector<std::function<void(int, int)>> onSurvol;
public:
    void ajouterClic(std::function<void()> cb) { onClic.push_back(cb); }
    void ajouterSurvol(std::function<void(int,int)> cb) { onSurvol.push_back(cb); }
    void cliquer() { for (auto& f : onClic) f(); }
    void survoler(int x, int y) { for (auto& f : onSurvol) f(x, y); }
};
```

Créez un bouton, abonnez 3 gestionnaires différents, puis simulez des clics et survols.

## Exercice 3 ⭐⭐⭐ — Foncteur statistique

Créez un foncteur `Statistiques` qui accumule des valeurs et peut calculer moyenne, min, max :

```cpp
struct Statistiques {
    int count = 0;
    double sum = 0;
    double min_val = std::numeric_limits<double>::max();
    double max_val = std::numeric_limits<double>::lowest();

    void operator()(double val);
    double moyenne() const;
    double min() const { return min_val; }
    double max() const { return max_val; }
};
```

Utilisez-le avec `std::for_each` sur un vecteur de 20 valeurs aléatoires.

## Exercice 4 ⭐⭐⭐⭐ — Pipeline de transformations

Implémentez une classe `Pipeline` qui chaîne des transformations :

```cpp
template<typename T>
class Pipeline {
    std::vector<std::function<T(T)>> etapes;
public:
    Pipeline& ajouter(std::function<T(T)> fn) {
        etapes.push_back(fn);
        return *this; // chaining
    }
    T executer(T val) const {
        for (const auto& fn : etapes) val = fn(val);
        return val;
    }
};
```

Créez un pipeline de traitement numérique : doubler → ajouter 10 → mettre au carré → soustraire 1. Testez avec 5 valeurs.

## Exercice 5 ⭐⭐⭐⭐⭐ — Memoïsation générique

Implémentez une fonction `memoize` qui prend une fonction et retourne une version mémoïsée :

```cpp
template<typename R, typename... Args>
auto memoize(std::function<R(Args...)> fn) {
    std::map<std::tuple<Args...>, R> cache;
    return [fn, cache](Args... args) mutable -> R {
        auto key = std::make_tuple(args...);
        if (auto it = cache.find(key); it != cache.end())
            return it->second;
        return cache[key] = fn(args...);
    };
}
```

Testez avec fibonacci mémoïsé et une fonction coûteuse à 2 arguments. Mesurez le gain de temps.
