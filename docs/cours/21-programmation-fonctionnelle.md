# Chapitre 21 — Programmation fonctionnelle

## Table des matières
1. [Paradigme fonctionnel en C++](#paradigme-fonctionnel-en-c)
2. [Fonctions pures et immuabilité](#fonctions-pures-et-immuabilité)
3. [Higher-order functions](#higher-order-functions)
4. [Map, filter, reduce](#map-filter-reduce)
5. [Currying et application partielle](#currying-et-application-partielle)
6. [Ranges C++20](#ranges-c20)

---

## Paradigme fonctionnel en C++

C++ est multi-paradigme. La programmation fonctionnelle repose sur :

- **Fonctions pures** : même entrée → même sortie, pas d'effets de bord
- **Immuabilité** : préférer `const` et ne pas muter les données
- **Composition** : combiner des fonctions simples pour créer des fonctions complexes
- **Higher-order functions** : fonctions qui prennent ou retournent des fonctions

---

## Fonctions pures et immuabilité

```cpp
#include <vector>
#include <string>
#include <algorithm>

// Fonction pure : pas de mutation, pas d'accès global
int carre(int x) { return x * x; }

// Immuabilité : const everywhere
int somme(const std::vector<int>& v) {
    int s = 0;
    for (const int x : v) s += x;
    return s;
}

// Mauvaise pratique : mutation en place
void doubler_mauvais(std::vector<int>& v) { for (auto& x : v) x *= 2; }

// Bonne pratique : retourner une nouvelle collection
std::vector<int> doubler(const std::vector<int>& v) {
    std::vector<int> res(v.size());
    std::transform(v.begin(), v.end(), res.begin(), [](int x){ return x*2; });
    return res;
}
```

---

## Higher-order functions

```cpp
#include <iostream>
#include <functional>
#include <vector>

// Prend une fonction en paramètre
template<typename T, typename F>
std::vector<T> appliquer(const std::vector<T>& v, F fn) {
    std::vector<T> res;
    res.reserve(v.size());
    for (const T& x : v) res.push_back(fn(x));
    return res;
}

// Retourne une fonction
auto creer_multiplicateur(int facteur) {
    return [facteur](int x) { return x * facteur; };
}

// Composer deux fonctions
template<typename F, typename G>
auto composer(F f, G g) {
    return [f, g](auto x) { return f(g(x)); };
}

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};

    auto triple = creer_multiplicateur(3);
    auto v_triple = appliquer(v, triple);
    for (int x : v_triple) std::cout << x << " "; // 3 6 9 12 15
    std::cout << "\n";

    auto triple_carre = composer([](int x){ return x*x; }, triple);
    std::cout << triple_carre(2) << "\n"; // (2*3)^2 = 36
}
```

---

## Map, filter, reduce

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

// MAP : transformer chaque élément
template<typename T, typename F>
auto map(const std::vector<T>& v, F fn) {
    std::vector<std::invoke_result_t<F,T>> res;
    res.reserve(v.size());
    std::transform(v.begin(), v.end(), std::back_inserter(res), fn);
    return res;
}

// FILTER : garder les éléments satisfaisant un prédicat
template<typename T, typename P>
std::vector<T> filter(const std::vector<T>& v, P pred) {
    std::vector<T> res;
    std::copy_if(v.begin(), v.end(), std::back_inserter(res), pred);
    return res;
}

// REDUCE : accumuler en une valeur
template<typename T, typename U, typename F>
U reduce(const std::vector<T>& v, U init, F fn) {
    return std::accumulate(v.begin(), v.end(), init, fn);
}

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Carrés des nombres pairs
    auto pairs   = filter(nums, [](int x){ return x % 2 == 0; });
    auto carres  = map(pairs, [](int x){ return x * x; });
    auto somme   = reduce(carres, 0, std::plus<int>{});

    std::cout << "Somme des carrés des pairs : " << somme << "\n"; // 220
}
```

---

## Currying et application partielle

```cpp
#include <iostream>
#include <functional>

// Currying : transformer f(a,b) en f(a)(b)
auto curry_add = [](int a) {
    return [a](int b) {
        return a + b;
    };
};

// Application partielle
auto add5 = curry_add(5);
// add5 est maintenant une fonction (int) -> int

template<typename F, typename A>
auto partial(F f, A a) {
    return [f, a](auto... args) {
        return f(a, args...);
    };
}

int multiplier(int a, int b) { return a * b; }

int main() {
    std::cout << curry_add(3)(4) << "\n"; // 7
    std::cout << add5(10) << "\n";         // 15
    std::cout << add5(20) << "\n";         // 25

    auto doubler = partial(multiplier, 2);
    auto tripler = partial(multiplier, 3);

    std::cout << doubler(7) << "\n"; // 14
    std::cout << tripler(7) << "\n"; // 21
}
```

---

## Ranges C++20

Les ranges permettent d'écrire des pipelines fonctionnels élégants.

```cpp
#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>
#include <numeric>

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Pipeline : filtrer pairs, doubler, prendre les 3 premiers
    auto vue = nums
        | std::views::filter([](int x){ return x % 2 == 0; })
        | std::views::transform([](int x){ return x * 2; })
        | std::views::take(3);

    for (int x : vue) std::cout << x << " "; // 4 8 12
    std::cout << "\n";

    // Lazy evaluation — rien calculé avant l'itération
    auto grands = nums
        | std::views::filter([](int x){ return x > 5; });
    // Pas encore calculé...

    // iota : générer une séquence
    auto dix = std::views::iota(1, 11)
        | std::views::transform([](int x){ return x * x; });

    for (int x : dix) std::cout << x << " "; // 1 4 9 16 25 36 49 64 81 100
    std::cout << "\n";

    // Trier et prendre les 5 premiers
    std::vector<int> v = {5, 1, 8, 3, 9, 2, 7};
    std::ranges::sort(v);
    auto cinq = v | std::views::take(5);
    for (int x : cinq) std::cout << x << " "; // 1 2 3 5 7
    std::cout << "\n";
}
```

---

## Memoïsation

Technique fonctionnelle pour cacher les résultats coûteux.

```cpp
#include <iostream>
#include <functional>
#include <map>

template<typename F>
auto memoize(F fn) {
    using Arg = int;
    using Res = decltype(fn(Arg{}));
    std::map<Arg, Res> cache;
    return [fn, cache](Arg arg) mutable -> Res {
        if (auto it = cache.find(arg); it != cache.end())
            return it->second;
        return cache[arg] = fn(arg);
    };
}

int main() {
    auto fib = memoize([](int n) -> long long {
        if (n <= 1) return n;
        // Note: appels récursifs non mémoïsés ici — exemple simplifié
        long long a = 0, b = 1;
        for (int i = 2; i <= n; i++) { long long c = a+b; a=b; b=c; }
        return b;
    });

    for (int i = 0; i <= 15; i++)
        std::cout << fib(i) << " ";
    std::cout << "\n";
}
```
