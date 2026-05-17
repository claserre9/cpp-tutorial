# Chapitre 12 — Héritage

## Table des matières
1. [Concept d'héritage](#concept-dhéritage)
2. [Syntaxe et accès](#syntaxe-et-accès)
3. [Constructeurs et héritage](#constructeurs-et-héritage)
4. [Redéfinition de méthodes](#redéfinition-de-méthodes)
5. [Héritage et polymorphisme basique](#héritage-et-polymorphisme-basique)
6. [Slicing](#slicing)
7. [Héritage multiple](#héritage-multiple)
8. [Bonnes pratiques](#bonnes-pratiques)

---

## Concept d'héritage

L'héritage permet à une classe **dérivée** (enfant) d'hériter des membres d'une classe **de base** (parent), et d'y ajouter ou redéfinir des comportements.

```
Forme (base)
├── Cercle (dérivée)
├── Rectangle (dérivée)
└── Triangle (dérivée)
```

---

## Syntaxe et accès

```cpp
class Base {
public:
    int pubMembre;
protected:
    int protMembre;
private:
    int privMembre;
};

class Derivee : public Base {
    void exemple() {
        pubMembre = 1;  // OK
        protMembre = 2; // OK
        // privMembre = 3; // ERREUR : inaccessible
    }
};
```

### Types d'héritage

| Héritage | public de Base → | protected de Base → | private de Base → |
|----------|-----------------|---------------------|-------------------|
| `public` | public | protected | inaccessible |
| `protected` | protected | protected | inaccessible |
| `private` | private | private | inaccessible |

> **En pratique :** Utilisez presque toujours `public`. `private` et `protected` servent à implémenter en termes de (composition déguisée).

---

## Constructeurs et héritage

```cpp
#include <iostream>
#include <string>

class Animal {
protected:
    std::string nom;
    int age;

public:
    Animal(const std::string& nom, int age) : nom(nom), age(age) {
        std::cout << "Animal construit : " << nom << "\n";
    }

    virtual ~Animal() { // destructeur virtuel — IMPORTANT
        std::cout << "Animal détruit : " << nom << "\n";
    }

    const std::string& getNom() const { return nom; }
    int getAge() const { return age; }
};

class Chien : public Animal {
    std::string race;

public:
    Chien(const std::string& nom, int age, const std::string& race)
        : Animal(nom, age),  // appel explicite du constructeur de base
          race(race)
    {
        std::cout << "Chien construit : " << race << "\n";
    }

    ~Chien() override {
        std::cout << "Chien détruit : " << race << "\n";
    }

    const std::string& getRace() const { return race; }
};

int main() {
    Chien rex("Rex", 3, "Berger Allemand");
    std::cout << rex.getNom() << ", " << rex.getAge() << " ans, " << rex.getRace() << "\n";
}
```

---

## Redéfinition de méthodes

```cpp
#include <iostream>

class Forme {
public:
    virtual double aire() const = 0;        // méthode virtuelle pure
    virtual double perimetre() const = 0;   // classe abstraite
    virtual void afficher() const {
        std::cout << "Forme — aire=" << aire() << "\n";
    }
    virtual ~Forme() = default;
};

class Cercle : public Forme {
    double rayon;
public:
    explicit Cercle(double r) : rayon(r) {}
    double aire() const override { return 3.14159 * rayon * rayon; }
    double perimetre() const override { return 2 * 3.14159 * rayon; }
    void afficher() const override {
        std::cout << "Cercle r=" << rayon << " — aire=" << aire() << "\n";
    }
};

class Rectangle : public Forme {
    double largeur, hauteur;
public:
    Rectangle(double l, double h) : largeur(l), hauteur(h) {}
    double aire() const override { return largeur * hauteur; }
    double perimetre() const override { return 2 * (largeur + hauteur); }
};
```

> **`override`** : mot-clé C++11 qui demande au compilateur de vérifier que la méthode redéfinit bien une virtuelle de la base. Sans lui, une erreur de signature créerait une nouvelle méthode en silence.

> **`final`** : empêche toute nouvelle redéfinition.

```cpp
class CarréFinal : public Rectangle {
public:
    CarréFinal(double c) : Rectangle(c, c) {}
    double aire() const final override { return /* ... */; }
};
```

---

## Héritage et polymorphisme basique

```cpp
#include <iostream>
#include <vector>
#include <memory>

int main() {
    // Conteneur de pointeurs vers Forme
    std::vector<std::unique_ptr<Forme>> formes;
    formes.push_back(std::make_unique<Cercle>(5.0));
    formes.push_back(std::make_unique<Rectangle>(4.0, 6.0));

    double aire_totale = 0;
    for (const auto& f : formes) {
        f->afficher();
        aire_totale += f->aire();
    }
    std::cout << "Aire totale : " << aire_totale << "\n";
}
```

---

## Slicing

Le slicing survient quand on copie un objet dérivé vers un objet base par valeur.

```cpp
#include <iostream>

class Animal {
public:
    virtual void parler() const { std::cout << "...\n"; }
};

class Chat : public Animal {
public:
    void parler() const override { std::cout << "Miaou\n"; }
};

void mauvais(Animal a) {  // copie par valeur → slice !
    a.parler();
}

void bon(const Animal& a) { // référence → pas de slice
    a.parler();
}

int main() {
    Chat c;
    mauvais(c); // affiche "..." — partie Chat perdue
    bon(c);     // affiche "Miaou" — OK
}
```

---

## Héritage multiple

```cpp
#include <iostream>

class Volant {
public:
    virtual void voler() const { std::cout << "Je vole\n"; }
};

class Nageur {
public:
    virtual void nager() const { std::cout << "Je nage\n"; }
};

class Canard : public Volant, public Nageur {
public:
    void voler() const override { std::cout << "Canard vole\n"; }
    void nager() const override { std::cout << "Canard nage\n"; }
    void coincoin() const { std::cout << "Coin !\n"; }
};

int main() {
    Canard donald;
    donald.voler();
    donald.nager();
    donald.coincoin();
}
```

### Problème du diamant

```cpp
class A { public: int x; };
class B : public A {};
class C : public A {};
class D : public B, public C {};
// D a deux copies de A::x — ambiguïté !

// Solution : héritage virtuel
class B2 : virtual public A {};
class C2 : virtual public A {};
class D2 : public B2, public C2 {};
// D2 n'a qu'une copie de A::x
```

---

## Bonnes pratiques

- **Toujours déclarer le destructeur de base `virtual`** quand la classe est destinée à être héritée (sinon, `delete base_ptr` ne détruit pas l'objet dérivé).
- **Utiliser `override`** sur toutes les méthodes redéfinies.
- **Éviter l'héritage profond** (>3 niveaux) — préférez la composition.
- **Préférer `unique_ptr<Base>`** pour les polymorphismes en conteneur.
- **La règle de Liskov (LSP) :** toute classe dérivée doit pouvoir remplacer sa base sans que le comportement du programme change.

```cpp
// Cas problématique : Carré héritant de Rectangle
class Rectangle {
    virtual void setLargeur(double l) { this->l = l; }
    virtual void setHauteur(double h) { this->h = h; }
};
class Carre : public Rectangle {
    // Doit-il changer les deux ? Viole LSP si on suppose Rectangle.
};
```

---

## Récapitulatif

| Concept | Syntaxe | Note |
|---------|---------|------|
| Héritage public | `class D : public B` | Usage courant |
| Appel constructeur base | `: Base(args)` | Dans liste initialisation |
| Destructeur virtuel | `virtual ~Base()` | Toujours si héritage |
| Redéfinition | `override` | Vérifié à la compilation |
| Bloquer | `final` | Interdit toute redéfinition |
| Héritage multiple | `: public B, public C` | Avec précaution |
| Héritage virtuel | `virtual public A` | Évite duplication en diamant |
