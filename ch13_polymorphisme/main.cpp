// Chapitre 13 : Polymorphisme
// Sujets : virtual, override, final, pure virtual (=0), classes abstraites,
//          concept de vtable, dynamic_cast, typeid

#include <iostream>
#include <vector>
#include <memory>
#include <typeinfo>

// ─────────────────────────────────────────────
// 1. Classe abstraite : au moins une méthode purement virtuelle
// ─────────────────────────────────────────────

class Forme {
public:
    // Méthode purement virtuelle : la classe devient abstraite
    // (impossible d'instancier Forme directement)
    virtual double aire() const = 0;
    virtual double perimetre() const = 0;

    // Méthode virtuelle avec implémentation par défaut
    virtual void afficher() const {
        std::cout << "Forme : aire=" << aire()
                  << ", perimetre=" << perimetre() << "\n";
    }

    // Destructeur TOUJOURS virtuel dans une classe de base polymorphe
    virtual ~Forme() = default;
};

// ─────────────────────────────────────────────
// 2. Classe concrète héritant de Forme
// ─────────────────────────────────────────────

class Cercle : public Forme {
    double rayon_;
public:
    explicit Cercle(double r) : rayon_{r} {}

    // override : le compilateur vérifie qu'on surcharge bien une méthode virtuelle
    double aire() const override {
        return 3.14159265358979 * rayon_ * rayon_;
    }

    double perimetre() const override {
        return 2.0 * 3.14159265358979 * rayon_;
    }

    void afficher() const override {
        std::cout << "Cercle(r=" << rayon_ << ") : "
                  << "aire=" << aire()
                  << ", perimetre=" << perimetre() << "\n";
    }

    double rayon() const { return rayon_; }
};

class Rectangle : public Forme {
    double largeur_, hauteur_;
public:
    Rectangle(double l, double h) : largeur_{l}, hauteur_{h} {}

    double aire() const override {
        return largeur_ * hauteur_;
    }

    double perimetre() const override {
        return 2.0 * (largeur_ + hauteur_);
    }

    void afficher() const override {
        std::cout << "Rectangle(" << largeur_ << "x" << hauteur_ << ") : "
                  << "aire=" << aire()
                  << ", perimetre=" << perimetre() << "\n";
    }
};

// ─────────────────────────────────────────────
// 3. Classe finale : impossible d'en hériter
// ─────────────────────────────────────────────

class CarreSpecial final : public Rectangle {
public:
    explicit CarreSpecial(double cote) : Rectangle{cote, cote} {}
    // On ne peut pas dériver de CarreSpecial
};

// ─────────────────────────────────────────────
// 4. Méthode finale : impossible de la surcharger dans les sous-classes
// ─────────────────────────────────────────────

class Triangle : public Forme {
    double base_, hauteur_;
public:
    Triangle(double b, double h) : base_{b}, hauteur_{h} {}

    double aire() const override final {   // final : plus de surcharge possible
        return 0.5 * base_ * hauteur_;
    }

    double perimetre() const override {
        // Approximation pour un triangle isocèle
        double cote = std::sqrt(hauteur_ * hauteur_ + (base_ / 2.0) * (base_ / 2.0));
        return base_ + 2.0 * cote;
    }
};

// ─────────────────────────────────────────────
// 5. Hiérarchie avec interface secondaire
// ─────────────────────────────────────────────

class Dessinable {
public:
    virtual void dessiner() const = 0;
    virtual ~Dessinable() = default;
};

class FormeDessinable : public Forme, public Dessinable {
public:
    // Doit implémenter les méthodes pures des deux interfaces
};

class Ellipse : public FormeDessinable {
    double a_, b_;   // demi-axes
public:
    Ellipse(double a, double b) : a_{a}, b_{b} {}

    double aire() const override {
        return 3.14159265358979 * a_ * b_;
    }

    double perimetre() const override {
        // Approximation de Ramanujan
        double h = (a_ - b_) * (a_ - b_) / ((a_ + b_) * (a_ + b_));
        return 3.14159265358979 * (a_ + b_) * (1.0 + 3.0 * h / (10.0 + std::sqrt(4.0 - 3.0 * h)));
    }

