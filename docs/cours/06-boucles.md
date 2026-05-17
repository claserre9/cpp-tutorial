# Chapitre 6 — Boucles

## Table des matières
1. [La boucle `for` classique](#la-boucle-for-classique)
2. [La boucle `while`](#la-boucle-while)
3. [La boucle `do-while`](#la-boucle-do-while)
4. [La boucle `for` basée sur un intervalle](#la-boucle-for-basée-sur-un-intervalle)
5. [Contrôle du flux : `break` et `continue`](#contrôle-du-flux-break-et-continue)
6. [Boucles imbriquées](#boucles-imbriquées)
7. [Optimisation des boucles](#optimisation-des-boucles)

---

## La boucle `for` classique

La boucle `for` est la plus utilisée lorsque le nombre d'itérations est connu à l'avance.

```cpp
for (initialisation; condition; incrément) {
    // corps
}
```

```cpp
#include <iostream>

int main() {
    // Compter de 0 à 9
    for (int i = 0; i < 10; i++) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    // Compter à rebours
    for (int i = 10; i >= 0; i--) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    // Incrément de 2
    for (int i = 0; i <= 20; i += 2) {
        std::cout << i << " ";
    }
    std::cout << "\n";
}
```

> **Note :** L'initialisation, la condition et l'incrément sont tous optionnels. `for(;;)` est une boucle infinie.

### Variables multiples dans le `for`

```cpp
for (int i = 0, j = 10; i < j; i++, j--) {
    std::cout << "i=" << i << " j=" << j << "\n";
}
```

---

## La boucle `while`

Utilisée quand la condition d'arrêt dépend d'un calcul ou d'une entrée.

```cpp
while (condition) {
    // corps
}
```

```cpp
#include <iostream>

int main() {
    // Algorithme d'Euclide (PGCD)
    int a = 48, b = 18;
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    std::cout << "PGCD = " << a << "\n"; // 6

    // Lecture jusqu'à valeur correcte
    int n;
    std::cout << "Entrez un nombre positif : ";
    while (std::cin >> n && n <= 0) {
        std::cout << "Invalide, réessayez : ";
    }
    std::cout << "Vous avez saisi : " << n << "\n";
}
```

---

## La boucle `do-while`

Garantit au moins une exécution du corps.

```cpp
do {
    // corps (exécuté au moins une fois)
} while (condition);
```

```cpp
#include <iostream>

int main() {
    int choix;
    do {
        std::cout << "Menu :\n";
        std::cout << "1. Option A\n";
        std::cout << "2. Option B\n";
        std::cout << "3. Quitter\n";
        std::cout << "Choix : ";
        std::cin >> choix;
    } while (choix != 3);

    std::cout << "Au revoir!\n";
}
```

---

## La boucle `for` basée sur un intervalle

C++11 introduit le *range-based for*, parfait pour parcourir des collections.

```cpp
for (déclaration : collection) {
    // corps
}
```

```cpp
#include <iostream>
#include <vector>
#include <string>

int main() {
    // Sur un tableau C
    int arr[] = {1, 2, 3, 4, 5};
    for (int x : arr) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // Sur un vector — copie
    std::vector<int> v = {10, 20, 30};
    for (int x : v) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // Par référence (modification en place)
    for (int& x : v) {
        x *= 2;
    }
    for (int x : v) std::cout << x << " "; // 20 40 60
    std::cout << "\n";

    // Par const-ref (lecture efficace de gros objets)
    std::vector<std::string> mots = {"bonjour", "monde", "C++"};
    for (const std::string& mot : mots) {
        std::cout << mot << " ";
    }
    std::cout << "\n";

    // Avec auto (C++11)
    for (auto& x : v) x += 1;
}
```

---

## Contrôle du flux : `break` et `continue`

### `break` — sortir de la boucle

```cpp
#include <iostream>

int main() {
    // Chercher le premier multiple de 7 après 50
    for (int i = 51; i < 1000; i++) {
        if (i % 7 == 0) {
            std::cout << "Premier multiple de 7 après 50 : " << i << "\n";
            break;
        }
    }
}
```

### `continue` — passer à l'itération suivante

```cpp
#include <iostream>

int main() {
    // Afficher les nombres de 1 à 20 qui ne sont pas divisibles par 3
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0) continue;
        std::cout << i << " ";
    }
    std::cout << "\n";
}
```

### Étiquettes pour `break` imbriqué (rarement utilisé)

```cpp
#include <iostream>

int main() {
    // Chercher une paire (i, j) telle que i*j == 42
    bool trouve = false;
    for (int i = 1; i <= 10 && !trouve; i++) {
        for (int j = 1; j <= 10; j++) {
            if (i * j == 42) {
                std::cout << i << " * " << j << " = 42\n";
                trouve = true;
                break;
            }
        }
    }
}
```

> **Éviter `goto` :** Le `goto` existe en C++ mais est considéré comme une mauvaise pratique. Préférez restructurer votre code.

---

## Boucles imbriquées

```cpp
#include <iostream>
#include <iomanip>

int main() {
    // Table de multiplication
    std::cout << "    ";
    for (int j = 1; j <= 10; j++) std::cout << std::setw(4) << j;
    std::cout << "\n" << std::string(44, '-') << "\n";

    for (int i = 1; i <= 10; i++) {
        std::cout << std::setw(3) << i << "|";
        for (int j = 1; j <= 10; j++) {
            std::cout << std::setw(4) << i * j;
        }
        std::cout << "\n";
    }

    // Triangle de Pascal
    std::cout << "\nTriangle de Pascal (5 lignes) :\n";
    int pascal[6][6] = {};
    for (int i = 0; i <= 5; i++) {
        pascal[i][0] = pascal[i][i] = 1;
        for (int j = 1; j < i; j++)
            pascal[i][j] = pascal[i-1][j-1] + pascal[i-1][j];
        for (int j = 0; j <= i; j++)
            std::cout << pascal[i][j] << " ";
        std::cout << "\n";
    }
}
```

---

## Optimisation des boucles

### Cache-friendly : accès séquentiel à la mémoire

```cpp
#include <iostream>
#include <vector>

int main() {
    const int N = 1000;
    std::vector<std::vector<int>> mat(N, std::vector<int>(N, 1));

    long long sum = 0;

    // BON : accès ligne par ligne (cache-friendly)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += mat[i][j];

    // MAUVAIS : accès colonne par colonne (cache miss)
    sum = 0;
    for (int j = 0; j < N; j++)
        for (int i = 0; i < N; i++)
            sum += mat[i][j];

    std::cout << sum << "\n";
}
```

### Calculer hors de la boucle

```cpp
#include <vector>
#include <string>

int main() {
    std::vector<std::string> v = {"a", "bb", "ccc"};

    // Mauvais : size() recalculé à chaque itération (non pour vector, mais principe)
    for (std::size_t i = 0; i < v.size(); i++) { /* ... */ }

    // Bien : cacher la taille
    const auto n = v.size();
    for (std::size_t i = 0; i < n; i++) { /* ... */ }

    // Mieux : range-based for
    for (const auto& s : v) { /* ... */ }
}
```

---

## Récapitulatif

| Boucle | Quand l'utiliser |
|--------|-----------------|
| `for` classique | Nombre d'itérations connu, indices nécessaires |
| `while` | Condition dépendant d'un calcul |
| `do-while` | Au moins une exécution garantie (menus) |
| Range-based `for` | Parcourir une collection sans indice |

> **Conseil :** Préférez le range-based `for` quand vous n'avez pas besoin de l'indice. Le code est plus lisible et moins sujet aux erreurs de borne.
