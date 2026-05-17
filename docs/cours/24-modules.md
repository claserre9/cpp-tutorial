# Chapitre 24 — Modules et compilation séparée

## Table des matières
1. [Compilation séparée](#compilation-séparée)
2. [Headers et gardes](#headers-et-gardes)
3. [Namespaces](#namespaces)
4. [Linkage et ODR](#linkage-et-odr)
5. [Modules C++20](#modules-c20)
6. [CMake et gestion des dépendances](#cmake-et-gestion-des-dépendances)

---

## Compilation séparée

Diviser un programme en plusieurs fichiers source compilés indépendamment.

```
math.h        — déclarations (interface)
math.cpp      — définitions (implémentation)
main.cpp      — utilisation
```

```cpp
// math.h
#pragma once

int pgcd(int a, int b);
int ppcm(int a, int b);
double puissance(double base, int exp);
```

```cpp
// math.cpp
#include "math.h"

int pgcd(int a, int b) {
    return b == 0 ? a : pgcd(b, a % b);
}

int ppcm(int a, int b) {
    return (a / pgcd(a, b)) * b;
}

double puissance(double base, int exp) {
    if (exp < 0) return 1.0 / puissance(base, -exp);
    if (exp == 0) return 1.0;
    return base * puissance(base, exp - 1);
}
```

```cpp
// main.cpp
#include <iostream>
#include "math.h"

int main() {
    std::cout << "pgcd(48, 18) = " << pgcd(48, 18) << "\n"; // 6
    std::cout << "ppcm(4, 6) = " << ppcm(4, 6) << "\n";     // 12
    std::cout << "2^10 = " << puissance(2, 10) << "\n";      // 1024
}
```

Compilation :
```bash
g++ -std=c++20 -c math.cpp -o math.o
g++ -std=c++20 -c main.cpp -o main.o
g++ math.o main.o -o programme
# ou en une fois :
g++ -std=c++20 math.cpp main.cpp -o programme
```

---

## Headers et gardes

### `#pragma once` (recommandé)

```cpp
#pragma once
// Contenu du header — inclus une seule fois
```

### Include guards traditionnels

```cpp
#ifndef MON_HEADER_H
#define MON_HEADER_H

// Contenu

#endif // MON_HEADER_H
```

### Ce qui va dans un header vs un .cpp

| Header (.h) | Source (.cpp) |
|------------|---------------|
| Déclarations de fonctions | Définitions de fonctions |
| Définitions de classes | Corps des méthodes non-inline |
| Templates (entiers) | Code principal |
| `inline` et `constexpr` | Variables globales |
| Includes nécessaires aux types | Includes d'implémentation |

---

## Namespaces

```cpp
// geometry.h
#pragma once
#include <cmath>

namespace geometry {
    struct Point { double x, y; };

    double distance(const Point& a, const Point& b) {
        return std::sqrt(std::pow(a.x-b.x,2) + std::pow(a.y-b.y,2));
    }

    namespace shapes {
        struct Cercle { Point centre; double rayon; };
        double aire(const Cercle& c) { return M_PI * c.rayon * c.rayon; }
    }
}
```

```cpp
// Utilisation
#include "geometry.h"

int main() {
    geometry::Point a{0,0}, b{3,4};
    double d = geometry::distance(a, b); // 5

    geometry::shapes::Cercle c{{0,0}, 5.0};
    double surface = geometry::shapes::aire(c);

    // using pour raccourcir
    using namespace geometry;
    Point p{1, 2};

    // Namespace anonyme — linkage interne
    namespace {
        void helper() {} // visible seulement dans cette unité de traduction
    }
}
```

### Inline namespace (versioning)

```cpp
namespace ma_lib {
    inline namespace v2 {  // version par défaut
        void fonction() { /* v2 */ }
    }
    namespace v1 {
        void fonction() { /* v1 */ }
    }
}

ma_lib::fonction();    // v2 (inline)
ma_lib::v1::fonction(); // v1 explicite
```

---

## Linkage et ODR

```cpp
// Linkage externe (par défaut) — visible entre unités de traduction
int variable_globale = 42;
void fonction_externe() {}

// Linkage interne — visible seulement dans cette unité
static int variable_locale = 10;
static void helper() {}

// Ou via namespace anonyme (préféré en C++)
namespace { int n = 5; }

// inline — définition autorisée dans plusieurs unités (ODR relaxé)
inline int carre(int x) { return x * x; }
inline int constante = 100; // C++17 : variable inline

// constexpr implique inline
constexpr double PI = 3.14159265358979;
```

**ODR (One Definition Rule) :** chaque symbole doit avoir exactement une définition dans le programme. Les exceptions : `inline`, templates, `constexpr`.

---

## Modules C++20

Les modules remplacent les headers pour une compilation plus rapide et une meilleure encapsulation.

```cpp
// math_module.ixx (ou .cppm selon le compilateur)
export module math;

export int pgcd(int a, int b) {
    return b == 0 ? a : pgcd(b, a % b);
}

export namespace geometry {
    struct Point { double x, y; };
}

// Fonction non exportée — interne au module
int helper(int x) { return x * 2; }
```

```cpp
// main.cpp
import math;
import <iostream>;

int main() {
    std::cout << pgcd(48, 18) << "\n";
    geometry::Point p{1.0, 2.0};
}
```

> **Support :** g++14/clang++17+ avec options spéciales. Vérifiez la compatibilité de votre environnement.

---

## CMake et gestion des dépendances

### CMakeLists.txt complet

```cmake
cmake_minimum_required(VERSION 3.20)
project(MonProjet VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options de compilation
add_compile_options(-Wall -Wextra -Wpedantic)

# Bibliothèque
add_library(math STATIC math.cpp)
target_include_directories(math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Exécutable
add_executable(main main.cpp)
target_link_libraries(main PRIVATE math)

# Dépendance externe avec FetchContent
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.2
)
FetchContent_MakeAvailable(nlohmann_json)
target_link_libraries(main PRIVATE nlohmann_json::nlohmann_json)

# Tests
enable_testing()
find_package(GTest QUIET)
if(GTest_FOUND)
    add_executable(tests test_math.cpp)
    target_link_libraries(tests math GTest::gtest_main)
    add_test(NAME MathTests COMMAND tests)
endif()
```

### Commandes CMake essentielles

```bash
# Configurer (génère les fichiers de build)
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Compiler
cmake --build build --parallel $(nproc)

# Tester
ctest --test-dir build

# Installer
cmake --install build --prefix /usr/local
```

---

## Récapitulatif

| Concept | Description |
|---------|-------------|
| Compilation séparée | Un .cpp par unité de traduction |
| `#pragma once` | Évite les inclusions multiples |
| `namespace` | Organise les symboles, évite les collisions |
| `static` / anon namespace | Linkage interne — fichier seulement |
| `inline` | Définition dans header sans violation ODR |
| ODR | Une seule définition par programme |
| Modules C++20 | Remplacement moderne des headers |
| CMake | Système de build multi-plateforme |
