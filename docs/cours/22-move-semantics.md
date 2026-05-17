# Chapitre 22 — Move Semantics

## Table des matières
1. [Problème de la copie coûteuse](#problème-de-la-copie-coûteuse)
2. [lvalue et rvalue](#lvalue-et-rvalue)
3. [Références rvalue](#références-rvalue)
4. [Move constructor et move assignment](#move-constructor-et-move-assignment)
5. [std::move](#stdmove)
6. [Perfect forwarding](#perfect-forwarding)
7. [RVO et NRVO](#rvo-et-nrvo)

---

## Problème de la copie coûteuse

```cpp
#include <iostream>
#include <vector>
#include <string>

std::vector<int> creer_grand_vecteur() {
    std::vector<int> v(1000000, 42);
    return v; // Sans move semantics : copie de 1M entiers !
}

int main() {
    // Avant C++11 : copie coûteuse
    std::vector<int> v = creer_grand_vecteur(); // Avec move : transfert en O(1)

    // Concaténation de chaînes
    std::string s1 = "Bonjour ";
    std::string s2 = "le monde";
    std::string s3 = s1 + s2; // s1+s2 crée un temporaire — peut être déplacé
}
```

---

## lvalue et rvalue

```cpp
int x = 5;       // x est une lvalue (a une adresse, un nom)
int y = x + 3;   // x+3 est une rvalue (temporaire, pas d'adresse)

int& ref1 = x;   // OK : référence lvalue vers lvalue
// int& ref2 = 5; // ERREUR : ne peut pas lier lvalue-ref à rvalue

const int& ref3 = 5;  // OK : const-ref peut lier une rvalue (durée prolongée)
int&& ref4 = 5;        // OK : référence rvalue vers rvalue (C++11)

// Identifier :
// - lvalue : peut être à gauche d'une affectation, a une adresse
// - rvalue : temporaire, résultat d'expression, ne peut être à gauche
```

---

## Références rvalue

```cpp
#include <iostream>

void traiter(int& x) {
    std::cout << "lvalue : " << x << "\n";
}

void traiter(int&& x) {
    std::cout << "rvalue : " << x << "\n";
}

int main() {
    int n = 5;
    traiter(n);        // lvalue : 5
    traiter(10);       // rvalue : 10
    traiter(n + 1);    // rvalue : 6
}
```

---

## Move constructor et move assignment

```cpp
#include <iostream>
#include <cstring>
#include <utility>

class Buffer {
    char* data;
    std::size_t n;

public:
    Buffer(std::size_t size) : data(new char[size]()), n(size) {
        std::cout << "Construit (" << n << ")\n";
    }

    // Copie — coûteuse
    Buffer(const Buffer& other) : data(new char[other.n]), n(other.n) {
        std::memcpy(data, other.data, n);
        std::cout << "Copié (" << n << ")\n";
    }

    // Déplacement — O(1), "vole" les ressources
    Buffer(Buffer&& other) noexcept : data(other.data), n(other.n) {
        other.data = nullptr;  // l'original n'a plus rien
        other.n = 0;
        std::cout << "Déplacé\n";
    }

    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            n = other.n;
            other.data = nullptr;
            other.n = 0;
        }
        return *this;
    }

    ~Buffer() { delete[] data; }
    std::size_t size() const { return n; }
};

Buffer creer() { return Buffer(1024); } // RVO ou move

int main() {
    Buffer b1(512);           // Construit
    Buffer b2 = b1;           // Copié
    Buffer b3 = std::move(b1); // Déplacé — b1 est vidé
    Buffer b4 = creer();       // Construit (RVO/move)
}
```

---

## std::move

`std::move` n'est **pas un mouvement** — c'est un cast vers rvalue-reference.

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s = "Bonjour le monde";
    std::string t = std::move(s); // s devient vide (état valide mais indéterminé)

    std::cout << "t = " << t << "\n";
    std::cout << "s = '" << s << "'\n"; // "" ou autre chose — ne pas utiliser s après

    // emplace_back vs push_back
    std::vector<std::string> v;
    std::string mot = "hello";

    v.push_back(mot);            // copie
    v.push_back(std::move(mot)); // déplace — mot vidé
    v.emplace_back("world");     // construit sur place directement
}
```

> **Règle :** Après `std::move(x)`, ne pas utiliser `x` sauf pour le réassigner ou le détruire.

---

## Perfect forwarding

Transmet un argument en préservant sa catégorie (lvalue/rvalue).

```cpp
#include <iostream>
#include <utility>

struct Grosse { int val; };

void traiter_l(Grosse& g) { std::cout << "lvalue " << g.val << "\n"; }
void traiter_r(Grosse&& g) { std::cout << "rvalue " << g.val << "\n"; }

// Sans perfect forwarding — perd la catégorie
template<typename T>
void mauvais_wrapper(T x) {
    // x est toujours une lvalue ici !
}

// Avec perfect forwarding
template<typename T>
void wrapper(T&& x) {  // T&& est une "forwarding reference"
    traiter_l(std::forward<T>(x));  // si T est lvalue-ref, traiter_l
    // ou :
    // traiter_r(std::forward<T>(x)); // si T est rvalue-ref, traiter_r
}

// make_unique implémenté avec perfect forwarding
template<typename T, typename... Args>
std::unique_ptr<T> make_unique_impl(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

int main() {
    Grosse g{42};
    wrapper(g);              // T=Grosse& → lvalue
    wrapper(std::move(g));   // T=Grosse  → rvalue
    wrapper(Grosse{99});     // T=Grosse  → rvalue
}
```

---

## RVO et NRVO

Le compilateur élimine souvent les copies/déplacements lors des retours.

```cpp
#include <iostream>

class Obj {
public:
    Obj() { std::cout << "Construit\n"; }
    Obj(const Obj&) { std::cout << "Copié\n"; }
    Obj(Obj&&) { std::cout << "Déplacé\n"; }
};

// RVO (Return Value Optimization) — construction directe dans la cible
Obj creer_rvo() {
    return Obj(); // Le compilateur construit directement dans la variable appelante
}

// NRVO (Named RVO)
Obj creer_nrvo() {
    Obj obj;
    return obj; // Souvent optimisé aussi
}

int main() {
    Obj a = creer_rvo();   // "Construit" seulement (pas de copie/move)
    Obj b = creer_nrvo();  // Souvent "Construit" seulement
}
```

> **C++17 :** Le RVO est **garanti** pour les cas simples (prvalue). Le compilateur doit construire directement.

---

## Récapitulatif

| Concept | Description |
|---------|-------------|
| lvalue | Variable nommée, adressable |
| rvalue | Temporaire, résultat d'expression |
| `T&&` | Référence rvalue |
| Move constructor | Vole les ressources d'une rvalue |
| `std::move` | Cast vers rvalue-ref (pas un vrai move) |
| `std::forward` | Préserve la catégorie lvalue/rvalue |
| RVO/NRVO | Optimisation : élimination des copies au retour |
