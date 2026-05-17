// ============================================================
// Chapitre 10 — Classes et Programmation Orientée Objet
// Sujets : class vs struct, membres publics/privés/protégés,
//          méthodes, getters/setters, membres statiques,
//          classe Rectangle complète
// Compilation : g++ -std=c++20 -o ch10 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>  // std::invalid_argument

// ============================================================
// 1. struct vs class
//    - struct : membres publics par défaut
//    - class  : membres privés par défaut
// ============================================================

// struct : idéale pour les données simples (agrégats)
struct Vecteur2D {
    double x, y; // public par défaut

    double norme() const {
        double n2 = x*x + y*y;
        // Racine carrée de Newton
        if (n2 == 0.0) return 0.0;
        double r = n2 / 2.0;
        for (int i = 0; i < 40; ++i) r = 0.5*(r + n2/r);
        return r;
    }

    Vecteur2D operator+(const Vecteur2D& autre) const {
        return {x + autre.x, y + autre.y};
    }

    void afficher() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

// ============================================================
// 2. Classe complète : Rectangle
//    Illustre encapsulation, getters/setters, méthodes,
//    membres statiques
// ============================================================

class Rectangle {
public:
    // ---- Constructeurs ----
    Rectangle()
        : largeur_(1.0), hauteur_(1.0)
    {
        ++nbRectangles_; // compteur statique
    }

    Rectangle(double largeur, double hauteur)
        : largeur_(verifier(largeur, "largeur")),
          hauteur_(verifier(hauteur, "hauteur"))
    {
        ++nbRectangles_;
    }

    // Constructeur de copie (généré automatiquement ici, mais explicite pour l'exemple)
    Rectangle(const Rectangle& autre)
        : largeur_(autre.largeur_), hauteur_(autre.hauteur_)
    {
        ++nbRectangles_;
    }

    // Destructeur
    ~Rectangle() {
        --nbRectangles_;
    }

    // ---- Getters (accesseurs) : const — ne modifient pas l'objet ----
    double largeur() const { return largeur_; }
    double hauteur() const { return hauteur_; }

    // ---- Setters (mutateurs) : valident la donnée avant modification ----
    void setLargeur(double l) {
        largeur_ = verifier(l, "largeur");
    }

    void setHauteur(double h) {
        hauteur_ = verifier(h, "hauteur");
    }

    // ---- Méthodes de calcul ----
    double aire()      const { return largeur_ * hauteur_; }
    double perimetre() const { return 2.0 * (largeur_ + hauteur_); }
    bool   estCarre()  const { return largeur_ == hauteur_; }

    // Mise à l'échelle — modifie l'objet et retourne *this (chaînable)
    Rectangle& miseEchelle(double facteur) {
        largeur_ = verifier(largeur_ * facteur, "largeur");
        hauteur_ = verifier(hauteur_ * facteur, "hauteur");
        return *this;
    }

    // ---- Affichage ----
    void afficher() const {
        std::cout << "Rectangle(" << largeur_ << " x " << hauteur_
                  << ") aire=" << aire()
                  << " perim=" << perimetre();
        if (estCarre()) std::cout << " [carré]";
        std::cout << "\n";
    }

    // ---- Méthode statique ----
    // Méthode statique : appartient à la classe, pas à une instance
    // N'a pas accès à 'this' ni aux membres non statiques
    static int nombreInstances() { return nbRectangles_; }

    static Rectangle carre(double cote) {
        return Rectangle(cote, cote);
    }

    static Rectangle aireEgale(double aire, double largeur) {
        return Rectangle(largeur, aire / largeur);
    }

private:
    // ---- Membres privés (données) ----
    double largeur_;
    double hauteur_;

    // ---- Membre statique ----
    // Partagé par TOUTES les instances de la classe
    // Doit être défini en dehors de la classe (voir après)
    static int nbRectangles_;

    // ---- Méthode privée (utilitaire interne) ----
    static double verifier(double val, const char* nom) {
        if (val <= 0.0)
            throw std::invalid_argument(
                std::string(nom) + " doit être strictement positif");
        return val;
    }
};

// Définition du membre statique (obligatoire hors de la classe)
int Rectangle::nbRectangles_ = 0;

// ============================================================
// 3. Classe avec membres protégés (illustre la base pour l'héritage)
// ============================================================

class Forme {
public:
    explicit Forme(const std::string& nom) : nom_(nom) {}
    virtual ~Forme() = default;

    std::string nom() const { return nom_; }

    virtual double aire()      const = 0; // méthode virtuelle pure
    virtual double perimetre() const = 0;

    void decrire() const {
        std::cout << "Forme : " << nom_
                  << "  aire=" << aire()
                  << "  périmètre=" << perimetre() << "\n";
    }

protected:
    // Accessible depuis cette classe ET les classes dérivées
    std::string nom_;
};

// Classe dérivée simple pour montrer l'accès à protected
class Cercle : public Forme {
public:
    explicit Cercle(double rayon)
        : Forme("Cercle"), rayon_(rayon) {}