    void dessiner() const override {
        std::cout << "  [dessin d'une ellipse " << a_ << "x" << b_ << "]\n";
    }
};

// ─────────────────────────────────────────────
// 6. Concept de vtable (expliqué en commentaires)
// ─────────────────────────────────────────────
// Lorsqu'une classe possède au moins une méthode virtuelle, le compilateur crée
// une table de pointeurs de fonctions (vtable) associée à cette classe.
// Chaque objet contient un pointeur caché (vptr) vers la vtable de sa vrai classe.
// Lors d'un appel comme "forme->aire()", le vptr est suivi → entrée dans la vtable
// → appel de la bonne implémentation. C'est le dispatch dynamique.

// ─────────────────────────────────────────────
// 7. dynamic_cast et typeid
// ─────────────────────────────────────────────

void analyserForme(const Forme* f) {
    // typeid : RTTI (Run-Time Type Information)
    std::cout << "Type réel : " << typeid(*f).name() << "\n";

    // dynamic_cast vers pointeur : renvoie nullptr si échec
    if (const Cercle* c = dynamic_cast<const Cercle*>(f)) {
        std::cout << "  -> C'est un Cercle de rayon " << c->rayon() << "\n";
    } else if (dynamic_cast<const Rectangle*>(f)) {
        std::cout << "  -> C'est un Rectangle\n";
    } else {
        std::cout << "  -> Forme inconnue\n";
    }
}

void analyserFormeRef(const Forme& f) {
    // dynamic_cast vers référence : lève std::bad_cast si échec
    try {
        const Cercle& c = dynamic_cast<const Cercle&>(f);
        std::cout << "Cast vers Cercle réussi, rayon=" << c.rayon() << "\n";
    } catch (const std::bad_cast& e) {
        std::cout << "bad_cast : " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────

int main() {
    std::cout << "=== Chapitre 13 : Polymorphisme ===\n\n";

    // --- Polymorphisme via pointeurs de base ---
    std::cout << "-- Tableau de formes polymorphes --\n";
    std::vector<std::unique_ptr<Forme>> formes;
    formes.push_back(std::make_unique<Cercle>(5.0));
    formes.push_back(std::make_unique<Rectangle>(4.0, 6.0));
    formes.push_back(std::make_unique<Triangle>(3.0, 4.0));
    formes.push_back(std::make_unique<CarreSpecial>(3.0));
    formes.push_back(std::make_unique<Ellipse>(5.0, 3.0));

    for (const auto& f : formes) {
        f->afficher();
    }

    // --- dynamic_cast et typeid ---
    std::cout << "\n-- dynamic_cast et typeid --\n";
    Cercle c{7.0};
    Rectangle r{2.0, 8.0};

    analyserForme(&c);
    analyserForme(&r);

    std::cout << "\n-- dynamic_cast sur référence --\n";
    analyserFormeRef(c);    // succès
    analyserFormeRef(r);    // lève bad_cast

    // --- typeid comparaison ---
    std::cout << "\n-- Comparaison de types avec typeid --\n";
    Forme* f1 = new Cercle{1.0};
    Forme* f2 = new Rectangle{1.0, 1.0};

    if (typeid(*f1) == typeid(*f2)) {
        std::cout << "Même type\n";
    } else {
        std::cout << "Types différents : "
                  << typeid(*f1).name() << " vs " << typeid(*f2).name() << "\n";
    }

    delete f1;
    delete f2;

    // --- Interface Dessinable ---
    std::cout << "\n-- Interface secondaire (Dessinable) --\n";
    Ellipse el{4.0, 2.0};
    el.afficher();
    el.dessiner();

    // Cast vers interface Dessinable
    Dessinable* d = &el;
    d->dessiner();

    // --- Démonstration : on ne peut pas instancier une classe abstraite ---
    // Forme f;  // ERREUR : classe abstraite

    std::cout << "\n=== Fin du chapitre 13 ===\n";
    return 0;
}
