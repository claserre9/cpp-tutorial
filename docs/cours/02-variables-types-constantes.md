# Chapitre 2 : Variables et Types de Données

## Table des matières

1. [Déclaration vs Définition](#déclaration-vs-définition)
2. [Types entiers](#types-entiers)
3. [Types flottants](#types-flottants)
4. [Types caractères](#types-caractères)
5. [Le type booléen](#le-type-booléen)
6. [Le type void](#le-type-void)
7. [Déduction de type avec auto](#déduction-de-type-avec-auto)
8. [Constantes : const et constexpr](#constantes--const-et-constexpr)
9. [Types non signés](#types-non-signés)
10. [Littéraux](#littéraux)
11. [Alias de types](#alias-de-types)
12. [sizeof et limites](#sizeof-et-limites)
13. [Résumé des concepts clés](#résumé-des-concepts-clés)

---

## Déclaration vs Définition

### La déclaration

Une **déclaration** informe le compilateur de l'existence et du type d'une entité (variable, fonction, classe...) sans allouer de mémoire ni fournir de valeur.

```cpp
// Déclaration d'une variable externe (définie ailleurs)
extern int compteur;

// Déclaration d'une fonction (le prototype)
int additionner(int a, int b);

// Déclaration d'une classe (forward declaration)
class Voiture;
```

### La définition

Une **définition** alloue la mémoire et fournit la valeur initiale (ou une valeur par défaut). Toute définition est aussi une déclaration.

```cpp
// Définition d'une variable (alloue de la mémoire)
int compteur;           // Définition sans initialisation (valeur indéfinie si locale)
int age = 25;           // Définition avec initialisation
int score{0};           // Initialisation uniforme (C++11, recommandée)
int points(100);        // Initialisation directe

// Définition d'une fonction
int additionner(int a, int b) {
    return a + b;
}
```

### Initialisation uniforme (C++11)

C++11 introduit la syntaxe avec accolades `{}`, appelée **initialisation uniforme** ou **brace initialization** :

```cpp
int a{42};           // Initialisation uniforme
int b{};             // Initialisation à zéro (0 pour int)
double pi{3.14159};
std::string s{"bonjour"};
std::vector<int> v{1, 2, 3, 4, 5};

// Avantage : détecte les conversions "rétrécissantes" (narrowing)
int x{3.14};  // ERREUR : perte de données (3.14 → int)
int y = 3.14; // Fonctionne (avec avertissement) : y = 3
```

> **Bonne pratique** : Préférez l'initialisation uniforme `{}`. Elle est cohérente pour tous les types et prévient les conversions implicites dangereuses.

### La règle "Une Définition" (ODR)

En C++, une entité ne peut être **définie qu'une seule fois** dans l'ensemble du programme (One Definition Rule). Elle peut être **déclarée** plusieurs fois.

```cpp
// fichier_a.cpp
int valeur = 42;  // Définition : OK

// fichier_b.cpp
int valeur = 10;  // ERREUR : double définition à l'édition des liens

// fichier_b.cpp (correct)
extern int valeur;  // Déclaration seulement : OK
```

---

## Types entiers

### Les types entiers fondamentaux

C++ propose plusieurs types entiers de taille variable :

```cpp
short s = 32767;           // Généralement 16 bits : -32768 à 32767
int i = 2147483647;        // Généralement 32 bits : -2^31 à 2^31-1
long l = 2147483647L;      // Au moins 32 bits (souvent 64 bits sur Linux/macOS)
long long ll = 9223372036854775807LL;  // Au moins 64 bits

// Les suffixes dans les littéraux
int    a = 42;       // int
long   b = 42L;      // long
long long c = 42LL;  // long long
```

### Tailles garanties par la norme

La norme C++ garantit des **tailles minimales**, pas des tailles exactes :

| Type | Taille minimale | Taille typique (64 bits) | Plage (signé) |
|------|----------------|--------------------------|---------------|
| `char` | 8 bits | 8 bits | -128 à 127 |
| `short` | 16 bits | 16 bits | -32 768 à 32 767 |
| `int` | 16 bits | 32 bits | -2 147 483 648 à 2 147 483 647 |
| `long` | 32 bits | 64 bits (Linux/macOS) / 32 bits (Windows) | dépend |
| `long long` | 64 bits | 64 bits | -9,2 × 10^18 à 9,2 × 10^18 |

### Types à taille fixe (recommandés)

Pour éviter les ambiguïtés de taille, utilisez les types à taille fixe de `<cstdint>` :

```cpp
#include <cstdint>

int8_t  a;   // Exactement 8 bits signé  (-128 à 127)
int16_t b;   // Exactement 16 bits signé (-32768 à 32767)
int32_t c;   // Exactement 32 bits signé
int64_t d;   // Exactement 64 bits signé

uint8_t  ua;  // 8 bits non signé  (0 à 255)
uint16_t ub;  // 16 bits non signé (0 à 65535)
uint32_t uc;  // 32 bits non signé (0 à 4 294 967 295)
uint64_t ud;  // 64 bits non signé

// Types "le plus rapide" pour une taille minimale donnée
int_fast32_t rapide;   // Entier signé le plus rapide avec au moins 32 bits
```

> **Conseil** : Dans du code portable et critique, préférez `int32_t`, `uint64_t`, etc. à `int`, `long`. Cela rend les intentions claires et le code prévisible sur toutes les plateformes.

---

## Types flottants

### Les trois types flottants

```cpp
float       f = 3.14f;          // Simple précision : ~6-7 chiffres significatifs
double      d = 3.14159265358;  // Double précision : ~15-16 chiffres significatifs
long double ld = 3.14159265358979323846L; // Précision étendue (80 ou 128 bits selon plateforme)
```

| Type | Taille typique | Chiffres significatifs | Plage approximative |
|------|---------------|----------------------|---------------------|
| `float` | 32 bits | ~6-7 | ±3.4 × 10^38 |
| `double` | 64 bits | ~15-16 | ±1.8 × 10^308 |
| `long double` | 80 ou 128 bits | ~18-19 | encore plus grand |

### Notation scientifique

```cpp
double planck = 6.626e-34;   // 6.626 × 10^-34
double avogadro = 6.022e23;  // 6.022 × 10^23
float  petit = 1.5e-6f;      // 1.5 × 10^-6 en float
```

### Problème de précision des flottants

Les nombres flottants sont représentés en base 2, ce qui cause des erreurs de précision :

```cpp
#include <iostream>
#include <iomanip>

int main() {
    double a = 0.1;
    double b = 0.2;
    double c = a + b;
    
    std::cout << std::setprecision(17);
    std::cout << "0.1 + 0.2 = " << c << std::endl;
    // Affiche : 0.1 + 0.2 = 0.30000000000000004
    
    // Comparaison flottante INCORRECTE
    if (c == 0.3) {
        std::cout << "Égaux" << std::endl;  // Ne s'affiche jamais !
    }
    
    // Comparaison flottante CORRECTE
    #include <cmath>
    const double EPSILON = 1e-10;
    if (std::abs(c - 0.3) < EPSILON) {
        std::cout << "Approximativement égaux" << std::endl;  // OK
    }
    
    return 0;
}
```

> **Attention** : Ne jamais comparer des flottants avec `==` ! Toujours utiliser une tolérance (`epsilon`). Les nombres flottants représentent des approximations, pas des valeurs exactes.

---

## Types caractères

### char

Le type `char` stocke un seul caractère ASCII. Sa taille est toujours **1 octet (8 bits)**, mais il peut être signé ou non signé selon la plateforme.

```cpp
char c = 'A';           // Caractère littéral entre apostrophes simples
char newline = '\n';    // Caractère de saut de ligne
char tab = '\t';        // Tabulation
char null_char = '\0';  // Caractère nul (fin de chaîne C)
char bslash = '\\';     // Antislash

// Un char est aussi un petit entier
char c2 = 65;           // 'A' (code ASCII 65)
std::cout << c2;        // Affiche 'A'
std::cout << (int)c2;   // Affiche 65

// Tableau de caractères = chaîne C-style
char mot[] = "bonjour";  // 7 caractères + '\0' = 8 octets
```

### wchar_t

Pour les caractères Unicode larges (16 ou 32 bits selon la plateforme) :

```cpp
#include <cwchar>
wchar_t w = L'é';        // Préfixe L pour les littéraux larges
wchar_t* str = L"Héllo"; // Chaîne large
```

### char8_t, char16_t, char32_t (C++11 / C++20)

```cpp
char8_t  c8  = u8'a';   // UTF-8  (C++20, 8 bits)
char16_t c16 = u'é';    // UTF-16 (C++11, 16 bits)
char32_t c32 = U'😀';   // UTF-32 (C++11, 32 bits)

// Chaînes Unicode
const char8_t*  s8  = u8"Bonjour";   // UTF-8
const char16_t* s16 = u"Bonjour";    // UTF-16
const char32_t* s32 = U"Bonjour";    // UTF-32
```

### Caractères d'échappement

| Séquence | Signification |
|----------|---------------|
| `'\n'` | Saut de ligne |
| `'\t'` | Tabulation horizontale |
| `'\r'` | Retour chariot |
| `'\\'` | Antislash |
| `'\''` | Apostrophe |
| `'\"'` | Guillemet double |
| `'\0'` | Caractère nul |
| `'\a'` | Sonnerie (bell) |
| `'\xNN'` | Caractère hexadécimal |

---

## Le type booléen

```cpp
bool vrai  = true;   // Valeur vraie (représentée par 1)
bool faux  = false;  // Valeur fausse (représentée par 0)

// Contexte booléen
int n = 42;
bool b = n;          // true (tout entier non nul est true)
bool b2 = 0;         // false

// Affichage
std::cout << vrai;              // Affiche 1
std::cout << faux;              // Affiche 0
std::cout << std::boolalpha;    // Active l'affichage "true"/"false"
std::cout << vrai;              // Affiche "true"
std::cout << faux;              // Affiche "false"
std::cout << std::noboolalpha;  // Revenir à 1/0

// Opérations logiques
bool a = true, b3 = false;
bool et  = a && b3;  // false
bool ou  = a || b3;  // true
bool non = !a;       // false
```

> **Note** : La taille d'un `bool` est au moins 1 octet en C++ (même si 1 bit serait suffisant). En pratique, c'est souvent 1 octet.

---

## Le type void

`void` signifie "aucun type" et s'utilise dans trois contextes :

```cpp
// 1. Fonction qui ne retourne rien
void afficher_bonjour() {
    std::cout << "Bonjour !" << std::endl;
    // Pas de return (ou return; sans valeur)
}

// 2. Pointeur générique (peut pointer vers n'importe quel type)
void* ptr_generique;
int x = 42;
ptr_generique = &x;  // OK : pointeur void peut pointer vers int
// *ptr_generique = 10; // ERREUR : on ne peut pas déréférencer un void*
int* ptr_int = static_cast<int*>(ptr_generique);  // Cast nécessaire

// 3. Paramètre vide (style C, rare en C++ moderne)
void fonction(void) { }  // Équivalent à void fonction() { }
```

---

## Déduction de type avec auto

### Le mot-clé `auto`

`auto` demande au compilateur de déduire automatiquement le type d'une variable à partir de son initialisation :

```cpp
auto i = 42;           // int
auto d = 3.14;         // double
auto f = 3.14f;        // float
auto s = "bonjour";    // const char*
auto b = true;         // bool

#include <string>
auto str = std::string{"bonjour"};  // std::string

#include <vector>
auto v = std::vector<int>{1, 2, 3}; // std::vector<int>

// auto avec modificateurs
auto& ref = i;         // int& (référence sur int)
const auto& cref = i;  // const int& (référence constante)
auto* ptr = &i;        // int* (pointeur sur int)
```

### Quand utiliser `auto` ?

```cpp
// BON : évite de répéter un type long
std::map<std::string, std::vector<int>>::iterator it = m.begin();
auto it2 = m.begin();  // Beaucoup plus lisible !

// BON : dans les boucles range-based
for (auto& elem : vec) { /* ... */ }
for (const auto& [cle, val] : map) { /* ... */ }  // Structured binding (C++17)

// ATTENTION : peut cacher le type réel
auto x = fonction_complexe();  // Quel type retourne-t-elle ?

// ATTENTION : auto perd les qualificateurs const et ref
const int CI = 10;
auto a = CI;   // a est int, pas const int !
auto& b = CI;  // b est const int& (OK, référence conserve const)
```

### `auto` dans les fonctions (C++14)

```cpp
// Déduction du type de retour
auto carre(int x) { return x * x; }  // retourne int

// Avec decltype (C++11)
auto ajouter(int a, double b) -> decltype(a + b) {
    return a + b;
}
```

> **Conseil** : Utilisez `auto` quand le type est évident ou redondant. Évitez-le quand il rend le code moins lisible (par exemple, dans les APIs publiques ou les variables importantes).

---

## Constantes : const et constexpr

### Le mot-clé `const`

`const` indique qu'une variable ne peut pas être modifiée après initialisation :

```cpp
const int MAX_TAILLE = 100;
const double PI = 3.14159265358979;
const std::string PAYS = "France";

// MAX_TAILLE = 200;  // ERREUR : modification d'une constante

// const dans les paramètres de fonction
void afficher(const std::string& s) {
    // s = "autre";  // ERREUR : s est const
    std::cout << s;
}

// Pointeur et const : attention à la position !
int valeur = 42;
const int* ptr1 = &valeur;   // Pointeur sur int constant (la valeur est const)
int* const ptr2 = &valeur;   // Pointeur constant sur int (le pointeur est const)
const int* const ptr3 = &valeur;  // Pointeur constant sur int constant

*ptr1 = 10;   // ERREUR : *ptr1 est const
ptr1 = nullptr; // OK : ptr1 lui-même n'est pas const

*ptr2 = 10;   // OK : *ptr2 n'est pas const
ptr2 = nullptr; // ERREUR : ptr2 est const
```

### Le mot-clé `constexpr`

`constexpr` garantit que la valeur est calculée **au moment de la compilation** :

```cpp
constexpr int COTE = 5;
constexpr int SURFACE = COTE * COTE;  // Calculé à la compilation : 25

// constexpr functions
constexpr int factorielle(int n) {
    return n <= 1 ? 1 : n * factorielle(n - 1);
}

constexpr int fact5 = factorielle(5);  // Calculé à la compilation : 120

// Peut aussi être utilisé à l'exécution si nécessaire
int n;
std::cin >> n;
int result = factorielle(n);  // Calculé à l'exécution

// Tableau de taille constante
int tableau[COTE];         // OK : COTE est constexpr
int tableau2[SURFACE];     // OK
// int taille = 5;
// int tableau3[taille];   // ERREUR ou VLA selon compilateur
```

### `const` vs `constexpr`

| Aspect | `const` | `constexpr` |
|--------|---------|-------------|
| Moment d'évaluation | Exécution (généralement) | Compilation (garanti) |
| Peut dépendre de valeurs runtime | Oui | Non |
| Utilisable comme taille de tableau | Parfois | Toujours |
| Peut s'appliquer aux fonctions | Non (sauf membres) | Oui |

```cpp
int n;
std::cin >> n;
const int cn = n;       // OK : const peut être initialisé à l'exécution
// constexpr int ce = n; // ERREUR : constexpr doit être connu à la compilation

constexpr int MAX = 100;  // Toujours à la compilation
const int MAX2 = 100;     // Probablement à la compilation (optimisation), mais pas garanti
```

> **Règle** : Préférez `constexpr` à `const` pour les valeurs vraiment constantes connues à la compilation. Utilisez `const` pour les valeurs constantes initialisées à l'exécution ou pour marquer des paramètres immuables.

---

## Types non signés

Un type **non signé (unsigned)** ne peut stocker que des valeurs positives, mais sa plage est doublée :

```cpp
unsigned int ui = 4294967295u;   // 0 à 4 294 967 295 (2^32 - 1)
unsigned short us = 65535u;      // 0 à 65 535
unsigned long ul = 1234567890ul;
unsigned long long ull = 18446744073709551615ull;  // 2^64 - 1

// Équivalents
unsigned int a = 42u;
unsigned b = 42u;  // unsigned seul = unsigned int
```

### Débordement (overflow)

Le comportement en cas de débordement diffère selon le type :

```cpp
// Signé : comportement indéfini (Undefined Behavior !) - NE PAS FAIRE
int max_int = 2147483647;
int overflow = max_int + 1;  // Comportement indéfini !

// Non signé : modulo 2^N (comportement défini)
unsigned int max_u = 4294967295u;
unsigned int wrap = max_u + 1u;  // 0 (wrapping défini)
```

### Pièges avec les unsigned

```cpp
unsigned int a = 5u;
unsigned int b = 10u;
unsigned int diff = a - b;  // PAS -5 ! Mais 4294967291 (wrapping)

// Comparaison signée/non signée : piège classique
std::vector<int> v = {1, 2, 3};
int n = v.size();  // Avertissement : size() retourne un unsigned !
for (int i = 0; i < (int)v.size(); ++i) { }  // Cast explicite

// Boucle avec unsigned qui va trop loin
for (unsigned i = 10; i >= 0; --i) {  // BOUCLE INFINIE ! i >= 0 toujours vrai
    // ...
}
```

> **Attention** : Les types `unsigned` sont subtils. Évitez-les sauf pour les cas où vous avez besoin de la plage étendue ou du comportement de wrapping. Pour les tailles/indices, utilisez `std::size_t`.

---

## Littéraux

### Littéraux entiers

```cpp
int decimal     = 255;      // Décimal (base 10)
int hexadecimal = 0xFF;     // Hexadécimal (préfixe 0x ou 0X) = 255
int octal       = 0377;     // Octal (préfixe 0) = 255
int binaire     = 0b11111111; // Binaire (préfixe 0b, C++14) = 255

// Séparateur de chiffres (apostrophe, C++14)
int million         = 1'000'000;
long long gros      = 1'000'000'000'000LL;
int hex_lisible     = 0xFF'00'AA;
int bin_lisible     = 0b1111'0000'1010'0101;
```

### Littéraux flottants

```cpp
double d1 = 3.14;       // double
double d2 = 3.;         // double : 3.0
double d3 = .14;        // double : 0.14
float  f1 = 3.14f;      // float (suffixe f ou F)
float  f2 = 3.14F;
long double ld = 3.14L; // long double (suffixe l ou L)

// Notation scientifique
double nano = 1e-9;      // 0.000000001
double mega = 1e6;       // 1000000.0
float  small = 2.5e-3f;  // 0.0025

// Hexadécimal flottant (C++17)
double hex_float = 0x1.8p1;  // 1.5 * 2^1 = 3.0
```

### Littéraux caractères et chaînes

```cpp
char c = 'A';               // Caractère simple
wchar_t wc = L'é';          // Large character
char16_t c16 = u'é';        // UTF-16
char32_t c32 = U'😀';       // UTF-32

const char* s1 = "bonjour"; // Chaîne C classique
const wchar_t* ws = L"bonjour";  // Chaîne large
const char* utf8 = u8"héllo";    // UTF-8

// Raw string literals (C++11) : pas d'interprétation des \
const char* chemin = R"(C:\Users\Alice\Documents)";
const char* regex  = R"(\d+\.\d+)";  // Regex sans double-antislash
const char* multiligne = R"(
    Ligne 1
    Ligne 2
    Ligne 3
)";

// Délimiteur personnalisé (pour inclure des ) dans la raw string)
const char* avec_paren = R"delim(Hello (World))delim";
```

### Littéraux définis par l'utilisateur (C++11)

```cpp
// La bibliothèque standard fournit des suffixes
#include <chrono>
using namespace std::chrono_literals;
auto duree = 42ms;    // 42 millisecondes
auto pause = 1s;      // 1 seconde
auto long_time = 2h;  // 2 heures

#include <string>
using namespace std::string_literals;
auto str = "bonjour"s;  // std::string (pas const char*)
```

---

## Alias de types

### `using` (C++11, recommandé)

```cpp
// Syntaxe moderne avec using
using Entier = int;
using Reel = double;
using MatriceInt = std::vector<std::vector<int>>;
using Chaine = std::string;

Entier a = 42;
Reel pi = 3.14;
MatriceInt m = {{1, 2}, {3, 4}};

// Alias de template (impossible avec typedef)
template<typename T>
using Vecteur = std::vector<T>;

Vecteur<int> v = {1, 2, 3};       // std::vector<int>
Vecteur<std::string> sv = {"a", "b"};  // std::vector<std::string>

// Utile pour raccourcir les types longs
using IterateurMap = std::map<std::string, int>::iterator;
IterateurMap it = monMap.begin();
```

### `typedef` (style ancien)

```cpp
// Ancien style (C et C++)
typedef int Entier;
typedef double Reel;
typedef std::vector<std::vector<int>> MatriceInt;

// Limitation : pas de typedef template directement
// typedef std::vector<T> Vecteur<T>;  // ERREUR
```

> **Recommandation** : Utilisez toujours `using` (C++11) plutôt que `typedef`. La syntaxe est plus lisible et `using` supporte les templates.

---

## sizeof et limites

### L'opérateur `sizeof`

`sizeof` retourne la taille en octets d'un type ou d'une expression. C'est une constante de compilation.

```cpp
#include <iostream>

int main() {
    // sizeof sur des types
    std::cout << "char        : " << sizeof(char)        << " octet(s)\n";
    std::cout << "short       : " << sizeof(short)       << " octet(s)\n";
    std::cout << "int         : " << sizeof(int)         << " octet(s)\n";
    std::cout << "long        : " << sizeof(long)        << " octet(s)\n";
    std::cout << "long long   : " << sizeof(long long)   << " octet(s)\n";
    std::cout << "float       : " << sizeof(float)       << " octet(s)\n";
    std::cout << "double      : " << sizeof(double)      << " octet(s)\n";
    std::cout << "long double : " << sizeof(long double) << " octet(s)\n";
    std::cout << "bool        : " << sizeof(bool)        << " octet(s)\n";
    std::cout << "pointer     : " << sizeof(void*)       << " octet(s)\n";
    
    // sizeof sur des variables
    int tableau[10];
    std::cout << "tableau[10] : " << sizeof(tableau) << " octets\n";  // 40
    std::cout << "nb elements : " << sizeof(tableau) / sizeof(tableau[0]) << "\n";  // 10
    
    return 0;
}
```

**Sortie typique sur un système 64 bits Linux :**
```
char        : 1 octet(s)
short       : 2 octet(s)
int         : 4 octet(s)
long        : 8 octet(s)
long long   : 8 octet(s)
float       : 4 octet(s)
double      : 8 octet(s)
long double : 16 octet(s)
bool        : 1 octet(s)
pointer     : 8 octet(s)
```

### Les limites des types : `<limits>`

```cpp
#include <iostream>
#include <limits>

int main() {
    // Valeurs min/max pour les types entiers
    std::cout << "int min : " << std::numeric_limits<int>::min() << "\n";
    std::cout << "int max : " << std::numeric_limits<int>::max() << "\n";
    std::cout << "uint max: " << std::numeric_limits<unsigned int>::max() << "\n";
    
    // Propriétés des flottants
    std::cout << "double min    : " << std::numeric_limits<double>::min() << "\n";
    std::cout << "double max    : " << std::numeric_limits<double>::max() << "\n";
    std::cout << "double epsilon: " << std::numeric_limits<double>::epsilon() << "\n";
    std::cout << "double digits : " << std::numeric_limits<double>::digits10 << "\n";
    
    // Vérifier si un type est signé
    std::cout << "int signé     : " << std::numeric_limits<int>::is_signed << "\n";
    std::cout << "uint signé    : " << std::numeric_limits<unsigned>::is_signed << "\n";
    
    // Infini et NaN pour les flottants
    double inf = std::numeric_limits<double>::infinity();
    double nan = std::numeric_limits<double>::quiet_NaN();
    
    #include <cmath>
    std::cout << std::isinf(inf) << "\n";  // 1 (true)
    std::cout << std::isnan(nan) << "\n";  // 1 (true)
    
    return 0;
}
```

### Constantes prédéfinies (style C, déconseillé mais fréquent)

```cpp
#include <climits>  // Limites des entiers
#include <cfloat>   // Limites des flottants

// Entiers
INT_MIN;    // -2 147 483 648
INT_MAX;    //  2 147 483 647
UINT_MAX;   //  4 294 967 295
LLONG_MAX;  //  9 223 372 036 854 775 807

// Flottants
FLT_MAX;    // ~3.4 × 10^38
DBL_MAX;    // ~1.8 × 10^308
DBL_EPSILON; // ~2.2 × 10^-16
```

---

## Résumé des concepts clés

### Tableau récapitulatif des types

| Type | Taille | Plage (signé) | Usage typique |
|------|--------|---------------|---------------|
| `bool` | 1 octet | true/false | Valeurs logiques |
| `char` | 1 octet | -128 à 127 | Caractères ASCII |
| `short` | 2 octets | -32 768 à 32 767 | Entiers petits |
| `int` | 4 octets | ±2,1 milliards | Entiers généraux |
| `long long` | 8 octets | ±9,2 × 10^18 | Grands entiers |
| `float` | 4 octets | ~±3,4 × 10^38 | Flottants (basse précision) |
| `double` | 8 octets | ~±1,8 × 10^308 | Flottants (standard) |
| `long double` | 8-16 octets | encore plus | Haute précision |

### Règles de bonne pratique

1. **Initialiser toutes les variables** dès leur déclaration
2. **Préférer l'initialisation uniforme** `{}` pour détecter les narrowing conversions
3. **Utiliser `constexpr`** pour les constantes connues à la compilation
4. **Utiliser `auto`** quand le type est évident ou trop verbeux
5. **Éviter les `unsigned`** sauf besoin explicite
6. **Ne jamais comparer des `float`/`double` avec `==`**
7. **Préférer `using`** à `typedef` pour les alias

### Exemple complet

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    // Types fondamentaux avec initialisation uniforme
    bool actif{true};
    int age{25};
    double salaire{42'000.50};
    char initial{'J'};
    std::string prenom{"Jean"};
    
    // Constantes
    constexpr int MAX_AGE{150};
    const double TVA{0.20};
    
    // auto
    auto annee = 2024;          // int
    auto pi = 3.14159265358979; // double
    
    // Alias de type
    using Euros = double;
    Euros prix{29.99};
    
    // Affichage
    std::cout << prenom << " " << initial << ".\n";
    std::cout << "Age : " << age << " (max: " << MAX_AGE << ")\n";
    std::cout << "Salaire : " << salaire << " euros\n";
    std::cout << "Prix TTC : " << prix * (1 + TVA) << " euros\n";
    std::cout << "Taille int : " << sizeof(int) << " octets\n";
    std::cout << "Max int : " << std::numeric_limits<int>::max() << "\n";
    
    return 0;
}
```

---

*Chapitre précédent : [01 - Introduction](01-introduction.md)*  
*Chapitre suivant : [03 - Opérateurs](03-operateurs.md)*
