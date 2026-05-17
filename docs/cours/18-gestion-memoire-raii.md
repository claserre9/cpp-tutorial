# Chapitre 18 — Gestion mémoire et RAII

## Table des matières

1. [Les trois durées de vie de la mémoire](#1-les-trois-durées-de-vie-de-la-mémoire)
2. [new/delete vs malloc/free](#2-newdelete-vs-mallocfree)
3. [RAII — Resource Acquisition Is Initialization](#3-raii--resource-acquisition-is-initialization)
4. [La règle des 5](#4-la-règle-des-5)
5. [Move semantics et transfert de propriété](#5-move-semantics-et-transfert-de-propriété)
6. [Fuites mémoire et Valgrind](#6-fuites-mémoire-et-valgrind)
7. [alignas, alignof et placement new](#7-alignas-alignof-et-placement-new)
8. [Allocateurs personnalisés](#8-allocateurs-personnalisés)
9. [Exercices](#9-exercices)

---

## 1. Les trois durées de vie de la mémoire

### Allocation statique

La mémoire est allouée au démarrage du programme et libérée à sa fin.

```cpp
// Variables globales et statiques
int compteurGlobal = 0;          // Durée de vie = programme entier
static double pi = 3.14159;      // Idem, mais portée fichier/fonction

void maFonction() {
    static int appelCount = 0;   // Initialisée une seule fois, persiste entre appels
    ++appelCount;
    std::cout << "Appelée " << appelCount << " fois\n";
}
```

**Avantages** : Rapide, pas d'overhead d'allocation.
**Inconvénients** : Taille fixe, risque de problèmes d'ordre d'initialisation.

### Allocation automatique (pile)

La mémoire est allouée sur la **pile** (stack) à l'entrée d'un bloc et libérée à sa sortie.

```cpp
void exemple() {
    int x = 42;              // Sur la pile
    double tableau[10];      // Tableau sur la pile (taille fixe, connue à la compilation)
    std::string s = "hello"; // L'objet string est sur la pile (son contenu peut être sur le tas)

    {
        int y = 10;          // y existe seulement dans ce bloc
    }
    // y n'existe plus ici
}
// x, tableau, s sont détruits ici
```

**Avantages** : Très rapide (incrément de pointeur), bonne localité de cache.
**Inconvénients** : Taille limitée (typiquement 1-8 MB), taille connue à la compilation.

### Allocation dynamique (tas)

La mémoire est allouée explicitement sur le **tas** (heap) et doit être libérée explicitement.

```cpp
int* p = new int(42);        // Allocation dynamique
delete p;                    // Libération explicite obligatoire !

int* tab = new int[100];     // Tableau dynamique
delete[] tab;                // Utiliser delete[] pour les tableaux !
```

**Avantages** : Taille dynamique, durée de vie contrôlée, peut dépasser la taille de pile.
**Inconvénients** : Plus lent, risque de fuites, fragmentation.

### Fragmentation mémoire

```
Fragmentation externe : beaucoup de petits blocs libres non contigus
┌──┬──┬──┬──┬──┬──┬──┬──┐
│A │  │B │  │C │  │D │  │  ← blocs alloués A,B,C,D et trous libres
└──┴──┴──┴──┴──┴──┴──┴──┘
Espace libre total = 4 blocs, mais aucun bloc contigu de 4 disponible !

Fragmentation interne : espace alloué mais non utilisé à l'intérieur d'un bloc
│ données (70 octets) │ padding (58 octets) │ ← 128 octets alloués
```

---

## 2. new/delete vs malloc/free

| | `new` / `delete` | `malloc` / `free` |
|---|---|---|
| En-tête | Aucun (`<new>` pour les overloads) | `<cstdlib>` |
| Appelle constructeur/destructeur | Oui | Non |
| Retourne un type | Type exact (`T*`) | `void*` (cast requis) |
| En cas d'échec | Lance `std::bad_alloc` | Retourne `nullptr` |
| Compatibilité | C++ uniquement | C et C++ |

```cpp
// Ne JAMAIS mélanger new/free ni malloc/delete !

// new
int* p1 = new int(42);
delete p1;  // OK

// malloc
int* p2 = (int*)malloc(sizeof(int));
*p2 = 42;
free(p2);   // OK

// INTERDIT :
int* p3 = new int(42);
free(p3);   // Comportement indéfini !

int* p4 = (int*)malloc(sizeof(int));
delete p4;  // Comportement indéfini !
```

### nothrow new

```cpp
#include <new>

// Version qui retourne nullptr au lieu de lancer
int* p = new(std::nothrow) int[1'000'000'000];
if (!p) {
    std::cerr << "Allocation échouée\n";
}
```

---

## 3. RAII — Resource Acquisition Is Initialization

**RAII** est le principe fondamental de la gestion de ressources en C++ : acquérir une ressource dans un constructeur et la libérer dans le destructeur.

Ainsi, toute ressource est automatiquement libérée dès que l'objet sort de sa portée (même en cas d'exception).

### Exemple : wrapper de fichier RAII

```cpp
#include <cstdio>
#include <stdexcept>
#include <string>

class Fichier {
    FILE* handle_;
public:
    explicit Fichier(const std::string& chemin, const char* mode = "r") {
        handle_ = std::fopen(chemin.c_str(), mode);
        if (!handle_)
            throw std::runtime_error("Impossible d'ouvrir : " + chemin);
        // Ressource ACQUISE dans le constructeur
    }

    ~Fichier() {
        if (handle_) {
            std::fclose(handle_);  // TOUJOURS libérée dans le destructeur
            handle_ = nullptr;
        }
    }

    // Non-copiable (la propriété du handle est exclusive)
    Fichier(const Fichier&) = delete;
    Fichier& operator=(const Fichier&) = delete;

    // Déplaçable
    Fichier(Fichier&& other) noexcept
        : handle_(other.handle_) {
        other.handle_ = nullptr; // Invalide l'original
    }

    FILE* get() const { return handle_; }
};

void traiter() {
    Fichier f("data.txt", "r");
    // Si une exception est lancée ici, f.~Fichier() est appelé
    // Le fichier est toujours fermé !
}
```

### RAII pour mutex

```cpp
#include <mutex>

std::mutex mtx;

void fonctionThread() {
    std::lock_guard<std::mutex> verrou(mtx); // Acquiert le mutex
    // Si une exception est lancée, le mutex est libéré automatiquement
    accederRessourcePartagee();
}
// Le mutex est libéré ici, automatiquement
```

---

## 4. La règle des 5

Si vous définissez l'un des 5 membres spéciaux, vous devrez probablement définir les 5 :

1. **Destructeur** — libère les ressources.
2. **Constructeur de copie** — copie profonde des ressources.
3. **Opérateur d'assignation par copie** — copie profonde + gestion de l'auto-assignation.
4. **Constructeur de déplacement** — transfert de propriété (C++11).
5. **Opérateur d'assignation par déplacement** — transfert de propriété (C++11).

```cpp
#include <algorithm>
#include <stdexcept>

class Tableau {
    int* data_;
    std::size_t taille_;
public:
    // Constructeur
    explicit Tableau(std::size_t n)
        : data_(new int[n]{}), taille_(n) {}

    // 1. Destructeur
    ~Tableau() {
        delete[] data_;
    }

    // 2. Constructeur de copie
    Tableau(const Tableau& other)
        : data_(new int[other.taille_]), taille_(other.taille_) {
        std::copy(other.data_, other.data_ + taille_, data_);
    }

    // 3. Opérateur d'assignation par copie (idiome copy-and-swap)
    Tableau& operator=(Tableau other) { // copie dans le paramètre
        swap(*this, other);            // échange les ressources
        return *this;                  // other détruit l'ancienne ressource
    }

    // 4. Constructeur de déplacement
    Tableau(Tableau&& other) noexcept
        : data_(other.data_), taille_(other.taille_) {
        other.data_   = nullptr;  // Invalide l'original
        other.taille_ = 0;
    }

    // 5. Opérateur d'assignation par déplacement
    Tableau& operator=(Tableau&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_   = other.data_;
            taille_ = other.taille_;
            other.data_   = nullptr;
            other.taille_ = 0;
        }
        return *this;
    }

    friend void swap(Tableau& a, Tableau& b) noexcept {
        using std::swap;
        swap(a.data_,   b.data_);
        swap(a.taille_, b.taille_);
    }

    std::size_t taille() const { return taille_; }
    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }
};
```

### La règle de 0

Si votre classe n'a pas de ressources brutes (utilise des `string`, `vector`, `unique_ptr`...), ne définissez **aucun** des 5 membres spéciaux — le compilateur génère les bonnes versions.

```cpp
// Règle de 0 : aucun des 5 membres spéciaux défini
class Personne {
    std::string nom_;         // gère sa propre mémoire
    std::vector<int> scores_; // gère sa propre mémoire
    std::unique_ptr<Adresse> adresse_; // gère sa propre mémoire
public:
    Personne(std::string nom) : nom_(std::move(nom)) {}
    // Copie, déplacement, destructeur : tous générés correctement
};
```

---

## 5. Move semantics et transfert de propriété

Les **move semantics** permettent de "voler" les ressources d'un objet temporaire au lieu de les copier.

```cpp
#include <iostream>
#include <utility>

class Buffer {
    char* data_;
    std::size_t taille_;
public:
    explicit Buffer(std::size_t n)
        : data_(new char[n]), taille_(n) {
        std::cout << "Construction Buffer(" << n << ")\n";
    }

    // Move constructor — "vole" les données
    Buffer(Buffer&& other) noexcept
        : data_(other.data_), taille_(other.taille_) {
        other.data_   = nullptr;
        other.taille_ = 0;
        std::cout << "Move construction\n";
    }

    ~Buffer() {
        delete[] data_;
        std::cout << "Destruction\n";
    }

    std::size_t taille() const { return taille_; }
};

Buffer creerBuffer() {
    Buffer local(1024);
    return local; // Optimisation RVO possible — sinon déplacement
}

int main() {
    Buffer b1(512);
    Buffer b2 = std::move(b1);  // Déplacement explicite
    // b1 est maintenant "vide" (data_ == nullptr)
    std::cout << "b2 taille : " << b2.taille() << "\n"; // 512

    Buffer b3 = creerBuffer(); // RVO ou déplacement
}
```

> **Important** : `std::move` est un **cast** vers une rvalue reference, pas un vrai déplacement. Le déplacement a lieu dans le constructeur ou opérateur d'assignation de déplacement.

---

## 6. Fuites mémoire et Valgrind

### Fuites mémoire courantes

```cpp
// Fuite 1 : oubli de delete
void fuite1() {
    int* p = new int(42);
    // return sans delete — fuite !
}

// Fuite 2 : exception avant delete
void fuite2() {
    int* p = new int(42);
    fonctionQuiPeutLancer(); // Si elle lance, delete jamais atteint
    delete p;
}

// Fuite 3 : réassignation de pointeur
void fuite3() {
    int* p = new int(42);
    p = new int(100); // L'ancien int(42) est perdu !
    delete p;
}

// Solution : smart pointers (voir chapitre 19)
void correct() {
    auto p = std::make_unique<int>(42);
    // Jamais de fuite, même si une exception est lancée
}
```

### Valgrind memcheck

```bash
# Compilation avec symboles de debug
g++ -g -O0 mon_programme.cpp -o mon_programme

# Analyse des fuites mémoire
valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         ./mon_programme

# Sortie typique :
# ==12345== LEAK SUMMARY:
# ==12345==    definitely lost: 40 bytes in 1 blocks
# ==12345==    indirectly lost: 0 bytes in 0 blocks
# ==12345==      possibly lost: 0 bytes in 0 blocks
# ==12345==    still reachable: 0 bytes in 0 blocks
# ==12345==         suppressed: 0 bytes in 0 blocks
```

### AddressSanitizer (ASan)

```bash
# Plus rapide que Valgrind, détecte aussi use-after-free, buffer overflow
g++ -fsanitize=address -fsanitize=leak -g -O1 mon_programme.cpp -o mon_programme
./mon_programme

# Sortie typique pour un use-after-free :
# =================================================================
# ==12345==ERROR: AddressSanitizer: heap-use-after-free on address 0x...
# READ of size 4 at 0x... thread T0
#     #0 0x... in main mon_programme.cpp:15
```

---

## 7. alignas, alignof et placement new

### Alignement mémoire

```cpp
#include <cstddef>
#include <iostream>

// Vérifier l'alignement d'un type
std::cout << "alignof(char)   = " << alignof(char)   << "\n"; // 1
std::cout << "alignof(int)    = " << alignof(int)    << "\n"; // 4
std::cout << "alignof(double) = " << alignof(double) << "\n"; // 8

// Forcer un alignement plus grand
alignas(64) char cache_line[64]; // Aligné sur une ligne de cache
alignas(16) float vecteur_simd[4]; // Aligné pour SIMD SSE

struct alignas(32) VecteurAVX {
    float data[8]; // 8 floats alignés sur 32 octets pour AVX
};

std::cout << "alignof(VecteurAVX) = " << alignof(VecteurAVX) << "\n"; // 32
```

### Placement new

Le **placement new** construit un objet dans de la mémoire déjà allouée :

```cpp
#include <new>

// Allocation d'un buffer brut
alignas(int) char buffer[sizeof(int) * 10];

// Construction d'un int dans le buffer (sans allocation)
int* p = new(buffer) int(42);
std::cout << *p << "\n"; // 42

// IMPORTANT : appeler le destructeur manuellement (pas delete !)
p->~int(); // Pour les types primitifs, trivial — mais bonne habitude

// Exemple plus réaliste : pool mémoire
alignas(std::string) char pool[sizeof(std::string) * 5];

std::string* s = new(pool) std::string("hello");
// Utilisation...
s->~std::string(); // Destructeur appelé manuellement
```

### Utilisation dans un pool mémoire simple

```cpp
template<typename T, std::size_t N>
class PoolStatique {
    alignas(T) char buffer_[sizeof(T) * N];
    bool occupe_[N] = {};
    std::size_t suivant_ = 0;
public:
    T* allouer() {
        if (suivant_ >= N) return nullptr;
        occupe_[suivant_] = true;
        return reinterpret_cast<T*>(buffer_ + suivant_++ * sizeof(T));
    }

    void liberer(T* p) {
        p->~T(); // Appel manuel du destructeur
        std::size_t idx = (reinterpret_cast<char*>(p) - buffer_) / sizeof(T);
        occupe_[idx] = false;
    }
};
```

---

## 8. Allocateurs personnalisés

Les conteneurs STL acceptent un **allocateur** personnalisé comme paramètre template, permettant de contrôler la source de la mémoire.

```cpp
#include <memory>
#include <vector>
#include <iostream>

// Allocateur de trace (log chaque allocation/désallocation)
template<typename T>
struct AllocateurTrace {
    using value_type = T;

    AllocateurTrace() = default;
    template<typename U>
    AllocateurTrace(const AllocateurTrace<U>&) noexcept {}

    T* allocate(std::size_t n) {
        std::cout << "Allocation de " << n * sizeof(T) << " octets\n";
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, std::size_t n) noexcept {
        std::cout << "Désallocation de " << n * sizeof(T) << " octets\n";
        ::operator delete(p);
    }
};

template<typename T, typename U>
bool operator==(const AllocateurTrace<T>&, const AllocateurTrace<U>&) { return true; }

int main() {
    // vector avec allocateur personnalisé
    std::vector<int, AllocateurTrace<int>> v;
    v.push_back(1);  // Allocation de 4 octets (ou plus selon la stratégie)
    v.push_back(2);  // Peut déclencher réallocation
}
```

### Polymorphic Memory Resource (C++17)

```cpp
#include <memory_resource>
#include <vector>
#include <array>

int main() {
    // Buffer statique de 1 Ko
    std::array<std::byte, 1024> buffer;
    std::pmr::monotonic_buffer_resource ressource(buffer.data(), buffer.size());

    // Vecteur qui alloue dans le buffer — pas de malloc !
    std::pmr::vector<int> v(&ressource);
    for (int i = 0; i < 10; ++i) v.push_back(i);

    // Pool de blocs fixes
    std::pmr::unsynchronized_pool_resource pool;
    std::pmr::vector<std::pmr::string> strings(&pool);
    strings.emplace_back("bonjour");
    strings.emplace_back("monde");
}
```

---

## 9. Exercices

### Exercice 1 — Règle des 5
Implémentez une classe `ChaineManuelle` qui gère un `char*` alloué dynamiquement. Implémentez les 5 membres spéciaux et vérifiez avec Valgrind qu'il n'y a aucune fuite.

### Exercice 2 — RAII socket
Créez un wrapper RAII pour un descripteur de fichier POSIX (`open`/`close`). Assurez-vous qu'il est déplaçable mais non copiable.

### Exercice 3 — Pool mémoire
Implémentez un `Pool<T, N>` allouant N objets dans un buffer statique. Mesurez la différence de performance par rapport à `new`/`delete` pour l'allocation de 100 000 petits objets.

### Exercice 4 — Alignement SIMD
Créez une classe `VecteurFloat4` dont les 4 floats sont garantis alignés sur 16 octets. Vérifiez avec `alignof` et l'adresse réelle.

---

*Chapitre suivant : [19 — Smart Pointers](19-smart_pointers.md)*
