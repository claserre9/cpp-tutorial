# Chapitre 13 — Polymorphisme

## Table des matières

1. [Introduction au polymorphisme](#1-introduction-au-polymorphisme)
2. [Le mot-clé virtual et la vtable](#2-le-mot-clé-virtual-et-la-vtable)
3. [override et final (C++11)](#3-override-et-final-c11)
4. [Polymorphisme par sous-typage](#4-polymorphisme-par-sous-typage)
5. [Fonctions virtuelles pures et classes abstraites](#5-fonctions-virtuelles-pures-et-classes-abstraites)
6. [Patron ABC (Abstract Base Class)](#6-patron-abc-abstract-base-class)
7. [dynamic_cast sécurisé](#7-dynamic_cast-sécurisé)
8. [typeid et RTTI](#8-typeid-et-rtti)
9. [Le problème du slicing](#9-le-problème-du-slicing)
10. [Polymorphisme sans héritage](#10-polymorphisme-sans-héritage)
11. [Concepts C++20 et duck typing statique](#11-concepts-c20-et-duck-typing-statique)
12. [Exercices](#12-exercices)

---

## 1. Introduction au polymorphisme

Le **polymorphisme** (du grec *polumorphos* : plusieurs formes) est la capacité d'un même symbole — nom de fonction, opérateur, pointeur — à se comporter différemment selon le type réel de l'objet manipulé au moment de l'exécution.

En C++, on distingue trois grandes familles :

| Famille | Résolution | Mécanisme |
|---------|-----------|-----------|
| **Polymorphisme ad hoc** | Compilation | Surcharge de fonctions / opérateurs |
| **Polymorphisme paramétrique** | Compilation | Templates |
| **Polymorphisme d'inclusion** | Exécution | Héritage + fonctions virtuelles |

Ce chapitre se concentre sur le polymorphisme d'inclusion (dynamique) et sur les approches modernes qui permettent d'obtenir un comportement polymorphe sans héritage.

---

## 2. Le mot-clé virtual et la vtable

### 2.1 Fonctions virtuelles

Sans le mot-clé `virtual`, les appels de méthodes sont résolus **statiquement** à la compilation selon le type déclaré du pointeur ou de la référence. Avec `virtual`, la résolution est **dynamique** : elle se fait à l'exécution en consultant la **vtable**.

```cpp
#include <iostream>

class Animal {
public:
    virtual void parler() const {        // virtuelle
        std::cout << "...\n";
    }
    void respirerStatique() const {      // non-virtuelle
        std::cout << "Animal respire\n";
    }
};

class Chien : public Animal {
public:
    void parler() const override {
        std::cout << "Wouf!\n";
    }
    void respirerStatique() const {
        std::cout << "Chien respire\n";
    }
};

int main() {
    Chien c;
    Animal* ptr = &c;

    ptr->parler();           // Wouf!  (résolution dynamique)
    ptr->respirerStatique(); // Animal respire (résolution statique)
}
```

### 2.2 La vtable — schéma interne

Chaque classe possédant au moins une fonction virtuelle dispose d'une **Virtual Method Table** (vtable), un tableau de pointeurs de fonctions généré par le compilateur. Chaque objet contient un **vptr** (virtual pointer) qui pointe vers la vtable de sa classe concrète.

```
Disposition mémoire d'un objet Chien :
┌─────────────────────────────┐
│  vptr  ──────────────────────┼──► vtable de Chien
│  (champ caché, 8 octets)    │         ┌──────────────────────────┐
├─────────────────────────────┤         │ [0] → Chien::parler()    │
│  données membres de Animal  │         │ [1] → (autre virtuelle…) │
├─────────────────────────────┤         └──────────────────────────┘
│  données membres de Chien   │
└─────────────────────────────┘

vtable de Animal (distincte) :
         ┌──────────────────────────┐
         │ [0] → Animal::parler()   │
         └──────────────────────────┘
```

**Coût du polymorphisme dynamique :**
- Surcoût mémoire : un `vptr` par objet (généralement 8 octets sur 64 bits).
- Surcoût CPU : une indirection supplémentaire à chaque appel virtuel (rarement critique).

### 2.3 Destructeur virtuel

Si une classe de base est destinée à être héritée et que des objets dérivés seront détruits via un pointeur sur la base, le **destructeur doit être virtuel** pour éviter des comportements indéfinis.

```cpp
class Base {
public:
    virtual ~Base() {           // TOUJOURS virtuel si héritage polymorphe
        std::cout << "~Base\n";
    }
};

class Derivee : public Base {
    int* data;
public:
    Derivee() : data(new int[100]) {}
    ~Derivee() override {
        delete[] data;          // sera bien appelé
        std::cout << "~Derivee\n";
    }
};

int main() {
    Base* b = new Derivee();
    delete b;   // sans virtual ~Base : undefined behavior (fuite mémoire)
}
```

> **Conseil :** En l'absence de polymorphisme de destruction, préférez `= delete` ou un destructeur `protected` non-virtuel pour interdire `delete` via pointeur de base.

---

## 3. override et final (C++11)

### 3.1 override

Le spécificateur `override` demande au compilateur de **vérifier** qu'une fonction redéfinit bien une virtuelle de la classe de base. Sans lui, une faute de frappe crée silencieusement une nouvelle méthode.

```cpp
class Forme {
public:
    virtual double aire() const = 0;
    virtual void afficher(std::ostream& os) const {}
};

class Cercle : public Forme {
    double r;
public:
    double aire() const override { return 3.14159 * r * r; } // OK
    // void affichee(std::ostream& os) const override {}     // ERREUR : faute de frappe détectée
};
```

### 3.2 final

`final` interdit la dérivation d'une classe ou la redéfinition d'une virtuelle :

```cpp
class Singleton final {     // aucune classe ne peut hériter de Singleton
    // ...
};

class Forme {
public:
    virtual double aire() const = 0;
};

class Carre : public Forme {
public:
    double aire() const override final { return cote * cote; }
    // Une sous-classe de Carre ne peut plus redéfinir aire()
private:
    double cote;
};
```

> **Astuce d'optimisation :** `final` permet au compilateur de dévirtualiser les appels lorsque le type est connu statiquement, supprimant ainsi le coût de l'indirection vtable.

---

## 4. Polymorphisme par sous-typage

Le polymorphisme d'inclusion repose sur le **principe de substitution de Liskov (LSP)** : un objet d'une classe dérivée doit pouvoir remplacer un objet de la classe de base sans altérer la correction du programme.

```cpp
#include <iostream>
#include <vector>
#include <memory>

class Forme {
public:
    virtual ~Forme() = default;
    virtual double aire() const = 0;
    virtual std::string nom() const = 0;
    void afficher() const {
        std::cout << nom() << " : aire = " << aire() << "\n";
    }
};

class Rectangle : public Forme {
    double l, h;
public:
    Rectangle(double l, double h) : l(l), h(h) {}
    double aire() const override { return l * h; }
    std::string nom() const override { return "Rectangle"; }
};

class Cercle : public Forme {
    double r;
public:
    explicit Cercle(double r) : r(r) {}
    double aire() const override { return 3.14159265 * r * r; }
    std::string nom() const override { return "Cercle"; }
};

class Triangle : public Forme {
    double base, hauteur;
public:
    Triangle(double b, double h) : base(b), hauteur(h) {}
    double aire() const override { return 0.5 * base * hauteur; }
    std::string nom() const override { return "Triangle"; }
};

int main() {
    // Collection polymorphe — ownership via unique_ptr
    std::vector<std::unique_ptr<Forme>> formes;
    formes.push_back(std::make_unique<Rectangle>(4.0, 5.0));
    formes.push_back(std::make_unique<Cercle>(3.0));
    formes.push_back(std::make_unique<Triangle>(6.0, 4.0));

    for (const auto& f : formes) {
        f->afficher();   // dispatch dynamique
    }

    double total = 0;
    for (const auto& f : formes)
        total += f->aire();
    std::cout << "Surface totale : " << total << "\n";
}
```

---

## 5. Fonctions virtuelles pures et classes abstraites

Une **fonction virtuelle pure** est déclarée avec `= 0`. Elle impose aux classes dérivées concrètes de fournir une implémentation.

Une classe contenant au moins une virtuelle pure est **abstraite** : elle ne peut pas être instanciée directement.

```cpp
class ISerializable {
public:
    virtual ~ISerializable() = default;

    // Contrat pur — aucune implémentation dans la base
    virtual std::string serialiser() const = 0;
    virtual void deserialiser(const std::string& donnees) = 0;

    // Méthode concrète qui s'appuie sur les virtuelles pures
    void sauvegarder(std::ostream& out) const {
        out << serialiser();
    }
};

// Une virtuelle pure PEUT avoir un corps (implémentation de secours)
class Animal {
public:
    virtual ~Animal() = default;
    virtual void crier() const = 0;   // pure, mais peut avoir un corps
};

void Animal::crier() const {          // corps optionnel
    std::cout << "...\n";
}

class Chat : public Animal {
public:
    void crier() const override {
        Animal::crier();              // appel explicite du corps de base
        std::cout << "Miaou!\n";
    }
};
```

---

## 6. Patron ABC (Abstract Base Class)

L'**ABC pattern** consiste à définir une interface via une classe abstraite pure, puis à fournir des implémentations concrètes interchangeables.

```cpp
// Interface
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& message) = 0;
    virtual void flush() = 0;
};

// Implémentation console
class ConsoleLogger : public ILogger {
public:
    void log(const std::string& message) override {
        std::cout << "[LOG] " << message << "\n";
    }
    void flush() override { std::cout.flush(); }
};

// Implémentation fichier
class FileLogger : public ILogger {
    std::ofstream fichier;
public:
    explicit FileLogger(const std::string& chemin) : fichier(chemin) {}
    void log(const std::string& message) override {
        fichier << message << "\n";
    }
    void flush() override { fichier.flush(); }
};

// Code métier indépendant de l'implémentation
class Application {
    ILogger& logger;     // référence sur l'interface
public:
    explicit Application(ILogger& l) : logger(l) {}

    void executer() {
        logger.log("Démarrage de l'application");
        // ... logique métier ...
        logger.log("Arrêt de l'application");
        logger.flush();
    }
};

int main() {
    ConsoleLogger cl;
    Application app(cl);
    app.executer();

    // Changement d'implémentation sans modifier Application
    FileLogger fl("app.log");
    Application app2(fl);
    app2.executer();
}
```

---

## 7. dynamic_cast sécurisé

`dynamic_cast` effectue un **cast vers le bas (downcast)** ou latéral dans la hiérarchie, avec vérification à l'exécution. Il requiert que la classe source soit polymorphe (au moins une virtuelle).

```cpp
#include <iostream>
#include <memory>

class Animal {
public:
    virtual ~Animal() = default;
    virtual void parler() const { std::cout << "...\n"; }
};

class Chien : public Animal {
public:
    void parler() const override { std::cout << "Wouf!\n"; }
    void rapporterObjet() const { std::cout << "Tient le bâton!\n"; }
};

class Chat : public Animal {
public:
    void parler() const override { std::cout << "Miaou!\n"; }
    void ronronner() const { std::cout << "Purrr...\n"; }
};

void interagir(Animal* a) {
    // Cast sur pointeur : renvoie nullptr si échoue
    if (auto* chien = dynamic_cast<Chien*>(a)) {
        chien->rapporterObjet();
    } else if (auto* chat = dynamic_cast<Chat*>(a)) {
        chat->ronronner();
    }

    // Cast sur référence : lève std::bad_cast si échoue
    try {
        Chien& d = dynamic_cast<Chien&>(*a);
        d.rapporterObjet();
    } catch (const std::bad_cast& e) {
        std::cerr << "Ce n'est pas un Chien : " << e.what() << "\n";
    }
}

int main() {
    Chien c;
    Chat ch;
    interagir(&c);
    interagir(&ch);
}
```

> **Conseil :** L'usage fréquent de `dynamic_cast` est souvent le signe d'une mauvaise conception. Préférez les appels virtuels directs. Réservez `dynamic_cast` aux cas où le type concret doit vraiment être connu (plugins, désérialisation, etc.).

---

## 8. typeid et RTTI

Le **Run-Time Type Information** (RTTI) fournit des informations sur le type dynamique d'un objet via `typeid` et `std::type_info`.

```cpp
#include <iostream>
#include <typeinfo>

class Base { public: virtual ~Base() = default; };
class Derivee : public Base {};

int main() {
    Base* b = new Derivee();

    // typeid sur expression polymorphe → type dynamique
    std::cout << typeid(*b).name() << "\n";    // "7Derivee" (mangled name)

    // Comparaison de types
    if (typeid(*b) == typeid(Derivee)) {
        std::cout << "b pointe sur un Derivee\n";
    }

    // typeid sur type statique
    std::cout << typeid(int).name() << "\n";   // "i"
    std::cout << typeid(double).name() << "\n"; // "d"

    // Démangling avec GCC/Clang
    // #include <cxxabi.h>
    // int status;
    // char* demangled = abi::__cxa_demangle(typeid(*b).name(), 0, 0, &status);

    delete b;
}
```

> **Attention :** Le RTTI peut être désactivé avec `-fno-rtti` (GCC/Clang) pour réduire la taille du binaire. `dynamic_cast` et `typeid` sur types polymorphes nécessitent le RTTI.

---

## 9. Le problème du slicing

Le **object slicing** survient lorsqu'on copie un objet dérivé dans une variable de type base par valeur : la partie dérivée est silencieusement tronquée.

```cpp
#include <iostream>

class Animal {
public:
    virtual void parler() const { std::cout << "Animal\n"; }
};

class Chien : public Animal {
    std::string nom;
public:
    explicit Chien(std::string n) : nom(std::move(n)) {}
    void parler() const override {
        std::cout << "Wouf! Je suis " << nom << "\n";
    }
};

void parlerSlice(Animal a) {    // copie par valeur → slicing !
    a.parler();
}

void parlerRef(const Animal& a) {  // référence → pas de slicing
    a.parler();
}

int main() {
    Chien rex("Rex");
    parlerSlice(rex);   // Affiche "Animal" — slicing !
    parlerRef(rex);     // Affiche "Wouf! Je suis Rex" — correct
}
```

### Solutions contre le slicing

1. **Passer par référence ou pointeur** — solution la plus simple.
2. **Rendre le constructeur de copie de la base protégé ou supprimé.**
3. **Utiliser des smart pointers** (`unique_ptr<Animal>`) dans les collections.
4. **Patron de clonage virtuel** :

```cpp
class Animal {
public:
    virtual ~Animal() = default;
    virtual std::unique_ptr<Animal> clone() const = 0;
};

class Chien : public Animal {
    std::string nom;
public:
    explicit Chien(std::string n) : nom(std::move(n)) {}
    std::unique_ptr<Animal> clone() const override {
        return std::make_unique<Chien>(*this);  // copie correcte du Chien entier
    }
};
```

---

## 10. Polymorphisme sans héritage

### 10.1 Duck typing en C++ (templates)

Le **duck typing** est la philosophie selon laquelle "si ça marche comme un canard et que ça cancane comme un canard, c'est un canard". En C++, les templates réalisent cela à la compilation sans aucune relation d'héritage.

```cpp
#include <iostream>

// Aucun héritage requis — le type T doit juste avoir parler()
template<typename T>
void faireParler(const T& animal) {
    animal.parler();    // résolution à la compilation (static dispatch)
}

struct Canard {
    void parler() const { std::cout << "Coin coin!\n"; }
};

struct Voiture {
    void parler() const { std::cout << "Vroum!\n"; }
};

struct Silence {};
// void parler() absent → erreur de compilation claire

int main() {
    Canard d;
    Voiture v;
    faireParler(d);   // Coin coin!
    faireParler(v);   // Vroum!
    // faireParler(Silence{}); // erreur de compilation
}
```

### 10.2 std::variant et std::visit (C++17)

```cpp
#include <variant>
#include <iostream>

struct Cercle   { double rayon;     double aire() const { return 3.14 * rayon * rayon; } };
struct Rectangle{ double l, h;      double aire() const { return l * h; } };
struct Triangle { double b, haut;   double aire() const { return 0.5 * b * haut; } };

using Forme = std::variant<Cercle, Rectangle, Triangle>;

struct VisiteurAire {
    double operator()(const Cercle& c)    const { return c.aire(); }
    double operator()(const Rectangle& r) const { return r.aire(); }
    double operator()(const Triangle& t)  const { return t.aire(); }
};

int main() {
    std::vector<Forme> formes = {
        Cercle{3.0},
        Rectangle{4.0, 5.0},
        Triangle{6.0, 4.0}
    };

    for (const auto& f : formes) {
        double a = std::visit(VisiteurAire{}, f);
        std::cout << "Aire : " << a << "\n";
    }
}
```

**Avantages de `std::variant` vs héritage :**
- Pas d'allocation dynamique, meilleure localité de cache.
- Fermeture (on contrôle les types possibles).
- Évite le vtable overhead.

**Inconvénient :** Moins extensible — ajouter un nouveau type oblige à modifier le `variant` et le visiteur.

---

## 11. Concepts C++20 et duck typing statique

Les **concepts** C++20 permettent de contraindre les paramètres de templates avec des expressions lisibles et des messages d'erreur clairs.

```cpp
#include <concepts>
#include <iostream>
#include <string>

// Définition d'un concept "Parlant"
template<typename T>
concept Parlant = requires(const T& t) {
    { t.parler() } -> std::convertible_to<void>;
    { t.nom() }    -> std::convertible_to<std::string>;
};

// Contrainte sur le template
template<Parlant T>
void presentation(const T& animal) {
    std::cout << animal.nom() << " dit : ";
    animal.parler();
}

struct Chien {
    std::string nom() const { return "Chien"; }
    void parler() const { std::cout << "Wouf!\n"; }
};

struct Robot {
    // ne satisfait pas Parlant : pas de nom()
    void parler() const { std::cout << "Bip bop\n"; }
};

int main() {
    Chien rex;
    presentation(rex);          // OK

    // presentation(Robot{});   // Erreur de compilation CLAIRE :
    //   "Robot" doesn't satisfy constraint "Parlant"
}
```

### Concept avec requires avancé

```cpp
template<typename Cont>
concept ContainerTriable = requires(Cont& c) {
    { c.begin() } -> std::input_or_output_iterator;
    { c.end() }   -> std::input_or_output_iterator;
    { c.size() }  -> std::convertible_to<std::size_t>;
    requires std::totally_ordered<typename Cont::value_type>;
};

template<ContainerTriable C>
void trier(C& c) {
    std::sort(c.begin(), c.end());
}
```

---

## 12. Exercices

### Exercice 1 — Hiérarchie de véhicules
Créez une hiérarchie `Vehicule → Voiture, Moto, Camion`. Chaque classe implémente :
- `double consommation(double km) const` (virtuelle pure).
- `std::string type() const` (virtuelle pure).
- Affichez le coût d'un trajet pour chaque véhicule avec le prix du carburant en paramètre.

### Exercice 2 — Slicing
Écrivez un programme qui démontre le slicing, puis corrigez-le en utilisant le patron de clonage virtuel.

### Exercice 3 — Visiteur avec std::variant
Modélisez des expressions arithmétiques (`Nombre`, `Addition`, `Multiplication`) comme `std::variant` et évaluez-les avec `std::visit`.

### Exercice 4 — Concept personnalisé
Définissez un concept `Triable<T>` qui exige que `T` soit comparable avec `<` et échangeable avec `std::swap`. Utilisez-le pour contraindre un algorithme de tri par insertion.

---

*Chapitre suivant : [14 — Templates](14-templates.md)*
