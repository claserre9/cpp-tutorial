# Chapitre 17 — Exceptions

## Table des matières

1. [Mécanisme try/catch/throw](#1-mécanisme-trycatchthrow)
2. [Stack unwinding et RAII](#2-stack-unwinding-et-raii)
3. [Hiérarchie std::exception](#3-hiérarchie-stdexception)
4. [Exceptions personnalisées](#4-exceptions-personnalisées)
5. [Catch par type, référence et ...](#5-catch-par-type-référence-et-)
6. [noexcept et spécifications](#6-noexcept-et-spécifications)
7. [Garanties d'exception](#7-garanties-dexception)
8. [Alternatives aux exceptions](#8-alternatives-aux-exceptions)
9. [Exercices](#9-exercices)

---

## 1. Mécanisme try/catch/throw

Les exceptions en C++ permettent de signaler et de gérer des erreurs exceptionnelles de façon structurée, en séparant le code de détection d'erreur du code de gestion.

### Syntaxe de base

```cpp
#include <stdexcept>
#include <iostream>

double diviser(double a, double b) {
    if (b == 0.0)
        throw std::invalid_argument("Division par zéro");
    return a / b;
}

int main() {
    try {
        double r = diviser(10.0, 2.0);
        std::cout << "Résultat : " << r << "\n"; // 5.0

        double err = diviser(10.0, 0.0); // Lance une exception
        std::cout << "Cette ligne n'est jamais atteinte\n";
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur de paramètre : " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur générale : " << e.what() << "\n";
    }
    catch (...) {
        std::cerr << "Exception inconnue\n";
    }
}
```

### Flux d'exécution lors d'une exception

```
Appel de diviser(10, 0)
    → throw std::invalid_argument("Division par zéro")
        ↑ Exception propagée vers le haut de la pile
    ← Destructeurs des objets locaux appelés (stack unwinding)
    → catch (const std::invalid_argument& e) trouvé
        → Gestion de l'erreur
    → Exécution continue après le bloc try/catch
```

### throw sans argument — relance

```cpp
void wrapper() {
    try {
        operationRisquee();
    }
    catch (const std::exception& e) {
        journaliser(e.what()); // Log avant de relancer
        throw; // Relance l'exception originale (pas throw e; qui slice !)
    }
}
```

---

## 2. Stack unwinding et RAII

### Qu'est-ce que le stack unwinding ?

Lorsqu'une exception est lancée, le runtime C++ **déroule la pile** (stack unwinding) : il détruit, dans l'ordre inverse de leur création, tous les objets locaux dans les blocs traversés jusqu'au bloc `catch` correspondant.

```cpp
#include <iostream>
#include <stdexcept>

struct Ressource {
    std::string nom;
    Ressource(std::string n) : nom(std::move(n)) {
        std::cout << "Acquisition : " << nom << "\n";
    }
    ~Ressource() {
        std::cout << "Libération : " << nom << "\n"; // TOUJOURS appelé
    }
};

void fonctionProfonde() {
    Ressource r3("R3");
    throw std::runtime_error("Erreur profonde");
}

void fonctionIntermediaire() {
    Ressource r2("R2");
    fonctionProfonde();
}

int main() {
    try {
        Ressource r1("R1");
        fonctionIntermediaire();
    }
    catch (const std::exception& e) {
        std::cout << "Attrapé : " << e.what() << "\n";
    }
    // Sortie :
    // Acquisition : R1
    // Acquisition : R2
    // Acquisition : R3
    // Libération : R3
    // Libération : R2
    // Libération : R1
    // Attrapé : Erreur profonde
}
```

### RAII et exceptions : la synergie parfaite

Le RAII (Resource Acquisition Is Initialization) garantit que les ressources sont libérées même en présence d'exceptions :

```cpp
#include <fstream>
#include <stdexcept>

void traiterFichier(const std::string& chemin) {
    std::ifstream fichier(chemin); // RAII : fichier ouvert au constructeur
    if (!fichier)
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);

    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (ligne.empty())
            throw std::runtime_error("Ligne vide inattendue");
        // Traitement...
    }
    // fichier.close() appelé automatiquement dans le destructeur
    // même si une exception est lancée !
}
```

> **Règle** : Ne jamais acquérir une ressource brute (`new`, `open()`, `lock()`) sans l'encapsuler dans un objet RAII. Ainsi, les exceptions ne provoquent jamais de fuite de ressources.

---

## 3. Hiérarchie std::exception

```
std::exception
├── std::logic_error
│   ├── std::invalid_argument  — argument invalide passé à une fonction
│   ├── std::domain_error      — précondition mathématique non respectée
│   ├── std::length_error      — tentative de dépassement de taille max
│   ├── std::out_of_range      — accès hors des limites (vector::at, etc.)
│   └── std::future_error      — erreur future/promise
│
├── std::runtime_error
│   ├── std::range_error       — résultat hors plage représentable
│   ├── std::overflow_error    — dépassement arithmétique par le haut
│   ├── std::underflow_error   — dépassement arithmétique par le bas
│   └── std::system_error      — erreur système (errno, error_code)
│
├── std::bad_alloc             — échec de new
├── std::bad_cast              — échec de dynamic_cast sur référence
├── std::bad_typeid            — typeid sur pointeur null polymorphe
├── std::bad_exception         — exception inattendue (deprecated)
├── std::bad_optional_access   — accès à optional vide (C++17)
└── std::bad_variant_access    — accès à mauvais type de variant (C++17)
```

```cpp
#include <stdexcept>
#include <new>
#include <iostream>

void demonstrerHierarchie() {
    // logic_error : erreur de programmation (détectable avant exécution)
    try {
        std::vector<int> v = {1, 2, 3};
        v.at(10); // lève std::out_of_range
    }
    catch (const std::out_of_range& e) {
        std::cout << "out_of_range: " << e.what() << "\n";
    }
    catch (const std::logic_error& e) { // attrape aussi les autres logic_error
        std::cout << "logic_error: " << e.what() << "\n";
    }

    // runtime_error : erreur détectable seulement à l'exécution
    try {
        throw std::runtime_error("Erreur réseau");
    }
    catch (const std::runtime_error& e) {
        std::cout << "runtime_error: " << e.what() << "\n";
    }

    // bad_alloc
    try {
        int* p = new int[1'000'000'000'000LL]; // probablement trop grand
        (void)p;
    }
    catch (const std::bad_alloc& e) {
        std::cout << "bad_alloc: " << e.what() << "\n";
    }
}
```

---

## 4. Exceptions personnalisées

### Créer sa propre hiérarchie

```cpp
#include <stdexcept>
#include <string>

// Exception de base pour notre module
class ErreurReseau : public std::runtime_error {
    int code_http_;
public:
    ErreurReseau(int code, const std::string& msg)
        : std::runtime_error("Erreur HTTP " + std::to_string(code) + ": " + msg)
        , code_http_(code)
    {}
    int code() const noexcept { return code_http_; }
};

// Exception plus spécifique
class ErreurTimeout : public ErreurReseau {
    int delai_ms_;
public:
    ErreurTimeout(int delai)
        : ErreurReseau(408, "Request Timeout")
        , delai_ms_(delai)
    {}
    int delai() const noexcept { return delai_ms_; }
};

class ErreurAuth : public ErreurReseau {
public:
    ErreurAuth() : ErreurReseau(401, "Unauthorized") {}
};

void appelAPI(const std::string& url) {
    if (url.empty())
        throw std::invalid_argument("URL vide");
    if (url.find("timeout") != std::string::npos)
        throw ErreurTimeout(5000);
    if (url.find("private") != std::string::npos)
        throw ErreurAuth();
}

int main() {
    try {
        appelAPI("https://api.example.com/timeout");
    }
    catch (const ErreurTimeout& e) {
        std::cerr << "Timeout après " << e.delai() << "ms\n";
        // Réessayer...
    }
    catch (const ErreurReseau& e) {
        std::cerr << "HTTP " << e.code() << ": " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
    }
}
```

### Bonnes pratiques pour les exceptions personnalisées

```cpp
class MonException : public std::runtime_error {
public:
    // 1. Hériter de std::exception ou de ses sous-classes
    // 2. Passer le message à what() via le constructeur de base
    explicit MonException(const std::string& message)
        : std::runtime_error(message) {}

    // 3. what() est const et noexcept — ne pas le modifier
    // const char* what() const noexcept override; // déjà défini par la base

    // 4. Ajouter des informations contextuelles si nécessaire
    // 5. Ne pas lancer depuis le destructeur
};
```

---

## 5. Catch par type, référence et ...

### Ordre des catch : du plus spécifique au plus général

```cpp
try {
    // ...
}
catch (const ErreurTimeout& e) { /* le plus spécifique d'abord */ }
catch (const ErreurReseau& e)  { /* intermédiaire */ }
catch (const std::exception& e){ /* attrape tout le reste */ }
catch (...)                    { /* dernier recours — pas d'info sur l'exception */ }
```

### Catch par valeur vs par référence

```cpp
// MAUVAIS : catch par valeur — slicing !
catch (std::exception e) {
    // e est découpé : informations des classes dérivées perdues
}

// BON : catch par référence const
catch (const std::exception& e) {
    std::cout << e.what() << "\n"; // Polymorphisme préservé
}
```

### catch(...) — prise en charge universelle

```cpp
void destructeurSur() noexcept {
    try {
        operationRisquee();
    }
    catch (...) { // Attrape absolument tout, y compris les non-exception
        // Ne jamais laisser une exception s'échapper d'un destructeur !
        // Logguer l'erreur au maximum
    }
}
```

### Exceptions non std::exception

En C++, n'importe quoi peut être lancé :

```cpp
throw 42;                 // Lance un int
throw "erreur";           // Lance un const char*
throw std::string("err"); // Lance une string

try { throw 42; }
catch (int code) {
    std::cout << "Code d'erreur : " << code << "\n";
}

// À éviter : toujours lancer des types dérivant de std::exception
```

---

## 6. noexcept et spécifications

### noexcept(true) — garantit de ne pas lancer

```cpp
// Garantit qu'aucune exception ne s'échappe de cette fonction
int ajouter(int a, int b) noexcept {
    return a + b;
}

// Si une exception s'échappe malgré noexcept : std::terminate() est appelé !

// noexcept conditionnel
template<typename T>
void swap(T& a, T& b) noexcept(noexcept(T(std::move(a)))) {
    // noexcept ssi le move constructor de T est noexcept
    T tmp = std::move(a);
    a = std::move(b);
    b = std::move(tmp);
}
```

### Pourquoi noexcept est important

1. **Performance** : Le compilateur peut optimiser davantage les fonctions noexcept (pas de tables de déroulement de pile).
2. **Move semantics** : `std::vector` utilise le move constructor seulement s'il est noexcept (sinon copie pour la sécurité exception).
3. **Documentation** : Informe l'utilisateur qu'il n'a pas à gérer d'exceptions.

```cpp
#include <type_traits>

// Vérifier si une fonction est noexcept
static_assert(noexcept(ajouter(1, 2)));

// Vérifier si un constructeur de type est noexcept
static_assert(std::is_nothrow_move_constructible_v<std::string>);
```

### Destructeurs sont noexcept par défaut

Depuis C++11, tous les destructeurs sont implicitement `noexcept`. Lancer depuis un destructeur lors du stack unwinding appelle `std::terminate()`.

---

## 7. Garanties d'exception

Une **garantie d'exception** est un contrat sur ce qui se passe quand une fonction lance une exception.

### Garantie de base (Basic Guarantee)

Les invariants de l'objet sont préservés, pas de fuite de ressources, mais l'état peut avoir changé.

```cpp
// Garantie de base : l'objet reste valide mais peut être dans un état quelconque
void Conteneur::ajouter(const T& val) {
    // Si push_back lance (bad_alloc), le conteneur est toujours valide (peut être vide)
    data_.push_back(val);
}
```

### Garantie forte (Strong Guarantee)

En cas d'exception, l'objet est dans le même état qu'avant l'appel (sémantique commit-or-rollback).

```cpp
// Garantie forte via la technique copy-and-swap
void Conteneur::ajouter_fort(const T& val) {
    // Créer une copie
    std::vector<T> copie = data_;
    copie.push_back(val); // Si cela échoue, copie est détruite — data_ intact

    // Opération garantie sans exception
    data_.swap(copie); // noexcept
}
```

### Garantie nothrow (Nothrow Guarantee)

La fonction ne lance jamais d'exception. Marquée `noexcept`.

```cpp
void swap(int& a, int& b) noexcept {
    int tmp = a;
    a = b;
    b = tmp;
}
```

### Tableau des garanties

| Garantie | État après exception | Exemple |
|----------|----------------------|---------|
| Aucune | Comportement indéfini | Mauvais code |
| Basique | Invariants préservés, état quelconque | La plupart des opérations STL |
| Forte | État identique à avant l'appel | vector::push_back avec move nothrow |
| Nothrow | Jamais d'exception | swap, destructeurs |

---

## 8. Alternatives aux exceptions

### std::optional — Absence de valeur

```cpp
#include <optional>
#include <string>
#include <iostream>

// Retourne un entier ou rien
std::optional<int> convertirEnInt(const std::string& s) {
    try {
        return std::stoi(s);
    } catch (...) {
        return std::nullopt; // Rien
    }
}

int main() {
    auto r1 = convertirEnInt("42");
    auto r2 = convertirEnInt("abc");

    if (r1) std::cout << "Valeur : " << *r1 << "\n";        // 42
    std::cout << r2.value_or(-1) << "\n";                   // -1 (défaut)

    // C++23 : monadic operations
    auto doubling = convertirEnInt("21")
        .transform([](int x){ return x * 2; })  // 42
        .and_then([](int x) -> std::optional<int> {
            if (x > 0) return x;
            return std::nullopt;
        });
}
```

### std::expected (C++23) — Résultat ou erreur

```cpp
#include <expected>
#include <string>
#include <system_error>

// Retourne soit le résultat, soit une erreur
std::expected<int, std::string> diviser(int a, int b) {
    if (b == 0)
        return std::unexpected("Division par zéro");
    return a / b;
}

int main() {
    auto r = diviser(10, 2);
    if (r)
        std::cout << "Résultat : " << r.value() << "\n";  // 5
    else
        std::cerr << "Erreur : " << r.error() << "\n";

    // Chaînage monadic (C++23)
    auto result = diviser(10, 2)
        .and_then([](int x){ return diviser(x, 5); })   // 1
        .transform([](int x){ return x * 100; });        // 100
}
```

### Codes d'erreur classiques

```cpp
#include <system_error>
#include <fstream>

std::error_code lireFichier(const std::string& chemin, std::string& contenu) {
    std::ifstream f(chemin);
    if (!f.is_open())
        return std::make_error_code(std::errc::no_such_file_or_directory);

    contenu = std::string(std::istreambuf_iterator<char>(f),
                          std::istreambuf_iterator<char>());
    return {}; // Succès : error_code vide
}

int main() {
    std::string contenu;
    auto ec = lireFichier("test.txt", contenu);
    if (ec) {
        std::cerr << "Erreur : " << ec.message() << "\n";
    }
}
```

### Quand utiliser quoi ?

| Situation | Recommandation |
|-----------|---------------|
| Erreur vraiment exceptionnelle (mémoire épuisée, fichier corrompu) | Exception |
| Opération qui peut "ne pas trouver" naturellement | std::optional |
| Fonction qui peut réussir ou échouer (API, parsing) | std::expected (C++23) |
| Code de bas niveau, performance critique, pas de RTTI | Codes d'erreur |
| Interopérabilité C | Codes d'erreur (errno, etc.) |

---

## 9. Exercices

### Exercice 1 — Hiérarchie de parsing
Créez une hiérarchie d'exceptions pour un parseur JSON :
- `ErreurParsing` (base)
- `ErreurSyntaxe` (caractère inattendu, avec position ligne/colonne)
- `ErreurType` (mauvais type attendu)
- `ErreurChamp` (champ manquant)

### Exercice 2 — Garantie forte
Implémentez une classe `Tableau<T>` avec une méthode `inserer(size_t pos, T val)` offrant la **garantie forte** : si l'insertion échoue, l'objet est inchangé.

### Exercice 3 — std::expected
Réécrivez un parseur simple de nombres en virgule fixe `"123.45"` → double en utilisant `std::expected<double, std::string>` au lieu de lancer des exceptions.

### Exercice 4 — noexcept et performances
Écrivez une classe `Buffer<T>` avec un move constructor. Mesurez la différence de performance lors d'un `resize` de `vector<Buffer<T>>` selon que le move constructor est `noexcept` ou non.

---

*Chapitre suivant : [18 — Gestion mémoire et RAII](18-gestion_memoire_raii.md)*
