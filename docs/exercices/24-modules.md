# Exercices — Chapitre 24 : Modules et compilation

## Exercice 1 ⭐ — Séparer en fichiers

Refactorisez ce code monolithique en 3 fichiers (header + source + main) :

```cpp
// Tout dans main.cpp — à séparer
#include <iostream>
#include <cmath>

struct Vec3 { double x, y, z; };
double norme(Vec3 v) { return sqrt(v.x*v.x + v.y*v.y + v.z*v.z); }
Vec3 normaliser(Vec3 v) { double n=norme(v); return {v.x/n,v.y/n,v.z/n}; }
double produit_scalaire(Vec3 a, Vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }

int main() {
    Vec3 a{1,2,3}, b{4,5,6};
    std::cout << norme(a) << "\n";
    std::cout << produit_scalaire(a,b) << "\n";
}
```

## Exercice 2 ⭐⭐ — Namespaces

Organisez une bibliothèque de géométrie en namespaces :

```
geometry::
├── geometry::2d:: (Point, Cercle, Rectangle, Triangle)
└── geometry::3d:: (Point3D, Sphere, Cube)
```

Chaque type a `aire()`, `perimetre()`/`volume()`, et `operator<<`. Ajoutez un namespace `geometry::utils` avec des fonctions de conversion entre 2D et 3D.

## Exercice 3 ⭐⭐⭐ — Header-only library

Créez une bibliothèque header-only `statistics.h` avec uniquement des fonctions `inline` et `constexpr` :

```cpp
// statistics.h
#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <cmath>

namespace stats {
    inline double moyenne(const std::vector<double>& v);
    inline double variance(const std::vector<double>& v);
    inline double ecart_type(const std::vector<double>& v);
    inline double mediane(std::vector<double> v); // par valeur pour trier
    inline double percentile(std::vector<double> v, double p);
    // ...
}
```

Incluez-la dans 2 fichiers .cpp distincts pour vérifier qu'il n'y a pas de violations ODR.

## Exercice 4 ⭐⭐⭐⭐ — Bibliothèque CMake

Créez un projet CMake complet avec :

```
monprojet/
├── CMakeLists.txt           # projet principal
├── lib/
│   ├── CMakeLists.txt       # bibliothèque statique
│   ├── math_utils.h
│   └── math_utils.cpp
├── app/
│   ├── CMakeLists.txt       # exécutable
│   └── main.cpp
└── tests/
    ├── CMakeLists.txt       # tests avec CTest
    └── test_math.cpp
```

La bibliothèque expose des fonctions mathématiques. L'app les utilise. Les tests vérifient leur exactitude. La compilation entière doit fonctionner avec `cmake -B build && cmake --build build && ctest --test-dir build`.

## Exercice 5 ⭐⭐⭐⭐⭐ — Versioning de bibliothèque

Créez une bibliothèque avec versioning par inline namespace :

```cpp
namespace malib {
    // Version actuelle (v2)
    inline namespace v2 {
        struct Config { int timeout = 30; bool retry = true; };
        int connecter(const std::string& host, const Config& cfg = {});
    }
    
    // Ancienne API (v1 — maintenu pour compatibilité)
    namespace v1 {
        int connecter(const std::string& host, int timeout = 30);
    }
}
```

Implémentez les deux versions, migrez v1 vers v2 en interne, ajoutez des tests pour les deux APIs, et documentez la procédure de migration.
