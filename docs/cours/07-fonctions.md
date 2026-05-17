# Chapitre 7 — Fonctions

## Table des matières
1. [Déclaration et définition](#déclaration-et-définition)
2. [Passage de paramètres](#passage-de-paramètres)
3. [Valeurs de retour](#valeurs-de-retour)
4. [Valeurs par défaut et surcharge](#valeurs-par-défaut-et-surcharge)
5. [Récursion](#récursion)
6. [Fonctions inline et constexpr](#fonctions-inline-et-constexpr)
7. [Pointeurs de fonctions et std::function](#pointeurs-de-fonctions-et-stdfunction)

---

## Déclaration et définition

```cpp
// Déclaration (prototype) — dans un .h ou avant l'utilisation
int additionner(int a, int b);

// Définition
int additionner(int a, int b) {
    return a + b;
}
```

```cpp
#include <iostream>

// Prototype
double moyenne(double a, double b, double c);

int main() {
    std::cout << moyenne(10, 20, 30) << "\n"; // 20
}

// Définition après main — possible grâce au prototype
double moyenne(double a, double b, double c) {
    return (a + b + c) / 3.0;
}
```

---

## Passage de paramètres

### Par valeur — copie

```cpp
void doubler(int x) {
    x *= 2; // ne modifie pas l'original
}

int main() {
    int n = 5;
    doubler(n);
    // n vaut toujours 5
}
```

### Par référence — modification de l'original

```cpp
void echanger(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main() {
    int x = 1, y = 2;
    echanger(x, y);
    // x == 2, y == 1
}
```

### Par référence constante — lecture efficace sans copie

```cpp
#include <string>
#include <iostream>

// Ne pas copier une grosse chaîne — passer par const-ref
void afficher(const std::string& s) {
    std::cout << s << "\n";
}
```

### Par pointeur (style C, éviter en C++ moderne)

```cpp
void incrementer(int* p) {
    if (p) (*p)++;
}
```

> **Règle :** Passez les types primitifs par valeur, les grands objets par `const&`, et utilisez `&` uniquement si vous devez modifier l'argument.

---

## Valeurs de retour

### Retour simple

```cpp
int factorielle(int n) {
    if (n <= 1) return 1;
    return n * factorielle(n - 1);
}
```

### Retours multiples avec `std::pair` et `std::tuple`

```cpp
#include <tuple>
#include <string>

// Retourner min et max simultanément
std::pair<int,int> minmax(int a, int b) {
    return (a < b) ? std::make_pair(a, b) : std::make_pair(b, a);
}

// Avec structured bindings (C++17)
int main() {
    auto [petit, grand] = minmax(5, 3);
    // petit == 3, grand == 5

    // Tuple pour 3 valeurs ou plus
    auto stats = [](auto v) -> std::tuple<double,double,double> {
        double sum = 0, min = v[0], max = v[0];
        for (auto x : v) { sum += x; if(x<min) min=x; if(x>max) max=x; }
        return {sum/v.size(), min, max};
    };
}
```

### `[[nodiscard]]` — forcer la prise en compte du retour

```cpp
[[nodiscard]] int lireFichier(const std::string& nom);

int main() {
    lireFichier("test.txt"); // Warning : retour ignoré
    int res = lireFichier("test.txt"); // OK
}
```

---

## Valeurs par défaut et surcharge

### Paramètres par défaut

```cpp
#include <iostream>

void afficherLigne(int largeur = 40, char c = '-') {
    for (int i = 0; i < largeur; i++) std::cout << c;
    std::cout << "\n";
}

int main() {
    afficherLigne();        // 40 tirets
    afficherLigne(20);      // 20 tirets
    afficherLigne(10, '='); // 10 égaux
}
```

> **Attention :** Les valeurs par défaut doivent être à droite. On ne peut pas avoir un paramètre sans défaut après un avec défaut.

### Surcharge de fonctions

```cpp
#include <iostream>
#include <string>

void afficher(int n) {
    std::cout << "entier : " << n << "\n";
}

void afficher(double d) {
    std::cout << "réel : " << d << "\n";
}

void afficher(const std::string& s) {
    std::cout << "chaîne : " << s << "\n";
}

int main() {
    afficher(42);        // afficher(int)
    afficher(3.14);      // afficher(double)
    afficher("bonjour"); // afficher(const string&)
}
```

### Règles de résolution de surcharge

Le compilateur choisit en cherchant la correspondance exacte, puis les conversions implicites, puis les conversions élargissantes.

```cpp
void f(int);
void f(double);

f(3);    // f(int) — exact
f(3.0);  // f(double) — exact
f('a');  // f(int) — promotion char → int
```

---

## Récursion

### Récursion simple — factorielle

```cpp
long long factorielle(int n) {
    if (n <= 1) return 1;           // cas de base
    return n * factorielle(n - 1); // appel récursif
}
```

### Récursion terminale (tail recursion)

```cpp
// Non-terminale : multiplication après appel
long long fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n-1);
}

// Terminale : l'appel est la dernière opération
long long fact_tail(int n, long long acc = 1) {
    if (n <= 1) return acc;
    return fact_tail(n-1, n * acc);
}
```

### Fibonacci — itératif vs récursif

```cpp
#include <iostream>

// Récursif — exponentiel O(2^n), inefficace !
long long fib_rec(int n) {
    if (n <= 1) return n;
    return fib_rec(n-1) + fib_rec(n-2);
}

// Itératif — linéaire O(n)
long long fib_it(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    for (int i = 0; i <= 10; i++)
        std::cout << "fib(" << i << ") = " << fib_it(i) << "\n";
}
```

### Recherche binaire récursive

```cpp
int recherche_binaire(const int* arr, int bas, int haut, int cible) {
    if (bas > haut) return -1;
    int milieu = bas + (haut - bas) / 2;
    if (arr[milieu] == cible) return milieu;
    if (arr[milieu] < cible) return recherche_binaire(arr, milieu+1, haut, cible);
    return recherche_binaire(arr, bas, milieu-1, cible);
}
```

---

## Fonctions inline et constexpr

### `inline` — suggestion d'expansion au site d'appel

```cpp
inline int carre(int x) { return x * x; }
```

> Le compilateur ignore souvent `inline` et décide lui-même. Le vrai rôle de `inline` en pratique : autoriser la définition dans plusieurs unités de traduction.

### `constexpr` — évaluation à la compilation

```cpp
#include <iostream>

constexpr int puissance(int base, int exp) {
    if (exp == 0) return 1;
    return base * puissance(base, exp - 1);
}

int main() {
    constexpr int p = puissance(2, 10); // calculé à la compilation
    static_assert(p == 1024);
    std::cout << p << "\n";

    // Aussi utilisable à l'exécution
    int b;
    std::cin >> b;
    std::cout << puissance(b, 3) << "\n";
}
```

---

## Pointeurs de fonctions et std::function

### Pointeur de fonction (style C)

```cpp
#include <iostream>

int additionner(int a, int b) { return a + b; }
int multiplier(int a, int b) { return a * b; }

int appliquer(int (*op)(int,int), int x, int y) {
    return op(x, y);
}

int main() {
    std::cout << appliquer(additionner, 3, 4) << "\n"; // 7
    std::cout << appliquer(multiplier, 3, 4) << "\n";  // 12

    // Tableau de fonctions
    int (*ops[])(int,int) = {additionner, multiplier};
    for (auto f : ops) std::cout << f(3, 4) << "\n";
}
```

### `std::function` — wrapper universel (C++11)

```cpp
#include <iostream>
#include <functional>
#include <vector>

int main() {
    // Peut stocker fonctions, lambdas, foncteurs
    std::function<int(int,int)> op;

    op = [](int a, int b) { return a + b; };
    std::cout << op(3, 4) << "\n"; // 7

    // Vecteur de fonctions
    std::vector<std::function<int(int,int)>> operations = {
        [](int a, int b) { return a + b; },
        [](int a, int b) { return a * b; },
        [](int a, int b) { return a - b; },
    };

    for (auto& f : operations)
        std::cout << f(10, 3) << "\n";
}
```

---

## Récapitulatif

| Mode de passage | Copie ? | Modification | Usage |
|----------------|---------|--------------|-------|
| Par valeur `T` | Oui | Non (original intact) | Petits types (int, double) |
| Par const-ref `const T&` | Non | Non | Lire de gros objets |
| Par référence `T&` | Non | Oui | Modifier l'argument |
| Par pointeur `T*` | Non | Oui (si non const) | Héritage C, paramètre optionnel (nullptr) |
