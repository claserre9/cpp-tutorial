# Annexe D — Bonnes pratiques C++

## C++ Core Guidelines — Résumé

Les [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) définissent les bonnes pratiques modernes.

---

## Nommage

```cpp
// Classes et types : PascalCase
class CompteBancaire {};
struct Point3D {};
using MonType = std::vector<int>;

// Variables et fonctions : camelCase ou snake_case (cohérence avant tout)
int nombreEtudiants = 0;
int nombre_etudiants = 0;
void calculerMoyenne();

// Constantes : MAJUSCULES ou kCamelCase
const int MAX_TAILLE = 100;
constexpr int kMaxTaille = 100;

// Membres privés : suffixe ou préfixe
int m_largeur;   // style m_
int largeur_;    // style suffixe_

// Templates : T, U, V ou noms descriptifs
template<typename T>
template<typename Container>
template<typename Key, typename Value>
```

---

## Règle de 0 / 3 / 5

```cpp
// Règle de 0 : préférer ne rien définir (laisser le compilateur)
class SimplePOD {
    int x;
    std::string nom; // string gère sa propre mémoire
    // Pas de destructeur, pas de copie/move définis → tout généré correctement
};

// Règle de 5 : si vous en définissez un, définissez les 5
class GestionRessource {
    // Destructeur, copie ctor, copie assign, move ctor, move assign
};
```

---

## Const correctness

```cpp
// Tout ce qui peut être const doit l'être
const int MAX = 100;
constexpr double PI = 3.14159;

// Paramètres
void afficher(const std::string& s);  // pas de copie, pas de modification
void modifier(std::string& s);         // modification nécessaire

// Méthodes
class Vecteur {
    double x, y;
public:
    double norme() const;          // ne modifie pas l'objet
    void normaliser();             // modifie l'objet
    const double& getX() const;   // retourne ref constante
};

// Variables locales
const auto resultat = calculer();
for (const auto& elem : collection) { /* ... */ }
```

---

## RAII everywhere

```cpp
// MAL : gestion manuelle
FILE* f = fopen("test.txt", "r");
// ... si exception ici → fuite !
fclose(f);

// BIEN : RAII
class Fichier {
    FILE* f;
public:
    Fichier(const char* nom) : f(fopen(nom, "r")) {
        if (!f) throw std::runtime_error("Impossible d'ouvrir");
    }
    ~Fichier() { if (f) fclose(f); }
    // Non-copiable
    Fichier(const Fichier&) = delete;
    Fichier& operator=(const Fichier&) = delete;
};

// MIEUX : std::ifstream
#include <fstream>
std::ifstream ifs("test.txt");
// Fermeture automatique à la fin du scope
```

---

## Préférer les algorithmes aux boucles brutes

```cpp
std::vector<int> v = {5, 1, 8, 3, 9};

// MAL : boucle brute
int somme = 0;
for (int x : v) somme += x;

// BIEN : algorithme
int somme = std::accumulate(v.begin(), v.end(), 0);

// MAL
std::vector<int> pairs;
for (int x : v) if (x % 2 == 0) pairs.push_back(x);

// BIEN
std::vector<int> pairs;
std::copy_if(v.begin(), v.end(), std::back_inserter(pairs),
             [](int x){ return x % 2 == 0; });

// ENCORE MIEUX (C++20)
auto pairs = v | std::views::filter([](int x){ return x % 2 == 0; });
```

---

## Éviter les macros

```cpp
// MAL : macro
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CARRE(x)  ((x) * (x))
#define PI 3.14159

// BIEN : constexpr et inline
constexpr double PI = 3.14159;
template<typename T> constexpr T max_val(T a, T b) { return a > b ? a : b; }
template<typename T> constexpr T carre(T x) { return x * x; }

// Seules exceptions : gardes d'inclusion, macros de log conditionnel
#pragma once
#ifdef DEBUG
#define LOG(x) std::cerr << x << "\n"
#else
#define LOG(x)
#endif
```

---

## Smart pointers et propriété

```cpp
// Règle : préférez unique_ptr, utilisez shared_ptr si propriété partagée
// N'utilisez jamais new/delete directement (ou très rarement)

// Propriété unique
auto p = std::make_unique<Widget>();
auto obj = std::make_unique<std::vector<int>>(100);

// Propriété partagée (si vraiment nécessaire)
auto shared = std::make_shared<Ressource>();

// Passage : raw pointer ou référence si pas de transfert de propriété
void utiliser(const Widget* w);  // peut être nullptr
void utiliser(const Widget& w);  // garanti non-null
void prendre(std::unique_ptr<Widget> w); // transfert de propriété
```

---

## Erreurs à éviter

```cpp
// ❌ Comparaison float avec ==
double d = 0.1 + 0.2;
if (d == 0.3) { /* ne s'exécutera probablement pas */ }
// ✅
if (std::abs(d - 0.3) < 1e-9) { /* OK */ }

// ❌ Tableau de taille variable (VLA) — non standard en C++
int n; std::cin >> n;
int arr[n]; // INTERDIT en C++
// ✅
std::vector<int> arr(n);

// ❌ using namespace std dans un header
// (pollue l'espace de noms de tous les incluants)
// ✅ using namespace std; seulement dans .cpp localement

// ❌ Retourner un pointeur/référence vers variable locale
int& mauvais() {
    int x = 5;
    return x; // UB : x est détruit
}
// ✅
int bon() { return 5; } // copie de valeur

// ❌ delete sans nullptr check préalable — inutile, delete nullptr est OK
delete ptr; // OK même si ptr == nullptr

// ❌ Casting à la C : (int*)ptr
// ✅ static_cast<int*>(ptr) — vérifié à la compilation

// ❌ std::endl — flush inutile (lent)
std::cout << "fin" << std::endl;
// ✅
std::cout << "fin\n";
```

---

## Performance

- **Passez par const-ref** les gros objets (`std::string`, `std::vector`, classes)
- **Utilisez `reserve()`** sur les vecteurs si vous connaissez la taille finale
- **Préférez `emplace_back`** à `push_back` pour les types non-triviaux
- **Évitez la copie** des lambdas avec captures larges
- **Profilez avant d'optimiser** (perf, valgrind --callgrind, gprof)
- **Cache-friendly** : accès séquentiel en mémoire (struct of arrays vs array of structs)
- **`std::string_view`** à la place de `const std::string&` quand possible

---

## clang-format

```yaml
# .clang-format
BasedOnStyle: Google
IndentWidth: 4
ColumnLimit: 100
AllowShortFunctionsOnASingleLine: Inline
BreakBeforeBraces: Attach
```

```bash
clang-format -i fichier.cpp   # formater en place
clang-format --dry-run fichier.cpp  # vérifier sans modifier
```
