# Chapitre 9 — Pointeurs et références

## Table des matières
1. [Modèle mémoire](#modèle-mémoire)
2. [Pointeurs](#pointeurs)
3. [Arithmétique des pointeurs](#arithmétique-des-pointeurs)
4. [Références](#références)
5. [Allocation dynamique](#allocation-dynamique)
6. [Pointeurs et const](#pointeurs-et-const)
7. [Pointeurs de fonctions](#pointeurs-de-fonctions)

---

## Modèle mémoire

La mémoire d'un processus est divisée en segments :

| Segment | Contenu | Durée de vie |
|---------|---------|--------------|
| **Stack** | Variables locales, arguments, adresse de retour | Automatique (scopée) |
| **Heap** | Allocations dynamiques (`new`) | Manuelle (`delete`) |
| **Data** | Variables globales/statiques initialisées | Durée du programme |
| **BSS** | Variables globales/statiques non initialisées | Durée du programme |
| **Code** | Instructions du programme | Durée du programme |

```cpp
int global = 42;           // Data segment

int main() {
    int local = 10;        // Stack
    int* ptr = new int(5); // Heap (ptr lui-même est sur la stack)
    delete ptr;
}
```

---

## Pointeurs

Un pointeur est une variable qui stocke une **adresse mémoire**.

```cpp
#include <iostream>

int main() {
    int x = 42;
    int* p = &x;  // p contient l'adresse de x

    std::cout << "Valeur de x : " << x << "\n";
    std::cout << "Adresse de x : " << &x << "\n";
    std::cout << "Valeur de p (adresse) : " << p << "\n";
    std::cout << "Valeur pointée par p : " << *p << "\n"; // déréférencement

    // Modifier via le pointeur
    *p = 100;
    std::cout << "x après *p=100 : " << x << "\n"; // 100

    // Pointeur nul
    int* null_ptr = nullptr;
    if (null_ptr == nullptr) std::cout << "Pointeur nul\n";

    // Taille d'un pointeur (64 bits = 8 octets)
    std::cout << "Taille pointeur : " << sizeof(p) << " octets\n";
}
```

### Pointeurs et structures — opérateur `->`

```cpp
#include <iostream>
#include <string>

struct Point { double x, y; };

int main() {
    Point p = {3.0, 4.0};
    Point* ptr = &p;

    // Deux notations équivalentes
    std::cout << (*ptr).x << "\n"; // déréférence puis accès
    std::cout << ptr->x << "\n";   // notation flèche (préférable)

    ptr->x = 10.0;
}
```

---

## Arithmétique des pointeurs

```cpp
#include <iostream>

int main() {
    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr; // pointe sur arr[0]

    // Incrémenter un pointeur — avance d'un sizeof(int)
    std::cout << *p << "\n";   // 10
    p++;
    std::cout << *p << "\n";   // 20
    p += 2;
    std::cout << *p << "\n";   // 40

    // Différence entre pointeurs
    int* debut = arr;
    int* fin = arr + 5;
    std::ptrdiff_t dist = fin - debut; // 5

    // Parcours par pointeur
    for (int* it = arr; it != arr + 5; it++) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
}
```

> **Règle :** L'arithmétique de pointeur n'est valide qu'à l'intérieur d'un tableau (ou un élément après la fin). Toute autre arithmétique est un comportement indéfini.

---

## Références

Une référence est un **alias** vers une variable existante. Elle ne peut pas être nulle ni être réassignée.

```cpp
#include <iostream>

int main() {
    int x = 10;
    int& ref = x;  // ref est un alias pour x

    ref = 20;      // modifie x
    std::cout << x << "\n"; // 20

    // On ne peut pas changer ce que ref référence
    int y = 30;
    ref = y;       // copie y dans x (ne rebinde pas ref à y)
    std::cout << x << "\n"; // 30

    // Référence constante — lire sans modifier
    const int& cref = x;
    // cref = 50; // erreur de compilation

    // La const-ref peut lier un temporaire
    const int& tr = 42; // temporaire prolongé
}
```

### Référence vs pointeur

| | Référence | Pointeur |
|--|-----------|----------|
| Valeur nulle | Impossible | Possible (`nullptr`) |
| Rebinding | Impossible | Possible |
| Arithmétique | Non | Oui |
| Syntaxe d'accès | Directe (`ref`) | Déréférencement (`*ptr`) |
| Mémoire propre | Non | Oui (variable séparée) |

---

## Allocation dynamique

### `new` et `delete`

```cpp
#include <iostream>

int main() {
    // Allouer un entier sur le tas
    int* p = new int(42);
    std::cout << *p << "\n"; // 42
    delete p;                // libérer
    p = nullptr;             // bonne pratique

    // Allouer un tableau
    int n = 10;
    int* arr = new int[n](); // () pour initialiser à zéro
    arr[0] = 1;
    arr[n-1] = 99;
    delete[] arr;            // delete[] pour les tableaux
    arr = nullptr;
}
```

> **Règle d'or :** Chaque `new` doit avoir exactement un `delete`, chaque `new[]` un `delete[]`. En C++ moderne, utilisez des smart pointers (`std::unique_ptr`, `std::shared_ptr`) pour éviter les fuites mémoire.

### Fuites mémoire courantes

```cpp
void mauvaise_fonction() {
    int* p = new int(5);
    if (condition) return; // fuite ! delete jamais appelé
    delete p;
}

// Correction avec RAII (smart pointer)
#include <memory>
void bonne_fonction() {
    auto p = std::make_unique<int>(5);
    if (condition) return; // unique_ptr fait le delete automatiquement
}
```

---

## Pointeurs et const

Quatre combinaisons possibles :

```cpp
int x = 10, y = 20;

int* p1 = &x;              // pointeur modifiable, valeur modifiable
const int* p2 = &x;        // pointeur modifiable, valeur NON modifiable
int* const p3 = &x;        // pointeur NON modifiable, valeur modifiable
const int* const p4 = &x;  // ni pointeur ni valeur modifiables

*p1 = 5;   // OK
*p2 = 5;   // ERREUR : valeur constante
p2 = &y;   // OK : pointeur modifiable
*p3 = 5;   // OK
p3 = &y;   // ERREUR : pointeur constant
```

**Truc mnémotechnique :** Lisez de droite à gauche. `const int* p` → p est un pointeur vers int const. `int* const p` → p est un pointeur const vers int.

---

## Pointeurs de fonctions

```cpp
#include <iostream>
#include <functional>

int additionner(int a, int b) { return a + b; }
int soustraire(int a, int b) { return a - b; }

// Signature : int (*)(int, int)
int appliquer(int (*op)(int,int), int x, int y) {
    return op(x, y);
}

int main() {
    // Pointeur de fonction
    int (*ptr)(int,int) = additionner;
    std::cout << ptr(3, 4) << "\n";    // 7

    ptr = soustraire;
    std::cout << ptr(10, 3) << "\n";   // 7

    // Tableau de pointeurs de fonctions
    int (*ops[])(int,int) = {additionner, soustraire};
    for (auto f : ops) std::cout << f(10, 3) << " "; // 13 7
    std::cout << "\n";

    // std::function — plus flexible
    std::function<int(int,int)> f = additionner;
    f = [](int a, int b) { return a * b; };
    std::cout << f(3, 4) << "\n"; // 12
}
```

---

## Récapitulatif

- Un pointeur stocke une **adresse**. Déréférencer avec `*`, obtenir une adresse avec `&`.
- Une référence est un **alias** — toujours valide, toujours liée à la même variable.
- `new`/`delete` pour l'allocation dynamique — à éviter en C++ moderne au profit des smart pointers.
- `const int*` : ne peut pas modifier la valeur. `int* const` : ne peut pas changer ce que pointe le pointeur.
