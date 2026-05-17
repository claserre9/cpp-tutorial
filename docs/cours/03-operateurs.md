# Chapitre 3 : Opérateurs

## Table des matières

1. [Priorité et associativité](#priorité-et-associativité)
2. [Opérateurs arithmétiques](#opérateurs-arithmétiques)
3. [Modulo signé et non signé](#modulo-signé-et-non-signé)
4. [Opérateurs de comparaison](#opérateurs-de-comparaison)
5. [Opérateurs logiques et court-circuit](#opérateurs-logiques-et-court-circuit)
6. [Opérateurs bitwise](#opérateurs-bitwise)
7. [Opérateurs d'affectation composés](#opérateurs-daffectation-composés)
8. [Incréments et décréments](#incréments-et-décréments)
9. [L'opérateur ternaire](#lopérateur-ternaire)
10. [L'opérateur virgule](#lopérateur-virgule)
11. [Les casts](#les-casts)
12. [Résumé des concepts clés](#résumé-des-concepts-clés)

---

## Priorité et associativité

La **priorité** détermine quel opérateur est évalué en premier. L'**associativité** détermine l'ordre d'évaluation quand deux opérateurs ont la même priorité.

### Tableau de priorité (du plus prioritaire au moins prioritaire)

| Priorité | Opérateur(s) | Description | Associativité |
|----------|-------------|-------------|---------------|
| 1 (haute) | `::` | Résolution de portée | Gauche→Droite |
| 2 | `a++` `a--` `a()` `a[]` `.` `->` | Postfixe, appel, accès | Gauche→Droite |
| 3 | `++a` `--a` `+a` `-a` `!` `~` `(T)` `*` `&` `sizeof` `new` `delete` | Préfixe, unaire | Droite→Gauche |
| 4 | `.*` `->*` | Pointeur vers membre | Gauche→Droite |
| 5 | `*` `/` `%` | Multiplication, division, modulo | Gauche→Droite |
| 6 | `+` `-` | Addition, soustraction | Gauche→Droite |
| 7 | `<<` `>>` | Décalage de bits | Gauche→Droite |
| 8 | `<=>` | Comparaison trois voies (C++20) | Gauche→Droite |
| 9 | `<` `<=` `>` `>=` | Comparaison relationnelle | Gauche→Droite |
| 10 | `==` `!=` | Égalité | Gauche→Droite |
| 11 | `&` | ET bitwise | Gauche→Droite |
| 12 | `^` | XOR bitwise | Gauche→Droite |
| 13 | `\|` | OU bitwise | Gauche→Droite |
| 14 | `&&` | ET logique | Gauche→Droite |
| 15 | `\|\|` | OU logique | Gauche→Droite |
| 16 | `?:` | Ternaire | Droite→Gauche |
| 17 | `=` `+=` `-=` etc. | Affectation | Droite→Gauche |
| 18 (basse) | `,` | Virgule | Gauche→Droite |

### Exemples de priorité

```cpp
int a = 2 + 3 * 4;       // 2 + (3 * 4) = 14  (* avant +)
int b = 10 - 3 - 2;      // (10 - 3) - 2 = 5  (gauche vers droite)
bool c = 2 + 3 > 4;      // (2 + 3) > 4 = true  (+ avant >)
bool d = true || false && false;  // true || (false && false) = true

// Toujours utiliser des parenthèses pour clarifier
int clair = (2 + 3) * 4;  // 20 : intention explicite
bool logique = (x > 0) && (y > 0);  // Plus lisible
```

> **Conseil** : En cas de doute sur la priorité, utilisez des parenthèses. Un code clair vaut mieux qu'un code "malin" qui économise quelques parenthèses.

---

## Opérateurs arithmétiques

```cpp
int a = 10, b = 3;

int somme      = a + b;   // 13
int difference = a - b;   // 7
int produit    = a * b;   // 30
int quotient   = a / b;   // 3  (division entière : troncature vers zéro)
int reste      = a % b;   // 1  (modulo)

// Unaires
int positif = +a;   // 10 (pas de changement)
int negatif = -a;   // -10

// Division entière
int pos_div  = 7 / 2;   // 3   (troncature vers zéro)
int neg_div  = -7 / 2;  // -3  (troncature vers zéro, C++11)
int neg_div2 = 7 / -2;  // -3

// Division flottante
double f_div = 7.0 / 2;     // 3.5
double f_div2 = 7 / 2.0;    // 3.5
double f_div3 = (double)7 / 2;  // 3.5

// PIÈGE : division entière quand on attend un flottant
double mauvais = 7 / 2;    // 3.0 ! (division entière d'abord, puis conversion)
double bon     = 7.0 / 2;  // 3.5
```

### Promotions numériques

Quand on mélange des types dans une expression arithmétique, C++ effectue des **promotions implicites** :

```cpp
// Règle générale : le type "plus petit" est converti vers le "plus grand"
int    i = 10;
double d = 3.14;
auto   r = i + d;   // i converti en double, résultat = double (13.14)

char  c = 'A';      // 65
int   n = c + 1;    // char promu en int, n = 66
char  back = n;     // int converti en char (OK si dans la plage)

// Conversion signé/non signé (piégeux !)
int          si = -1;
unsigned int ui = 1u;
auto cmp = si < ui;  // ATTENTION : si est converti en unsigned (-1 devient très grand)
                     // Résultat : false ! (-1 converti → 4294967295 > 1)
```

---

## Modulo signé et non signé

### Comportement du modulo

```cpp
// En C++ (depuis C++11) : le résultat a le signe du dividende
std::cout << ( 7 % 3);   //  1
std::cout << (-7 % 3);   // -1  (signe du dividende -7)
std::cout << ( 7 % -3);  //  1  (signe du dividende +7)
std::cout << (-7 % -3);  // -1

// Vérification : a == (a/b)*b + a%b
// -7 == (-7/3)*3 + (-7%3)
// -7 == (-2)*3 + (-1)
// -7 == -6 + (-1) ✓
```

### Applications du modulo

```cpp
// Vérifier si un nombre est pair/impair
bool est_pair(int n) { return n % 2 == 0; }

// Attention avec les négatifs !
std::cout << (-5 % 2);   // -1, pas 1
bool est_pair_correct(int n) { return (n % 2 + 2) % 2 == 0; }  // Plus robuste

// Rotation circulaire (indices circulaires)
int index = (current + 1) % taille;  // Passe à l'élément suivant en bouclant

// Extraction de chiffres
int n = 1234;
int unite    = n % 10;      // 4
int dizaine  = (n / 10) % 10; // 3
int centaine = (n / 100) % 10; // 2

// Modulo pour non signé
unsigned a = 7u, b = 3u;
unsigned r = a % b;  // 1 : pas de problème de signe
```

---

## Opérateurs de comparaison

### Les six opérateurs de comparaison

```cpp
int a = 5, b = 3;

bool egal     = (a == b);  // false
bool inegal   = (a != b);  // true
bool sup      = (a > b);   // true
bool inf      = (a < b);   // false
bool sup_egal = (a >= b);  // true
bool inf_egal = (a <= b);  // false
```

### Danger : comparaison de flottants

```cpp
#include <cmath>
#include <limits>

double x = 0.1 + 0.2;

// INCORRECT : comparaison exacte de flottants
if (x == 0.3) {
    std::cout << "Égaux";  // Ne s'exécute JAMAIS
}

// CORRECT : comparaison avec tolérance absolue
const double EPS = 1e-9;
if (std::abs(x - 0.3) < EPS) {
    std::cout << "Approximativement égaux";
}

// CORRECT : tolérance relative (pour les grands nombres)
double a = 1e15, b = 1e15 + 1;
if (std::abs(a - b) < std::abs(a) * std::numeric_limits<double>::epsilon()) {
    std::cout << "Égaux à la précision machine";
}

// Fonctions utiles de <cmath>
std::isnan(x);    // Tester si NaN (Not a Number)
std::isinf(x);    // Tester si infini
std::isfinite(x); // Tester si fini (pas NaN, pas infini)
```

### L'opérateur spaceship `<=>` (C++20)

```cpp
#include <compare>

int a = 5, b = 3;
auto result = a <=> b;  // Retourne une catégorie de comparaison

if (result < 0)       std::cout << "a < b";
else if (result > 0)  std::cout << "a > b";
else                  std::cout << "a == b";

// Utile pour implémenter tous les opérateurs de comparaison d'une classe
struct Point {
    int x, y;
    auto operator<=>(const Point&) const = default;  // Génère ==, !=, <, >, <=, >=
};
```

---

## Opérateurs logiques et court-circuit

### Les trois opérateurs logiques

```cpp
bool a = true, b = false;

bool et  = a && b;  // false (ET logique)
bool ou  = a || b;  // true  (OU logique)
bool non = !a;      // false (NON logique)
```

### Évaluation en court-circuit

Les opérateurs `&&` et `||` n'évaluent pas le second opérande si le résultat est déjà déterminé par le premier :

```cpp
// && : si le premier est false, le second n'est PAS évalué
int* ptr = nullptr;
if (ptr != nullptr && *ptr > 0) {  // Sûr : *ptr n'est pas évalué si ptr est nullptr
    std::cout << *ptr;
}

// || : si le premier est true, le second n'est PAS évalué
int x = 5;
if (x > 0 || calcul_couteux()) {  // calcul_couteux() n'est pas appelé si x > 0
    // ...
}

// Application : initialisation paresseuse
std::string& obtenir_valeur(bool& initialise, std::string& val) {
    return initialise || (initialise = true, val = "default", true), val;
}
```

### Effets de bord et court-circuit

```cpp
int n = 0;

// ATTENTION : f() peut ne pas être appelée !
bool r = false && (++n, true);  // n reste 0 (court-circuit sur &&)
bool r2 = true || (++n, true);  // n reste 0 (court-circuit sur ||)

// SANS court-circuit : opérateurs bitwise (&, |) sur des bool
bool r3 = false & (++n, true);  // n vaut 1 (pas de court-circuit)
bool r4 = true | (++n, true);   // n vaut 2

// En pratique : n'écrivez pas de code avec des effets de bord dans les conditions
```

> **Règle importante** : Ne vous fiez jamais à l'évaluation ou non d'un sous-expression en dehors du court-circuit explicite (ptr != nullptr && *ptr). Les effets de bord dans les conditions logiques rendent le code difficile à lire et à maintenir.

---

## Opérateurs bitwise

Les opérateurs bitwise travaillent sur les bits individuels d'un entier.

### Les six opérateurs bitwise

```cpp
unsigned int a = 0b1010'1100;  // 172
unsigned int b = 0b0011'1100;  // 60

// ET (&) : 1 si les deux bits sont 1
unsigned int et  = a & b;   // 0b0010'1100 = 44

// OU (|) : 1 si au moins un bit est 1
unsigned int ou  = a | b;   // 0b1011'1100 = 188

// XOR (^) : 1 si les deux bits sont différents
unsigned int xor_ = a ^ b;  // 0b1001'0000 = 144

// NOT (~) : inverse tous les bits
unsigned int not_ = ~a;     // 0b0101'0011 = 83 (pour unsigned 8 bits)

// Décalage gauche (<<) : multiplie par 2^n
unsigned int lshift = a << 2;  // 0b1011'0000 = 688 (pour 32 bits)

// Décalage droit (>>) : divise par 2^n (division entière)
unsigned int rshift = a >> 2;  // 0b0010'1011 = 43
```

### Applications pratiques des opérations bitwise

```cpp
// 1. Flags et masques de bits (très courant en systèmes embarqués)
constexpr unsigned int FLAG_LECTURE  = 0b0001;  // bit 0
constexpr unsigned int FLAG_ECRITURE = 0b0010;  // bit 1
constexpr unsigned int FLAG_EXECUTE  = 0b0100;  // bit 2

unsigned int permissions = 0;

// Activer un flag
permissions |= FLAG_LECTURE;    // permissions = 0b0001

// Activer plusieurs flags
permissions |= (FLAG_LECTURE | FLAG_ECRITURE);  // 0b0011

// Vérifier un flag
if (permissions & FLAG_LECTURE) {
    std::cout << "Lecture autorisée\n";
}

// Désactiver un flag
permissions &= ~FLAG_ECRITURE;  // Efface le bit d'écriture

// Basculer (toggle) un flag
permissions ^= FLAG_EXECUTE;  // Active/désactive

// 2. Multiplication/division rapide par puissance de 2
int x = 100;
int double_x = x << 1;   // 200 (x * 2)
int quad_x   = x << 2;   // 400 (x * 4)
int half_x   = x >> 1;   // 50  (x / 2)

// 3. Tester si un nombre est pair
bool est_pair = (n & 1) == 0;  // Le bit de poids faible

// 4. Swap sans variable temporaire (anecdote - à ne pas utiliser en pratique)
int a = 5, b = 3;
a ^= b; b ^= a; a ^= b;  // Après : a=3, b=5 (mais peu lisible, éviter)

// 5. Obtenir le n-ième bit
bool bit_n(unsigned int val, int n) {
    return (val >> n) & 1;
}

// 6. Définir le n-ième bit
unsigned int set_bit(unsigned int val, int n) {
    return val | (1u << n);
}

// 7. Effacer le n-ième bit
unsigned int clear_bit(unsigned int val, int n) {
    return val & ~(1u << n);
}
```

> **Attention** : Utilisez des types `unsigned` pour les opérations bitwise. Sur les types signés, le décalage droit (`>>`) peut être arithmétique (propagation du bit de signe) ou logique selon la plateforme, et le décalage gauche peut provoquer un comportement indéfini.

---

## Opérateurs d'affectation composés

Les opérateurs d'affectation composés combinent une opération avec une affectation :

```cpp
int x = 10;

x += 5;   // x = x + 5  → 15
x -= 3;   // x = x - 3  → 12
x *= 2;   // x = x * 2  → 24
x /= 4;   // x = x / 4  → 6
x %= 4;   // x = x % 4  → 2

// Bitwise composés
unsigned int flags = 0b1111;
flags &= 0b0101;   // flags = flags & 0b0101 → 0b0101
flags |= 0b1000;   // flags = flags | 0b1000 → 0b1101
flags ^= 0b0001;   // flags = flags ^ 0b0001 → 0b1100

int bits = 0b1100;
bits <<= 2;   // bits = bits << 2 → 0b110000
bits >>= 1;   // bits = bits >> 1 → 0b011000

// Valeur de retour : l'affectation retourne une lvalue (la variable modifiée)
int a, b, c;
a = b = c = 0;   // Affectation chaînée : c=0, puis b=0, puis a=0
```

---

## Incréments et décréments

### Pré-incrément vs Post-incrément

```cpp
int x = 5;

// Pré-incrément : incrémente PUIS retourne la nouvelle valeur
int a = ++x;  // x devient 6, a vaut 6

// Post-incrément : retourne l'ancienne valeur PUIS incrémente
int b = x++;  // b vaut 6 (ancienne valeur), x devient 7

// Même chose pour le décrément
int c = --x;  // x devient 6, c vaut 6
int d = x--;  // d vaut 6, x devient 5
```

### Performance

```cpp
// Pour les types primitifs (int, double...) : aucune différence de performance
// Le compilateur optimise les deux formes

// Pour les objets (ex: itérateurs) : le pré-incrément est souvent plus rapide
std::vector<int>::iterator it = v.begin();
++it;  // Préférable : pas de copie temporaire
it++;  // Crée une copie temporaire de l'itérateur (potentiellement plus lent)

// Bonne pratique dans les boucles
for (auto it = v.begin(); it != v.end(); ++it) {  // ++it, pas it++
    // ...
}
```

### Pièges classiques

```cpp
int i = 5;

// Un seul incrément par variable dans une expression !
// int j = i++ + i++;  // Comportement indéfini ! (avant C++17)
// En C++17, l'ordre d'évaluation est mieux défini, mais c'est quand même confus

// Post-incrément dans des boucles (piège subtil)
int arr[5] = {1, 2, 3, 4, 5};
int* p = arr;
std::cout << *p++;  // Affiche 1, puis p pointe sur arr[1]
std::cout << (*p)++; // Affiche 2 (valeur de arr[1]), incrémente arr[1] à 3
```

> **Règle** : Utilisez `++i` (pré-incrément) par défaut, surtout dans les boucles et avec les itérateurs. N'utilisez `i++` que quand vous avez besoin de l'ancienne valeur.

---

## L'opérateur ternaire

L'opérateur ternaire `? :` est le seul opérateur C++ à prendre trois opérandes :

```cpp
// Syntaxe : condition ? valeur_si_vrai : valeur_si_faux
int x = 10;
int abs_x = (x >= 0) ? x : -x;  // Valeur absolue

// Equivalent if/else
int abs_x2;
if (x >= 0) abs_x2 = x;
else        abs_x2 = -x;

// Utilisation dans les expressions (l'avantage principal)
std::cout << "x est " << (x > 0 ? "positif" : (x < 0 ? "négatif" : "nul"));

// Ternaire comme lvalue (si les deux branches ont le même type)
int a = 1, b = 2;
(condition ? a : b) = 42;  // Assigne à a ou b selon condition

// Initialisation de constante
const std::string msg = (erreur) ? "Erreur détectée" : "Tout va bien";

// Avec auto
auto valeur = (condition) ? 42 : 0.0;  // Attention : types différents ! int vs double → double
```

> **Conseil** : Le ternaire est idéal pour les expressions simples. Pour les logiques complexes, préférez un `if/else` classique pour la lisibilité.

---

## L'opérateur virgule

L'opérateur virgule `,` évalue ses deux opérandes de gauche à droite et retourne la valeur du dernier :

```cpp
int x = (1, 2, 3);  // x = 3 (seule la dernière valeur compte)

// Usage classique : dans les boucles for
for (int i = 0, j = 10; i < j; ++i, --j) {
    std::cout << i << " " << j << "\n";
}
// Note : ici la virgule entre ++i et --j est l'opérateur virgule

// Rarement utilisé ailleurs (souvent signe de code trop complexe)
// Évitez les expressions comme :
int n = (a = 1, b = 2, a + b);  // n = 3, mais peu lisible
```

---

## Les casts

### `static_cast` (conversion sûre et explicite)

```cpp
// Conversion numérique explicite
double pi = 3.14159;
int pi_int = static_cast<int>(pi);  // 3 (troncature)

int a = 7, b = 2;
double resultat = static_cast<double>(a) / b;  // 3.5 (pas 3)

// Conversion de pointeurs dans une hiérarchie (up-cast sûr)
class Base {};
class Derive : public Base {};
Derive* d = new Derive();
Base* b_ptr = static_cast<Base*>(d);  // Upcast : toujours sûr

// Conversion entre types énumérés et entiers
enum class Couleur { Rouge = 1, Vert, Bleu };
int n = static_cast<int>(Couleur::Rouge);  // 1
Couleur c = static_cast<Couleur>(2);       // Couleur::Vert
```

### `dynamic_cast` (conversion vérifiée à l'exécution)

```cpp
#include <typeinfo>

class Animal {
public:
    virtual ~Animal() {}  // Nécessite au moins une fonction virtuelle
    virtual void crier() = 0;
};

class Chien : public Animal {
public:
    void crier() override { std::cout << "Wouf!\n"; }
    void fetcher() { std::cout << "Fetch!\n"; }
};

class Chat : public Animal {
public:
    void crier() override { std::cout << "Miaou!\n"; }
    void ronronner() { std::cout << "Purr...\n"; }
};

Animal* animal = new Chien();

// dynamic_cast sur pointeur : retourne nullptr si échec
Chien* chien = dynamic_cast<Chien*>(animal);
if (chien != nullptr) {
    chien->fetcher();  // Sûr
}

Chat* chat = dynamic_cast<Chat*>(animal);
// chat == nullptr car animal est un Chien, pas un Chat

// dynamic_cast sur référence : lance std::bad_cast si échec
try {
    Chien& chien_ref = dynamic_cast<Chien&>(*animal);
    chien_ref.fetcher();
} catch (const std::bad_cast& e) {
    std::cerr << "Cast invalide : " << e.what() << "\n";
}
```

### `const_cast` (retirer/ajouter const)

```cpp
// Retirer le const (DANGEREUX si la variable est vraiment const !)
void fonction_legacy(char* s) {
    // Vieille fonction C qui prend un char* non-const
    std::cout << s;
}

const char* message = "Bonjour";
fonction_legacy(const_cast<char*>(message));  // Retire le const pour l'appel
// DANGER : si fonction_legacy modifie s, comportement indéfini !

// Ajouter const (rarement nécessaire, implicite)
char buffer[100] = "données";
const char* const_buf = const_cast<const char*>(buffer);  // Inutile, conversion implicite

// Cas légitime : const sur this dans une fonction mutable
class Cache {
    mutable int cache_val;
    mutable bool cache_valide;
    int calcul_couteux() const;
public:
    int obtenir() const {
        if (!cache_valide) {
            cache_val = calcul_couteux();  // OK : cache_val est mutable
            cache_valide = true;
        }
        return cache_val;
    }
};
```

### `reinterpret_cast` (réinterprétation binaire)

```cpp
// Réinterprète les bits sans conversion
// TRÈS DANGEREUX : utiliser avec une extrême précaution

int n = 42;
// Voir les octets d'un int
unsigned char* octets = reinterpret_cast<unsigned char*>(&n);
for (int i = 0; i < sizeof(n); ++i) {
    std::cout << std::hex << (int)octets[i] << " ";
}

// Cas d'usage légitimes (rare) :
// - Sérialisation binaire
// - Protocoles réseau bas niveau
// - Interfaçage avec du hardware

// ATTENTION : aliasing strict (strict aliasing rules)
// Ce code est techniquement UB (Undefined Behavior) dans certains cas :
float f = 3.14f;
int bits = *reinterpret_cast<int*>(&f);  // Potentiellement UB !

// Alternative correcte avec memcpy
#include <cstring>
float f2 = 3.14f;
int bits2;
std::memcpy(&bits2, &f2, sizeof(f2));  // Définit le comportement
```

### `std::bit_cast` (C++20)

```cpp
#include <bit>
// Alternative propre à reinterpret_cast pour les types triviaux
float f = 3.14f;
int bits = std::bit_cast<int>(f);  // Sûr et défini en C++20
```

### Cast style C (à éviter)

```cpp
// Style C : (type)expression
int a = (int)3.14;     // Fonctionne mais dangereux
char* p = (char*)ptr;  // Peut cacher des erreurs

// Le cast C peut effectuer dans l'ordre :
// 1. const_cast
// 2. static_cast
// 3. static_cast + const_cast
// 4. reinterpret_cast
// 5. reinterpret_cast + const_cast
// → Vous ne savez pas lequel est utilisé !
```

> **Règle d'or** : Préférez toujours les casts nommés C++ (`static_cast`, `dynamic_cast`, `const_cast`, `reinterpret_cast`) aux casts style C. Ils rendent l'intention explicite et sont plus faciles à rechercher dans le code.

### Résumé des casts

| Cast | Usage | Vérification | Danger |
|------|-------|--------------|--------|
| `static_cast` | Conversions numériques, hiérarchies | Compilation | Faible |
| `dynamic_cast` | Down-cast dans hiérarchie polymorphe | Exécution | Faible (vérifié) |
| `const_cast` | Ajouter/retirer const | Compilation | Moyen |
| `reinterpret_cast` | Réinterprétation binaire | Aucune | Très élevé |

---

## Résumé des concepts clés

### Points essentiels à retenir

1. **Priorité** : Mémorisez les grandes catégories (unaire > multiplicatif > additif > comparaison > logique > affectation). En cas de doute, utilisez des parenthèses.

2. **Modulo signé** : En C++11+, le résultat a le signe du dividende. Attention avec les négatifs.

3. **Comparaison flottante** : Ne jamais utiliser `==` avec des `float`/`double`. Toujours utiliser une tolérance.

4. **Court-circuit** : `&&` et `||` n'évaluent pas le second opérande si inutile. Utilisez cela pour éviter les accès nuls.

5. **Bitwise** : Utilisez `unsigned` pour les opérations bitwise. Très utile pour les masques et les flags.

6. **Pré vs Post incrément** : Préférez `++i`. Utilisez `i++` seulement si vous avez besoin de l'ancienne valeur.

7. **Casts** : Utilisez les casts nommés C++. Évitez les casts style C.

### Exemple récapitulatif

```cpp
#include <iostream>
#include <cmath>

int main() {
    // Arithmétique
    int a = 17, b = 5;
    std::cout << a << " / " << b << " = " << a / b << " reste " << a % b << "\n";
    
    // Division flottante
    double ratio = static_cast<double>(a) / b;
    std::cout << "Ratio : " << ratio << "\n";
    
    // Comparaison flottante correcte
    double x = 0.1 + 0.2;
    if (std::abs(x - 0.3) < 1e-9) {
        std::cout << "x ≈ 0.3\n";
    }
    
    // Bitwise : permissions
    unsigned int perms = 0;
    perms |= (1u << 0);  // Lecture
    perms |= (1u << 1);  // Écriture
    std::cout << "Permissions : " << std::bitset<4>(perms) << "\n";
    
    // Court-circuit
    int* ptr = nullptr;
    if (ptr != nullptr && *ptr > 0) {
        std::cout << "Valeur positive\n";
    } else {
        std::cout << "Pointeur nul (accès évité)\n";
    }
    
    // Ternaire
    int val = -42;
    int abs_val = (val >= 0) ? val : -val;
    std::cout << "|" << val << "| = " << abs_val << "\n";
    
    return 0;
}
```

---

*Chapitre précédent : [02 - Variables](02-variables.md)*  
*Chapitre suivant : [04 - Entrées/Sorties](04-entrees_sorties.md)*
