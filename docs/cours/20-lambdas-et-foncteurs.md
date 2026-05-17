# Chapitre 20 — Lambdas et foncteurs

## Table des matières
1. [Syntaxe des lambdas](#syntaxe-des-lambdas)
2. [Captures](#captures)
3. [Lambdas génériques](#lambdas-génériques)
4. [std::function](#stdfunction)
5. [Foncteurs](#foncteurs)
6. [Lambdas avec la STL](#lambdas-avec-la-stl)

---

## Syntaxe des lambdas

```
[capture](paramètres) mutable -> type_retour { corps }
```

```cpp
#include <iostream>

int main() {
    // Lambda minimal
    auto bonjour = []() { std::cout << "Bonjour\n"; };
    bonjour();

    // Avec paramètres
    auto additionner = [](int a, int b) { return a + b; };
    std::cout << additionner(3, 4) << "\n"; // 7

    // Type de retour explicite
    auto diviser = [](double a, double b) -> double {
        if (b == 0) return 0;
        return a / b;
    };

    // Invocation immédiate (IIFE)
    int n = [](int x) { return x * x; }(7); // 49

    // mutable — capturer par valeur mais modifier la copie
    int compteur = 0;
    auto inc = [compteur]() mutable { return ++compteur; };
    std::cout << inc() << " " << inc() << "\n"; // 1 2
    std::cout << compteur << "\n"; // 0 — original non modifié
}
```

---

## Captures

```cpp
#include <iostream>
#include <vector>

int main() {
    int x = 10, y = 20;
    std::vector<int> v = {1, 2, 3};

    // Capture par valeur — copie au moment de la définition
    auto f1 = [x]() { return x; };       // capture x
    auto f2 = [=]() { return x + y; };   // capture tout par valeur
    x = 99;
    std::cout << f1() << "\n"; // 10 — copie de l'ancien x

    // Capture par référence — accès live
    auto f3 = [&x]() { x++; };
    auto f4 = [&]() { x++; y++; };    // capture tout par référence

    f3(); std::cout << x << "\n"; // 100

    // Capture mixte
    auto f5 = [=, &y]() { return x + y; }; // x par val, y par réf
    auto f6 = [&, x]()  { y += x; };       // y par réf, x par val

    // Capture de this (dans une méthode)
    struct Obj {
        int val = 42;
        auto getLambda() {
            return [this]() { return val; };    // capture this
            // return [*this]() { return val; }; // copie de l'objet (C++17)
        }
    };
}
```

---

## Lambdas génériques

C++14 : paramètres `auto`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    // Lambda générique
    auto max_val = [](auto a, auto b) { return a > b ? a : b; };
    std::cout << max_val(3, 5) << "\n";         // int
    std::cout << max_val(3.14, 2.71) << "\n";   // double
    std::cout << max_val('a', 'z') << "\n";     // char

    // Lambda variadic (C++20)
    auto somme = []<typename... Ts>(Ts... args) { return (args + ...); };
    std::cout << somme(1, 2, 3, 4) << "\n"; // 10

    // Trier par critère personnalisé
    std::vector<std::pair<int,std::string>> v = {{3,"c"},{1,"a"},{2,"b"}};
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
}
```

---

## std::function

Wrapper qui peut contenir n'importe quel callable.

```cpp
#include <iostream>
#include <functional>
#include <vector>
#include <map>

int additionner(int a, int b) { return a + b; }

int main() {
    // Stocker différents callables
    std::function<int(int,int)> f;

    f = additionner;
    std::cout << f(3, 4) << "\n"; // 7

    f = [](int a, int b) { return a * b; };
    std::cout << f(3, 4) << "\n"; // 12

    // Vérifier si vide
    f = nullptr;
    if (!f) std::cout << "Vide\n";

    // Dispatch table
    std::map<char, std::function<int(int,int)>> ops = {
        {'+', [](int a, int b){ return a+b; }},
        {'-', [](int a, int b){ return a-b; }},
        {'*', [](int a, int b){ return a*b; }},
    };
    std::cout << ops['+'](10, 3) << "\n"; // 13

    // Callback
    void enregistrer(std::function<void(int)> callback);
}
```

> **Coût :** `std::function` implique une indirection et peut allouer dynamiquement. Pour la performance critique, préférez les templates.

---

## Foncteurs

Un foncteur est un objet qui surcharge `operator()`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

// Foncteur simple
struct Multiplier {
    int facteur;
    Multiplier(int f) : facteur(f) {}
    int operator()(int x) const { return x * facteur; }
};

// Foncteur stateful
struct Compteur {
    int count = 0;
    void operator()(int) { count++; }
};

int main() {
    Multiplier triple(3);
    std::cout << triple(5) << "\n"; // 15

    std::vector<int> v = {1, 2, 3, 4, 5};

    // Transformer avec foncteur
    std::transform(v.begin(), v.end(), v.begin(), Multiplier(2));
    for (int x : v) std::cout << x << " "; // 2 4 6 8 10
    std::cout << "\n";

    // Foncteur stateful avec for_each
    Compteur c;
    c = std::for_each(v.begin(), v.end(), c);
    std::cout << "Compté : " << c.count << "\n"; // 5

    // Foncteurs STL prédéfinis
    std::sort(v.begin(), v.end(), std::greater<int>()); // tri décroissant
}
```

### Avantages foncteurs vs lambdas

| | Foncteur | Lambda |
|-|----------|--------|
| Réutilisable | Oui (classe nommée) | Non |
| Testable unitairement | Oui | Difficile |
| Héritage | Oui | Non |
| Syntaxe | Verbeux | Concis |

---

## Lambdas avec la STL

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

int main() {
    std::vector<int> v = {5, 1, 8, 3, 9, 2, 7, 4, 6};

    // Trier
    std::sort(v.begin(), v.end());

    // Filtrer (partition)
    auto pairs = std::partition(v.begin(), v.end(), [](int x){ return x%2==0; });

    // Trouver
    auto it = std::find_if(v.begin(), v.end(), [](int x){ return x > 5; });

    // Transformer
    std::vector<int> carres(v.size());
    std::transform(v.begin(), v.end(), carres.begin(), [](int x){ return x*x; });

    // Accumuler
    int produit = std::accumulate(v.begin(), v.end(), 1, [](int acc, int x){ return acc*x; });

    // Compter
    int nb_pairs = std::count_if(v.begin(), v.end(), [](int x){ return x%2==0; });

    // Effacer les éléments impairs (erase-remove idiom)
    v.erase(std::remove_if(v.begin(), v.end(), [](int x){ return x%2!=0; }), v.end());

    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}
```

---

## Récursion avec lambda

```cpp
#include <iostream>
#include <functional>

int main() {
    // Lambda récursive via std::function
    std::function<int(int)> fact = [&fact](int n) -> int {
        return n <= 1 ? 1 : n * fact(n-1);
    };
    std::cout << fact(10) << "\n"; // 3628800

    // C++23 : déduire soi-même avec "deducing this"
    // auto fact2 = [](this auto& self, int n) -> int { ... };
}
```
