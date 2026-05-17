# Chapitre 11 — Constructeurs et destructeurs

## Table des matières
1. [Cycle de vie d'un objet](#cycle-de-vie-dun-objet)
2. [Constructeur par défaut](#constructeur-par-défaut)
3. [Constructeurs paramétrés](#constructeurs-paramétrés)
4. [Liste d'initialisation](#liste-dinitialisation)
5. [Constructeur de copie](#constructeur-de-copie)
6. [Constructeur de déplacement](#constructeur-de-déplacement)
7. [Destructeur](#destructeur)
8. [Règle de 0, 3 et 5](#règle-de-0-3-et-5)
9. [`= default` et `= delete`](#-default-et--delete)

---

## Cycle de vie d'un objet

```
Construction → Utilisation → Destruction
```

```cpp
#include <iostream>
#include <string>

class ObjetDemo {
    std::string nom;
public:
    ObjetDemo(const std::string& n) : nom(n) {
        std::cout << "Construit : " << nom << "\n";
    }
    ~ObjetDemo() {
        std::cout << "Détruit : " << nom << "\n";
    }
};

int main() {
    ObjetDemo a("A");       // Construit A
    {
        ObjetDemo b("B");   // Construit B
        ObjetDemo c("C");   // Construit C
    }                       // Détruit C, puis B (ordre inverse)
    // Détruit A à la fin de main
}
```

Sortie :
```
Construit : A
Construit : B
Construit : C
Détruit : C
Détruit : B
Détruit : A
```

---

## Constructeur par défaut

Appelé sans arguments. Si vous ne définissez aucun constructeur, le compilateur en génère un par défaut (qui initialise par défaut les membres).

```cpp
class Point {
public:
    double x, y;
    // Constructeur par défaut généré automatiquement
};

Point p; // x et y ont des valeurs indéterminées !

class PointSûr {
public:
    double x = 0, y = 0; // valeurs membres par défaut (C++11)
};

PointSûr ps; // x == 0, y == 0
```

```cpp
class Vide {
public:
    Vide() {} // constructeur par défaut explicite
    Vide(int) {} // constructeur paramétré
};

Vide v1;   // constructeur par défaut
Vide v2(5); // constructeur paramétré
```

---

## Constructeurs paramétrés

```cpp
#include <iostream>
#include <string>

class Etudiant {
private:
    std::string nom;
    int age;
    double moyenne;

public:
    // Constructeur principal
    Etudiant(const std::string& nom, int age, double moy)
        : nom(nom), age(age), moyenne(moy) {}

    // Constructeur avec valeur par défaut
    Etudiant(const std::string& nom, int age)
        : Etudiant(nom, age, 0.0) {} // délégation (C++11)

    void afficher() const {
        std::cout << nom << " (age=" << age << ", moy=" << moyenne << ")\n";
    }
};

int main() {
    Etudiant e1("Alice", 20, 15.5);
    Etudiant e2("Bob", 22); // délègue avec moy=0.0
    e1.afficher();
    e2.afficher();
}
```

### Constructeur `explicit`

Empêche les conversions implicites non désirées.

```cpp
class Fraction {
    int num, den;
public:
    explicit Fraction(int n, int d = 1) : num(n), den(d) {}
};

void traiter(Fraction f) {}

traiter(Fraction(3, 4)); // OK
traiter(3);              // ERREUR avec explicit — ambiguïté levée
```

---

## Liste d'initialisation

Syntaxe `membre(valeur)` après le `:` dans le constructeur. **Toujours préférer la liste d'initialisation** à l'affectation dans le corps.

```cpp
class Segment {
    const double longueur; // const — ne peut être que initialisé
    int& reference;        // référence — doit être initialisée
    double x, y;

public:
    Segment(double lon, int& ref, double x, double y)
        : longueur(lon),  // ordre = ordre de déclaration dans la classe !
          reference(ref),
          x(x),
          y(y)
    {
        // longueur = lon; // ERREUR : impossible d'affecter un const
    }
};
```

> **Important :** L'ordre d'initialisation suit l'ordre de **déclaration** dans la classe, pas l'ordre de la liste. Écrire la liste dans le même ordre évite les bugs subtils.

---

## Constructeur de copie

Crée un nouvel objet comme copie d'un objet existant.

```cpp
class Buffer {
    int* data;
    std::size_t taille;

public:
    Buffer(std::size_t n) : data(new int[n]()), taille(n) {}

    // Constructeur de copie — copie profonde
    Buffer(const Buffer& other)
        : data(new int[other.taille]), taille(other.taille)
    {
        std::copy(other.data, other.data + other.taille, data);
    }

    // Opérateur d'affectation par copie
    Buffer& operator=(Buffer other) { // copy-and-swap
        std::swap(data, other.data);
        std::swap(taille, other.taille);
        return *this;
    }

    ~Buffer() { delete[] data; }

    int& operator[](std::size_t i) { return data[i]; }
    std::size_t size() const { return taille; }
};
```

### Copie superficielle vs profonde

```cpp
// MAUVAIS : copie superficielle (générée par défaut)
class MauvaisBuffer {
    int* data;
    MauvaisBuffer(const MauvaisBuffer& other) : data(other.data) {}
    // data pointe sur le même tableau → double free au destructeur !
};
```

---

## Constructeur de déplacement

Efficacement "vole" les ressources d'un objet temporaire (rvalue).

```cpp
class Buffer {
    int* data;
    std::size_t taille;

public:
    // Move constructor
    Buffer(Buffer&& other) noexcept
        : data(other.data), taille(other.taille)
    {
        other.data = nullptr;  // l'original ne possède plus rien
        other.taille = 0;
    }

    // Move assignment
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            taille = other.taille;
            other.data = nullptr;
            other.taille = 0;
        }
        return *this;
    }
};
```

---

## Destructeur

Appelé automatiquement quand l'objet est détruit.

```cpp
class GestionFichier {
    FILE* fichier;
public:
    GestionFichier(const char* nom) : fichier(fopen(nom, "r")) {
        if (!fichier) throw std::runtime_error("Impossible d'ouvrir");
    }

    ~GestionFichier() {
        if (fichier) {
            fclose(fichier);
            fichier = nullptr;
        }
    }
    // Pas de copie — unique propriétaire
    GestionFichier(const GestionFichier&) = delete;
    GestionFichier& operator=(const GestionFichier&) = delete;
};
```

---

## Règle de 0, 3 et 5

**Règle de 0 :** Si votre classe n'a pas de ressources à gérer (pas de `new`/fichiers/mutex), ne définissez aucune des 5 opérations spéciales. Laissez le compilateur générer.

**Règle de 3 :** Si vous définissez l'un de {destructeur, constructeur de copie, opérateur d'affectation}, définissez les 3.

**Règle de 5 (C++11) :** Si vous définissez l'un des 5 ({destructeur, copie ctor, copie assign, move ctor, move assign}), définissez les 5.

```cpp
class Ressource {
    int* data;
    std::size_t n;

public:
    Ressource(std::size_t n) : data(new int[n]()), n(n) {}

    ~Ressource()                              { delete[] data; }               // 1
    Ressource(const Ressource& o)             : data(new int[o.n]), n(o.n)    // 2
        { std::copy(o.data, o.data+n, data); }
    Ressource& operator=(Ressource o)         { std::swap(data,o.data);        // 3
                                               std::swap(n,o.n); return *this; }
    Ressource(Ressource&& o) noexcept         : data(o.data), n(o.n)          // 4
        { o.data=nullptr; o.n=0; }
    Ressource& operator=(Ressource&& o) noexcept {                            // 5
        if(this!=&o){ delete[] data; data=o.data; n=o.n; o.data=nullptr; o.n=0; }
        return *this;
    }
};
```

---

## `= default` et `= delete`

```cpp
class Exemple {
public:
    Exemple() = default;                    // générer le constructeur par défaut
    Exemple(const Exemple&) = default;      // copie générée
    Exemple& operator=(const Exemple&) = default;

    // Interdire le déplacement
    Exemple(Exemple&&) = delete;
    Exemple& operator=(Exemple&&) = delete;
};

// Non-copiable (mutex, fichiers exclusifs)
class NonCopiable {
public:
    NonCopiable() = default;
    NonCopiable(const NonCopiable&) = delete;
    NonCopiable& operator=(const NonCopiable&) = delete;
};
```

---

## Récapitulatif

| Opération | Signature | Quand |
|-----------|-----------|-------|
| Constructeur par défaut | `T()` | Création sans arguments |
| Constructeur paramétré | `T(args...)` | Création avec arguments |
| Constructeur de copie | `T(const T&)` | Copie explicite ou passage par valeur |
| Opérateur de copie | `T& operator=(const T&)` | Affectation depuis lvalue |
| Constructeur de déplacement | `T(T&&)` | Déplacement depuis rvalue |
| Opérateur de déplacement | `T& operator=(T&&)` | Affectation depuis rvalue |
| Destructeur | `~T()` | Fin de vie de l'objet |