    double aire()      const override { return 3.14159265358979 * rayon_ * rayon_; }
    double perimetre() const override { return 2.0 * 3.14159265358979 * rayon_;    }

    double rayon() const { return rayon_; }

    // Accès à nom_ (protégé hérité)
    void renommer(const std::string& n) { nom_ = n; }

private:
    double rayon_;
};

// ============================================================
// 4. Classe avec membres statiques avancés
// ============================================================

class Compteur {
public:
    Compteur()                { ++total_; ++actifs_;  }
    Compteur(const Compteur&) { ++total_; ++actifs_;  }
    ~Compteur()               {           --actifs_;  }

    static int total()  { return total_;  }
    static int actifs() { return actifs_; }

    static void afficherEtat() {
        std::cout << "Compteur : total_créés=" << total_
                  << " actifs=" << actifs_ << "\n";
    }

private:
    static int total_;
    static int actifs_;
};

int Compteur::total_  = 0;
int Compteur::actifs_ = 0;

// ============================================================
// main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. struct — agrégat simple
    // --------------------------------------------------------
    std::cout << "=== struct ===\n";

    Vecteur2D v1{3.0, 4.0};
    Vecteur2D v2{1.0, 2.0};

    std::cout << "v1 = "; v1.afficher();
    std::cout << "  norme=" << v1.norme() << "\n";

    Vecteur2D v3 = v1 + v2;
    std::cout << "v1+v2 = "; v3.afficher(); std::cout << "\n";

    // struct : membres publics par défaut → accès direct
    v1.x = 0.0; v1.y = 0.0;
    std::cout << "v1 réinitialisé : "; v1.afficher(); std::cout << "\n";

    // --------------------------------------------------------
    // 2. class Rectangle
    // --------------------------------------------------------
    std::cout << "\n=== class Rectangle ===\n";

    std::cout << "Instances au départ : " << Rectangle::nombreInstances() << "\n";

    Rectangle r1;            // constructeur par défaut
    Rectangle r2(5.0, 3.0);  // constructeur avec paramètres
    Rectangle r3 = r2;       // constructeur de copie

    std::cout << "Instances après création : " << Rectangle::nombreInstances() << "\n";

    r1.afficher();
    r2.afficher();
    r3.afficher();

    // Getters
    std::cout << "r2.largeur() = " << r2.largeur() << "\n";
    std::cout << "r2.hauteur() = " << r2.hauteur() << "\n";
    std::cout << "r2.aire()    = " << r2.aire()    << "\n";

    // Setters avec validation
    r1.setLargeur(4.0);
    r1.setHauteur(4.0);
    r1.afficher(); // doit afficher [carré]

    // Setter invalide (lève une exception)
    try {
        r1.setLargeur(-1.0);
    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur : " << e.what() << "\n";
    }

    // Chaînage de méthodes
    Rectangle r4(2.0, 3.0);
    r4.miseEchelle(2.0).afficher();

    // Méthodes statiques de fabrique
    Rectangle carre = Rectangle::carre(5.0);
    carre.afficher();

    Rectangle r5 = Rectangle::aireEgale(24.0, 6.0);
    r5.afficher();

    // --------------------------------------------------------
    // 3. Membres statiques — compteur d'instances
    // --------------------------------------------------------
    std::cout << "\n=== Membres statiques ===\n";

    Compteur::afficherEtat(); // avant toute création

    {
        Compteur c1, c2, c3;
        Compteur::afficherEtat();
        {
            Compteur c4 = c1; // copie
            Compteur::afficherEtat();
        } // c4 détruit
        Compteur::afficherEtat();
    } // c1, c2, c3 détruits
    Compteur::afficherEtat();

    std::cout << "Total jamais créés : " << Compteur::total() << "\n";

    // --------------------------------------------------------
    // 4. Classe Forme et héritage simple
    // --------------------------------------------------------
    std::cout << "\n=== Forme (virtuelle) ===\n";

    Cercle c(5.0);
    c.decrire();
    c.renommer("Grand cercle");
    c.decrire();

    // Pointeur vers la classe de base
    Forme* forme = &c;
    forme->decrire(); // appel polymorphe

    // Vecteur de formes
    Cercle cerclePetit(1.0), cercleMoyen(3.0), cercleGrand(7.0);
    std::vector<Forme*> formes = {&cerclePetit, &cercleMoyen, &cercleGrand};

    std::cout << "\nToutes les formes :\n";
    double totalAire = 0.0;
    for (const Forme* f : formes) {
        f->decrire();
        totalAire += f->aire();
    }
    std::cout << "Aire totale : " << totalAire << "\n";

    // --------------------------------------------------------
    // 5. Accès aux membres : résumé
    // --------------------------------------------------------
    std::cout << "\n=== Résumé accès ===\n";
    std::cout << "public    : accessible partout\n";
    std::cout << "private   : accessible uniquement dans la classe\n";
    std::cout << "protected : accessible dans la classe et les classes dérivées\n";

    // Instances de Rectangle à la fin
    std::cout << "\nInstances Rectangle en fin de main : "
              << Rectangle::nombreInstances() << "\n";

    return 0;
}
