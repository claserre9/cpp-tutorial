# Exercices — Chapitre 10 : Classes et objets

Ces exercices couvrent la définition de classes, les membres publics/privés, les getters/setters, la surcharge d'opérateurs et la conception orientée objet. Vous apprendrez à modéliser des entités du monde réel en classes C++.

---

## Exercice 1 — Classe Nombre complexe ⭐

**Objectif :** Créer une classe avec surcharge d'opérateurs arithmétiques.

Implémentez la classe `Complexe` représentant un nombre complexe `a + bi` :

```cpp
class Complexe {
public:
    Complexe(double reel = 0, double imag = 0);

    double reel() const;
    double imag() const;
    double module() const;   // √(a² + b²)
    double argument() const; // atan2(b, a) en radians

    Complexe operator+(const Complexe& autre) const;
    Complexe operator-(const Complexe& autre) const;
    Complexe operator*(const Complexe& autre) const;
    Complexe operator/(const Complexe& autre) const;
    Complexe conjugue() const;

    bool operator==(const Complexe& autre) const;

    friend std::ostream& operator<<(std::ostream& os, const Complexe& c);
    friend std::istream& operator>>(std::istream& is, Complexe& c);
};
```

**Tests :**
```
Complexe z1(3, 4), z2(1, -2);
z1 + z2 = 4+2i
z1 * z2 = (3+4i)(1-2i) = 11-2i
|z1|    = 5.00
arg(z1) = 0.9273 rad
z1 / z2 = -1+2i
```

---

## Exercice 2 — Classe CompteBancaire ⭐⭐

**Objectif :** Encapsuler un état avec validation et historique.

```cpp
class CompteBancaire {
public:
    CompteBancaire(std::string titulaire, double solde_initial = 0);

    void deposer(double montant);
    bool retirer(double montant);  // false si solde insuffisant
    void virer_vers(CompteBancaire& dest, double montant);

    double solde() const;
    std::string titulaire() const;
    std::string numero() const;    // Généré automatiquement (ex: "FR001")

    void afficher_releve() const;  // Historique des opérations

    friend std::ostream& operator<<(std::ostream& os, const CompteBancaire& c);

private:
    std::string titulaire_;
    std::string numero_;
    double solde_;
    std::vector<std::string> historique_;
    static int compteur_comptes_;  // Pour générer les numéros
};
```

**Démonstration :**
```
Compte créé : FR001 — Alice (solde: 1000.00 €)
Dépôt 500 €      → solde: 1500.00 €
Retrait 200 €    → solde: 1300.00 €
Retrait 2000 €   → REFUSÉ (solde insuffisant)
Virement 300 €   → Alice: 1000.00 €, Bob: 800.00 €

=== Relevé FR001 — Alice ===
Dépôt    +1000.00 €    Solde: 1000.00 €
Dépôt     +500.00 €    Solde: 1500.00 €
Retrait   -200.00 €    Solde: 1300.00 €
Virement  -300.00 €    Solde: 1000.00 €
```

---

## Exercice 3 — Classe Date avec validation ⭐⭐⭐

**Objectif :** Implémenter une classe avec invariants et calculs calendaires.

```cpp
class Date {
public:
    Date(int jour, int mois, int annee);

    int jour() const;
    int mois() const;
    int annee() const;

    bool est_valide() const;
    bool est_bissextile() const;
    int  jours_dans_mois() const;
    int  jour_de_annee() const;   // 1 à 365/366

    Date lendemain() const;
    Date hier() const;
    int  difference_jours(const Date& autre) const; // |this - autre|

    bool operator<(const Date& autre) const;
    bool operator==(const Date& autre) const;
    bool operator<=(const Date& autre) const;

    friend std::ostream& operator<<(std::ostream& os, const Date& d);
    // Format : "24 décembre 2024"
};
```

**Tests :**
```
Date d1(25, 12, 2024);
Date d2(1, 1, 2025);
d1.lendemain() = 26 décembre 2024
d2.hier()      = 31 décembre 2024
d1 < d2        = true
difference_jours(d1, d2) = 7
Date invalide(31, 2, 2024) → exception ou est_valide() = false
```

---

## Exercice 4 — Matrice 2×2 avec opérateurs ⭐⭐⭐

**Objectif :** Surcharger les opérateurs arithmétiques pour un type mathématique.

```cpp
class Matrice2x2 {
public:
    Matrice2x2(double a=0, double b=0, double c=0, double d=0);
    // Représente [[a, b], [c, d]]

    double operator()(int i, int j) const; // Accès element (i,j)
    double& operator()(int i, int j);

    Matrice2x2 operator+(const Matrice2x2& autre) const;
    Matrice2x2 operator*(const Matrice2x2& autre) const;
    Matrice2x2 operator*(double scalaire) const;
    Matrice2x2 transposee() const;
    double determinant() const;
    Matrice2x2 inverse() const;  // Lance std::runtime_error si det=0

    static Matrice2x2 identite();
    static Matrice2x2 rotation(double angle_rad);

    friend std::ostream& operator<<(std::ostream& os, const Matrice2x2& m);
};
```

**Tests :**
```
Matrice2x2 A(1,2,3,4), B(5,6,7,8);
A + B = [[6,8],[10,12]]
A * B = [[19,22],[43,50]]
det(A) = -2
inv(A) = [[-2, 1],[1.5, -0.5]]
rotation(π/4) * rotation(π/4) ≈ rotation(π/2)
```

---

## Exercice 5 — Jeu de cartes (Carte et Paquet) ⭐⭐⭐⭐⭐

**Objectif :** Concevoir un système de classes interactif complet.

Modélisez un jeu de 52 cartes françaises :

```cpp
enum class Couleur { Coeur, Carreau, Trefle, Pique };
enum class Valeur  { Deux=2, Trois, Quatre, Cinq, Six, Sept, Huit,
                     Neuf, Dix, Valet, Dame, Roi, As };

class Carte {
public:
    Carte(Valeur v, Couleur c);
    Valeur valeur() const;
    Couleur couleur() const;
    int points() const;   // As=11, Figures=10, autres=valeur nominale
    std::string to_string() const;  // "As de Cœur"

    bool operator<(const Carte& autre) const;  // Compare les valeurs
    bool operator==(const Carte& autre) const;
    friend std::ostream& operator<<(std::ostream& os, const Carte& c);
};

class Paquet {
public:
    Paquet();                        // Crée le paquet de 52 cartes
    void melanger();                 // Mélange aléatoire (std::shuffle)
    Carte piocher();                 // Retire et retourne la carte du dessus
    void afficher() const;
    int nb_cartes() const;
    bool est_vide() const;

    // Distribue n cartes à chaque joueur (vecteur de mains)
    std::vector<std::vector<Carte>> distribuer(int nb_joueurs, int nb_cartes);
};
```

**Application :** Simulez une distribution de belote (4 joueurs, 8 cartes chacun) et affichez les mains triées par couleur puis par valeur. Calculez le total de points de chaque main.
