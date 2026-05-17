# Chapitre 14 — Templates

## Table des matières

1. [Templates de fonctions et déduction de type](#1-templates-de-fonctions-et-déduction-de-type)
2. [Templates de classes](#2-templates-de-classes)
3. [Paramètres non-types](#3-paramètres-non-types)
4. [Spécialisation totale et partielle](#4-spécialisation-totale-et-partielle)
5. [SFINAE et enable_if](#5-sfinae-et-enable_if)
6. [Variadic templates et parameter pack (C++11)](#6-variadic-templates-et-parameter-pack-c11)
7. [Fold expressions (C++17)](#7-fold-expressions-c17)
8. [Concepts et requires (C++20)](#8-concepts-et-requires-c20)
9. [consteval et constexpr](#9-consteval-et-constexpr)
10. [Exercices](#10-exercices)

---

## 1. Templates de fonctions et déduction de type

Les **templates** permettent d'écrire du code générique — une fonction ou une classe qui fonctionne pour n'importe quel type satisfaisant les contraintes implicites (ou explicites avec les concepts C++20).

### Syntaxe de base

```cpp
#include <iostream>

// Template de fonction — T est déduit à l'appel
template<typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    std::cout << maximum(3, 7)           << "\n"; // T = int
    std::cout << maximum(3.14, 2.72)     << "\n"; // T = double
    std::cout << maximum('a', 'z')       << "\n"; // T = char
    // maximum(3, 3.14);                           // ERREUR : ambiguïté T=int ou T=double
    std::cout << maximum<double>(3, 3.14)<< "\n"; // OK : spécification explicite
}
```

### Règles de déduction de type

Le compilateur déduit `T` depuis les arguments fournis. Les règles suivent celles de l'initialisation `auto` :

```cpp
template<typename T>
void afficher(T valeur) { /* T déduit par valeur : copie */ }

template<typename T>
void afficherRef(T& valeur) { /* T déduit comme type non-ref */ }

template<typename T>
void afficherCRef(const T& valeur) { /* T déduit, const ref */ }

template<typename T>
void afficherRRef(T&& valeur) { /* forwarding reference (voir ch. 22) */ }

int x = 42;
const int cx = x;

afficher(cx);      // T = int (const supprimé)
afficherRef(cx);   // T = const int (préserve const)
afficherCRef(cx);  // T = int (const intégré dans const T&)
```

### Instanciation implicite vs explicite

```cpp
template<typename T>
T carre(T x) { return x * x; }

// Instanciation implicite : le compilateur génère carre<int> à ce point
auto r1 = carre(5);

// Instanciation explicite : force la génération dans cette unité de compilation
template int carre<int>(int);       // définition
extern template int carre<int>(int); // déclaration (évite réinstanciation)
```

---

## 2. Templates de classes

### Stack<T> — Pile générique

```cpp
#include <vector>
#include <stdexcept>
#include <iostream>

template<typename T>
class Stack {
    std::vector<T> data_;
public:
    void push(const T& valeur) { data_.push_back(valeur); }
    void push(T&& valeur)      { data_.push_back(std::move(valeur)); }

    void pop() {
        if (data_.empty())
            throw std::underflow_error("Stack::pop() sur pile vide");
        data_.pop_back();
    }

    T& top() {
        if (data_.empty())
            throw std::underflow_error("Stack::top() sur pile vide");
        return data_.back();
    }

    const T& top() const {
        if (data_.empty())
            throw std::underflow_error("Stack::top() sur pile vide");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }
};

int main() {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    while (!s.empty()) {
        std::cout << s.top() << "\n";
        s.pop();
    }

    // Stack de strings
    Stack<std::string> ss;
    ss.push("bonjour");
    ss.push("monde");
    std::cout << ss.top() << "\n"; // monde
}
```

### Pair<K,V> — Paire générique

```cpp
template<typename K, typename V>
class Pair {
public:
    K first;
    V second;

    Pair() = default;
    Pair(K k, V v) : first(std::move(k)), second(std::move(v)) {}

    // Opérateur de comparaison (ordre lexicographique)
    bool operator<(const Pair& other) const {
        if (first != other.first) return first < other.first;
        return second < other.second;
    }

    bool operator==(const Pair& other) const {
        return first == other.first && second == other.second;
    }
};

// Fonction helper (déduction de type en C++17 avec CTAD)
template<typename K, typename V>
Pair<K, V> makePair(K k, V v) {
    return {std::move(k), std::move(v)};
}

// En C++17 : Class Template Argument Deduction (CTAD)
// Pair p{42, "hello"}; // déduit Pair<int, const char*>
```

### Méthodes définies hors de la classe

```cpp
template<typename T>
class Liste {
    struct Noeud {
        T valeur;
        Noeud* suivant = nullptr;
    };
    Noeud* tete_ = nullptr;
    std::size_t taille_ = 0;
public:
    void ajouter(const T& val);
    std::size_t taille() const { return taille_; }
    ~Liste();
};

// Définition hors classe : template<typename T> doit être répété
template<typename T>
void Liste<T>::ajouter(const T& val) {
    auto* n = new Noeud{val, tete_};
    tete_ = n;
    ++taille_;
}

template<typename T>
Liste<T>::~Liste() {
    while (tete_) {
        auto* tmp = tete_->suivant;
        delete tete_;
        tete_ = tmp;
    }
}
```

> **Astuce** : En pratique, les méthodes de classes template sont presque toujours définies dans le fichier `.h` (pas dans un `.cpp` séparé), car le compilateur a besoin du corps pour instancier.

---

## 3. Paramètres non-types

Les paramètres templates peuvent être des **valeurs** (entiers, pointeurs, références, enums) en plus des types.

```cpp
#include <array>
#include <iostream>
#include <numeric>

// Tableau de taille fixe connue à la compilation
template<typename T, std::size_t N>
class Tableau {
    T data_[N];
public:
    Tableau() : data_{} {}

    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }

    static constexpr std::size_t taille() { return N; }

    T somme() const {
        return std::accumulate(std::begin(data_), std::end(data_), T{});
    }
};

// Paramètre template template
template<template<typename, std::size_t> class Cont, typename T, std::size_t N>
void afficherContenu(const Cont<T, N>& c) {
    for (std::size_t i = 0; i < N; ++i)
        std::cout << c[i] << " ";
    std::cout << "\n";
}

int main() {
    Tableau<int, 5> t;
    t[0] = 10; t[1] = 20; t[2] = 30; t[3] = 40; t[4] = 50;
    std::cout << "Somme = " << t.somme() << "\n";       // 150
    std::cout << "Taille = " << t.taille() << "\n";     // 5

    // std::array utilise aussi un paramètre non-type
    std::array<double, 3> arr = {1.1, 2.2, 3.3};
}
```

### Paramètre non-type en C++20 : flottants et types littéraux

```cpp
// C++20 : paramètres flottants autorisés
template<double Facteur>
double multiplier(double x) { return x * Facteur; }

auto doubler = multiplier<2.0>;
auto tripler = multiplier<3.0>;

// Paramètre non-type de type classe littérale (C++20)
struct Dimension { int largeur, hauteur; };

template<Dimension D>
class Fenetre {
public:
    static constexpr int LARGEUR = D.largeur;
    static constexpr int HAUTEUR = D.hauteur;
    static constexpr int SURFACE = D.largeur * D.hauteur;
};

using FenetreFHD = Fenetre<Dimension{1920, 1080}>;
static_assert(FenetreFHD::SURFACE == 2'073'600);
```

---

## 4. Spécialisation totale et partielle

### Spécialisation totale

Permet de fournir une implémentation entièrement différente pour un jeu de types spécifiques :

```cpp
#include <iostream>
#include <cstring>

// Template général
template<typename T>
bool egal(T a, T b) {
    return a == b;
}

// Spécialisation totale pour const char*
template<>
bool egal<const char*>(const char* a, const char* b) {
    return std::strcmp(a, b) == 0;
}

int main() {
    std::cout << egal(1, 1)          << "\n"; // true (template général)
    std::cout << egal(1.0, 1.0)      << "\n"; // true (template général)
    std::cout << egal("abc", "abc")  << "\n"; // true (spécialisation totale)
}
```

### Spécialisation partielle (classes seulement)

Les fonctions ne peuvent pas être partiellement spécialisées (sauf via la surcharge). Les classes le peuvent :

```cpp
#include <type_traits>

// Template principal
template<typename T>
class TypeInfo {
public:
    static constexpr bool estPointeur = false;
    static constexpr bool estConst    = false;
};

// Spécialisation partielle pour les pointeurs
template<typename T>
class TypeInfo<T*> {
public:
    static constexpr bool estPointeur = true;
    using pointee_type = T;
};

// Spécialisation partielle pour const T
template<typename T>
class TypeInfo<const T> {
public:
    static constexpr bool estConst = true;
    using base_type = T;
};

// Spécialisation partielle pour les tableaux
template<typename T, std::size_t N>
class TypeInfo<T[N]> {
public:
    static constexpr bool estTableau = true;
    static constexpr std::size_t taille = N;
    using element_type = T;
};

int main() {
    static_assert(!TypeInfo<int>::estPointeur);
    static_assert(TypeInfo<int*>::estPointeur);
    static_assert(TypeInfo<const int>::estConst);
    static_assert(TypeInfo<double[10]>::taille == 10);
}
```

---

## 5. SFINAE et enable_if

**SFINAE** (Substitution Failure Is Not An Error) est le mécanisme par lequel, lors de la substitution d'un type dans un template, si la substitution produit une expression invalide, le template est simplement écarté de la surcharge (pas d'erreur de compilation).

```cpp
#include <type_traits>
#include <iostream>

// Version pour types intégraux
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
diviserPar2(T x) {
    return x >> 1; // décalage bit
}

// Version pour types flottants
template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
diviserPar2(T x) {
    return x / 2.0;
}

int main() {
    std::cout << diviserPar2(10)   << "\n"; // 5   (intégral)
    std::cout << diviserPar2(10.0) << "\n"; // 5.0 (flottant)
}
```

### enable_if en C++14 style

```cpp
// Syntaxe plus courte avec alias
template<typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void traiter(T val) {
    std::cout << "Entier : " << val << "\n";
}

template<typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
void traiter(T val) {
    std::cout << "Flottant : " << val << "\n";
}
```

### Détection de membres avec SFINAE

```cpp
// Détecte si T a une méthode size()
template<typename T, typename = void>
struct aTailleImpl : std::false_type {};

template<typename T>
struct aTailleImpl<T, std::void_t<decltype(std::declval<T>().size())>>
    : std::true_type {};

template<typename T>
constexpr bool aTaille = aTailleImpl<T>::value;

static_assert(aTaille<std::vector<int>>);
static_assert(!aTaille<int>);
```

> **Note C++20** : Les concepts remplacent avantageusement SFINAE avec une syntaxe beaucoup plus lisible.

---

## 6. Variadic templates et parameter pack (C++11)

Les **variadic templates** acceptent un nombre arbitraire de paramètres de types différents.

```cpp
#include <iostream>
#include <string>

// Cas de base (0 arguments)
void afficher() {
    std::cout << "\n";
}

// Cas récursif : un argument + le reste
template<typename T, typename... Args>
void afficher(T premier, Args... reste) {
    std::cout << premier;
    if constexpr (sizeof...(reste) > 0)
        std::cout << ", ";
    afficher(reste...);  // déballage récursif
}

int main() {
    afficher(1, 2.0, "trois", 'q');  // 1, 2, trois, q
    afficher("seul");                 // seul
    afficher();                       // (ligne vide)
}
```

### sizeof... — taille du pack

```cpp
template<typename... Args>
void info(Args... args) {
    std::cout << "Nombre d'arguments : " << sizeof...(args) << "\n";
    std::cout << "Types : " << sizeof...(Args) << "\n";
}
```

### Tuple et pack expansion

```cpp
#include <tuple>

// Création d'un tuple de types quelconques
template<typename... Ts>
auto creerTuple(Ts... vals) {
    return std::make_tuple(vals...);
}

// Application d'une fonction à chaque élément (C++17)
template<typename F, typename... Ts>
void pourChaque(F f, Ts... vals) {
    (f(vals), ...);  // fold expression C++17
}

int main() {
    auto t = creerTuple(1, 2.0, "trois");
    std::cout << std::get<0>(t) << "\n"; // 1

    pourChaque([](auto x){ std::cout << x << " "; }, 1, 2.0, "trois");
    // Affiche : 1 2 trois
}
```

### Forwarding parfait avec variadic

```cpp
#include <memory>

// make_unique-like : construit T avec des arguments arbitraires
template<typename T, typename... Args>
std::unique_ptr<T> fabriqueur(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}
```

---

## 7. Fold expressions (C++17)

Les **fold expressions** remplacent la récursion dans les variadic templates pour les opérateurs binaires.

```cpp
#include <iostream>

// Fold unaire gauche : ((a op b) op c) op d
template<typename... Args>
auto somme(Args... args) {
    return (... + args);           // fold gauche sur +
}

// Fold unaire droit : a op (b op (c op d))
template<typename... Args>
auto produitDroit(Args... args) {
    return (args * ...);           // fold droit sur *
}

// Fold binaire avec valeur initiale
template<typename... Args>
auto sommeAvecInit(Args... args) {
    return (0 + ... + args);       // fold binaire gauche (init = 0)
}

// Affichage avec séparateur
template<typename... Args>
void afficherSep(Args... args) {
    std::size_t i = 0;
    ((std::cout << args << (++i < sizeof...(args) ? ", " : "\n")), ...);
}

int main() {
    std::cout << somme(1, 2, 3, 4, 5) << "\n";      // 15
    std::cout << produitDroit(1, 2, 3, 4) << "\n";  // 24
    afficherSep(10, 20, 30);                          // 10, 20, 30
}
```

### Fold avec &&, || et ,

```cpp
// Tous les éléments vérifient un prédicat
template<typename... Args>
bool tousPositifs(Args... args) {
    return (... && (args > 0));
}

// Au moins un élément satisfait
template<typename... Args>
bool auMoinsUnNegatif(Args... args) {
    return (... || (args < 0));
}

int main() {
    std::cout << tousPositifs(1, 2, 3)    << "\n"; // 1 (true)
    std::cout << tousPositifs(1, -1, 3)   << "\n"; // 0 (false)
    std::cout << auMoinsUnNegatif(1, -5)  << "\n"; // 1 (true)
}
```

---

## 8. Concepts et requires (C++20)

### Définir un concept

```cpp
#include <concepts>
#include <iostream>
#include <string>

// Concept simple : T doit être additionnable
template<typename T>
concept Additionnable = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
};

// Concept composé
template<typename T>
concept Numerique = std::integral<T> || std::floating_point<T>;

// Concept avec contraintes multiples
template<typename T>
concept Conteneur = requires(T c) {
    { c.begin() }  -> std::input_or_output_iterator;
    { c.end()   }  -> std::input_or_output_iterator;
    { c.size()  }  -> std::convertible_to<std::size_t>;
    typename T::value_type;  // T doit avoir un type imbriqué value_type
};
```

### Quatre syntaxes d'utilisation des concepts

```cpp
// Syntaxe 1 : concept comme type de paramètre
void f1(Additionnable auto x) { }

// Syntaxe 2 : clause requires après le template
template<typename T>
    requires Additionnable<T>
void f2(T x) { }

// Syntaxe 3 : concept en position de typename
template<Additionnable T>
void f3(T x) { }

// Syntaxe 4 : requires inline (sans concept nommé)
template<typename T>
    requires requires(T a, T b) { a + b; }
void f4(T x) { }
```

### Concepts de la bibliothèque standard

```cpp
#include <concepts>

// Vérifications à la compilation
static_assert(std::integral<int>);
static_assert(std::floating_point<double>);
static_assert(std::same_as<int, int>);
static_assert(std::convertible_to<int, double>);
static_assert(std::derived_from<std::runtime_error, std::exception>);
static_assert(std::copyable<std::string>);
static_assert(!std::copyable<std::unique_ptr<int>>);
static_assert(std::invocable<decltype([](int){}), int>);
```

### Surcharge avec concepts

```cpp
// La surcharge la plus contraignante est choisie en priorité
template<std::integral T>
void traiter(T x) { std::cout << "Entier: " << x << "\n"; }

template<std::floating_point T>
void traiter(T x) { std::cout << "Flottant: " << x << "\n"; }

template<typename T>
void traiter(T x) { std::cout << "Autre: " << x << "\n"; }

int main() {
    traiter(42);        // Entier
    traiter(3.14);      // Flottant
    traiter("hello");   // Autre
}
```

---

## 9. consteval et constexpr

### constexpr (depuis C++11, étendu en C++14/17/20)

```cpp
#include <array>

// Fonction évaluable à la compilation et à l'exécution
constexpr int factorielle(int n) {
    if (n <= 1) return 1;
    return n * factorielle(n - 1);
}

constexpr double puissance(double base, int exp) {
    double result = 1.0;
    for (int i = 0; i < exp; ++i) result *= base;
    return result;
}

int main() {
    constexpr int f5 = factorielle(5);     // évalué à la compilation
    static_assert(f5 == 120);

    int n = 5;
    int fn = factorielle(n);               // évalué à l'exécution

    constexpr std::array<int, factorielle(4)> arr{};  // taille = 24
}
```

### consteval (C++20) — Immédiate function

```cpp
// consteval : DOIT être évalué à la compilation
consteval int carre_compile(int x) {
    return x * x;
}

constexpr int carre_any(int x) { return x * x; }

int main() {
    constexpr int c1 = carre_compile(5);   // OK : évalué à la compilation
    // int n = 5;
    // int c2 = carre_compile(n);          // ERREUR : n n'est pas constexpr

    int n = 5;
    int c3 = carre_any(n);                 // OK : évalué à l'exécution
}
```

### if constexpr (C++17)

```cpp
#include <type_traits>
#include <string>

template<typename T>
std::string versTexte(T val) {
    if constexpr (std::is_same_v<T, std::string>) {
        return val;  // Déjà une string
    } else if constexpr (std::is_arithmetic_v<T>) {
        return std::to_string(val);
    } else {
        return "(inconnu)";
    }
    // Chaque branche est compilée seulement si la condition est vraie
}

int main() {
    std::cout << versTexte(42)                        << "\n"; // "42"
    std::cout << versTexte(3.14)                      << "\n"; // "3.140000"
    std::cout << versTexte(std::string("bonjour"))    << "\n"; // "bonjour"
}
```

---

## 10. Exercices

### Exercice 1 — Stack<T> étendue
Ajoutez à `Stack<T>` les méthodes :
- `void swap(Stack& autre)` — échange en O(1).
- `template<typename U> Stack<U> transformer(std::function<U(T)> f)` — applique f à chaque élément.
- `Stack<T>` doit satisfaire le concept `std::movable`.

### Exercice 2 — Somme variadique
Écrivez `sommeHeterogene(args...)` qui retourne la somme de tous ses arguments, convertis en `double`, en utilisant une fold expression.

### Exercice 3 — Spécialisation d'impression
Spécialisez partiellement un template `Imprimeur<T>` pour :
- Types arithmétiques : affiche `[nombre] valeur`.
- `std::vector<U>` : affiche `[vecteur de N éléments] v[0], v[1], ...`.
- Types restants : affiche `[objet]`.

### Exercice 4 — Concept Serialisable
Définissez `Serialisable<T>` exigeant :
- `std::string T::serialiser() const`.
- Constructeur depuis `std::string`.
Écrivez une fonction `sauvegarderTout` qui sérialise un `std::vector` de `Serialisable`.

---

*Chapitre suivant : [15 — STL : Conteneurs](15-stl_conteneurs.md)*
