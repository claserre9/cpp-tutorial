# Chapitre 10 — Classes et POO

## Table des matières
1. [Paradigme orienté objet](#paradigme-orienté-objet)
2. [class vs struct](#class-vs-struct)
3. [Membres et méthodes](#membres-et-méthodes)
4. [Encapsulation](#encapsulation)
5. [Membres statiques](#membres-statiques)
6. [Surcharge d'opérateurs](#surcharge-dopérateurs)
7. [Exemple complet — Vecteur2D](#exemple-complet--vecteur2d)

---

## Paradigme orienté objet

La POO regroupe **données** (membres) et **comportements** (méthodes) dans un objet. Les trois piliers :

- **Encapsulation** : cacher les détails d'implémentation
- **Héritage** : réutiliser et spécialiser (ch. 12)
- **Polymorphisme** : même interface, comportements différents (ch. 13)

---

## class vs struct

```cpp
struct PointS {
    double x, y; // public par défaut
};

class PointC {
    double x, y; // private par défaut
public:
    PointC(double x, double y) : x(x), y(y) {}
};
```

> **Convention :** `struct` pour les agrégats de données simples (POD), `class` pour les types avec invariants et comportements.

---

## Membres et méthodes

```cpp
#include <iostream>
#include <cmath>
#include <string>

class Rectangle {
private:
    double largeur;
    double hauteur;
    std::string couleur;

public:
    // Constructeur
    Rectangle(double l, double h, const std::string& c = "blanc")
        : largeur(l), hauteur(h), couleur(c) {}

    // Méthodes const (ne modifient pas l'objet)
    double aire() const { return largeur * hauteur; }
    double perimetre() const { return 2 * (largeur + hauteur); }
    bool estCarre() const { return largeur == hauteur; }

    // Getters
    double getLargeur() const { return largeur; }
    double getHauteur() const { return hauteur; }
    const std::string& getCouleur() const { return couleur; }

    // Setters avec validation
    void setLargeur(double l) {
        if (l > 0) largeur = l;
    }
    void setHauteur(double h) {
        if (h > 0) hauteur = h;
    }
    void setCouleur(const std::string& c) { couleur = c; }

    // Méthode d'affichage
    void afficher() const {
        std::cout << "Rectangle " << couleur
                  << " " << largeur << "x" << hauteur
                  << " — aire=" << aire() << "\n";
    }
};

int main() {
    Rectangle r(5.0, 3.0, "rouge");
    r.afficher();
    std::cout << "Carré ? " << r.estCarre() << "\n";

    r.setLargeur(3.0);
    std::cout << "Carré ? " << r.estCarre() << "\n"; // true
}
```

---

## Encapsulation

L'encapsulation protège l'invariant de l'objet (règle que les données doivent toujours respecter).

```cpp
#include <iostream>
#include <stdexcept>

class ComptesBancaire {
private:
    double solde;      // invariant : solde >= 0

public:
    explicit CompteBancaire(double solde_initial = 0.0) {
        if (solde_initial < 0)
            throw std::invalid_argument("Solde initial négatif");
        solde = solde_initial;
    }

    void deposer(double montant) {
        if (montant <= 0)
            throw std::invalid_argument("Montant doit être positif");
        solde += montant;
    }

    void retirer(double montant) {
        if (montant <= 0)
            throw std::invalid_argument("Montant doit être positif");
        if (montant > solde)
            throw std::runtime_error("Fonds insuffisants");
        solde -= montant;
    }

    double getSolde() const { return solde; }
};
```

---

## Membres statiques

Les membres `static` appartiennent à la **classe**, pas aux instances.

```cpp
#include <iostream>

class Compteur {
private:
    int id;
    static int total;    // partagé entre toutes les instances

public:
    Compteur() : id(++total) {
        std::cout << "Objet #" << id << " créé\n";
    }

    ~Compteur() {
        std::cout << "Objet #" << id << " détruit\n";
    }

    static int getTotal() { return total; }
};

int Compteur::total = 0; // définition hors classe obligatoire

int main() {
    std::cout << "Total : " << Compteur::getTotal() << "\n"; // 0
    {
        Compteur a, b, c;
        std::cout << "Total : " << Compteur::getTotal() << "\n"; // 3
    }
    std::cout << "Total : " << Compteur::getTotal() << "\n"; // 3 (compteur non décrémenté)
}
```

### Méthodes factory statiques

```cpp
class Couleur {
    int r, g, b;
    Couleur(int r, int g, int b) : r(r), g(g), b(b) {}
public:
    static Couleur rouge() { return {255, 0, 0}; }
    static Couleur vert()  { return {0, 255, 0}; }
    static Couleur bleu()  { return {0, 0, 255}; }
};
```

---

## Surcharge d'opérateurs

```cpp
#include <iostream>

class Fraction {
private:
    int num, den;

    static int pgcd(int a, int b) {
        return b == 0 ? a : pgcd(b, a % b);
    }

    void simplifier() {
        int g = pgcd(std::abs(num), std::abs(den));
        num /= g; den /= g;
        if (den < 0) { num = -num; den = -den; }
    }

public:
    Fraction(int n = 0, int d = 1) : num(n), den(d) {
        if (d == 0) throw std::invalid_argument("Dénominateur nul");
        simplifier();
    }

    // Opérateur +
    Fraction operator+(const Fraction& other) const {
        return {num * other.den + other.num * den, den * other.den};
    }

    // Opérateur *
    Fraction operator*(const Fraction& other) const {
        return {num * other.num, den * other.den};
    }

    // Opérateur ==
    bool operator==(const Fraction& other) const {
        return num == other.num && den == other.den;
    }

    bool operator<(const Fraction& other) const {
        return num * other.den < other.num * den;
    }

    // Opérateur de flux (non-membre)
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        if (f.den == 1) return os << f.num;
        return os << f.num << "/" << f.den;
    }
};

int main() {
    Fraction a(1, 2), b(1, 3);
    std::cout << a << " + " << b << " = " << (a + b) << "\n"; // 1/2 + 1/3 = 5/6
    std::cout << a << " * " << b << " = " << (a * b) << "\n"; // 1/2 * 1/3 = 1/6
    std::cout << (a < b ? "a < b" : "a >= b") << "\n";
}
```

---

## Exemple complet — Vecteur2D

```cpp
#include <iostream>
#include <cmath>

class Vecteur2D {
public:
    double x, y;

    Vecteur2D(double x = 0, double y = 0) : x(x), y(y) {}

    double norme() const { return std::sqrt(x*x + y*y); }

    Vecteur2D normalise() const {
        double n = norme();
        if (n == 0) throw std::runtime_error("Vecteur nul");
        return {x/n, y/n};
    }

    double produitScalaire(const Vecteur2D& v) const {
        return x*v.x + y*v.y;
    }

    double angle(const Vecteur2D& v) const {
        return std::acos(produitScalaire(v) / (norme() * v.norme()));
    }

    Vecteur2D operator+(const Vecteur2D& v) const { return {x+v.x, y+v.y}; }
    Vecteur2D operator-(const Vecteur2D& v) const { return {x-v.x, y-v.y}; }
    Vecteur2D operator*(double s) const { return {x*s, y*s}; }
    Vecteur2D& operator+=(const Vecteur2D& v) { x+=v.x; y+=v.y; return *this; }

    bool operator==(const Vecteur2D& v) const { return x==v.x && y==v.y; }

    friend std::ostream& operator<<(std::ostream& os, const Vecteur2D& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }

    // Multiplication scalaire commutative : s * v
    friend Vecteur2D operator*(double s, const Vecteur2D& v) {
        return v * s;
    }
};

int main() {
    Vecteur2D a(3, 4), b(1, 0);
    std::cout << "a = " << a << "\n";
    std::cout << "|a| = " << a.norme() << "\n";       // 5
    std::cout << "a + b = " << (a + b) << "\n";
    std::cout << "2 * a = " << (2.0 * a) << "\n";
    std::cout << "a · b = " << a.produitScalaire(b) << "\n";

    auto n = a.normalise();
    std::cout << "a normalisé = " << n << "\n";
    std::cout << "|n| = " << n.norme() << "\n"; // ≈ 1
}
```

---

## Récapitulatif

| Concept | Mot-clé | Description |
|---------|---------|-------------|
| Accès privé | `private` | Accessible seulement depuis la classe |
| Accès public | `public` | Accessible partout |
| Méthode constante | `const` après () | Ne modifie pas l'objet |
| Membre statique | `static` | Partagé entre toutes les instances |
| Ami | `friend` | Accès aux membres privés depuis une fonction externe |
