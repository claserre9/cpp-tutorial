// ============================================================
// Chapitre 11 — Constructeurs et Destructeurs
// Sujets : constructeur par défaut, avec paramètres, de copie,
//          d'affectation, destructeur, liste d'initialisation,
//          délégation, explicit, classe Matrice
// Compilation : g++ -std=c++20 -o ch11 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <stdexcept>   // std::invalid_argument, std::out_of_range
#include <algorithm>   // std::copy, std::fill

// ============================================================
// 1. Classe simple pour illustrer l'ordre de construction/destruction
// ============================================================

class Journalise {
public:
    explicit Journalise(const std::string& nom) : nom_(nom) {
        std::cout << "  [+] Journalise(\"" << nom_ << "\") construit\n";
    }

    Journalise(const Journalise& autre) : nom_(autre.nom_ + "_copie") {
        std::cout << "  [+] Journalise(copie \"" << nom_ << "\")\n";
    }

    Journalise& operator=(const Journalise& autre) {
        if (this != &autre) {
            std::cout << "  [=] Journalise::operator= \"" << nom_
                      << "\" <- \"" << autre.nom_ << "\"\n";
            nom_ = autre.nom_;
        }
        return *this;
    }

    ~Journalise() {
        std::cout << "  [-] Journalise(\"" << nom_ << "\") détruit\n";
    }

    const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

// ============================================================
// 2. Classe illustrant la liste d'initialisation et la délégation
// ============================================================

class Personne {
public:
    // Constructeur par défaut — délègue vers le constructeur à 3 paramètres
    Personne()
        : Personne("Inconnu", "Inconnu", 0) // délégation (C++11)
    {}

    // Constructeur avec paramètres — liste d'initialisation membre
    // La liste d'initialisation est PLUS EFFICACE que l'affectation dans le corps
    Personne(const std::string& prenom, const std::string& nom, int age)
        : prenom_(prenom),   // initialisation directe (pas d'affectation)
          nom_(nom),
          age_(validerAge(age))
    {}

    // Constructeur de copie
    Personne(const Personne& autre)
        : prenom_(autre.prenom_),
          nom_(autre.nom_),
          age_(autre.age_)
    {
        std::cout << "  [copie] Personne \"" << prenom_ << "\"\n";
    }

    // Opérateur d'affectation (copy assignment)
    Personne& operator=(const Personne& autre) {
        if (this != &autre) { // protection contre l'auto-affectation
            prenom_ = autre.prenom_;
            nom_    = autre.nom_;
            age_    = autre.age_;
            std::cout << "  [=] Personne \"" << prenom_ << "\"\n";
        }
        return *this;
    }

    // Destructeur (ici trivial, mais montré pour la complétude)
    ~Personne() = default; // = default : laisser le compilateur générer

    // Accesseurs
    const std::string& prenom() const { return prenom_; }
    const std::string& nom()    const { return nom_;    }
    int                age()    const { return age_;    }

    void afficher() const {
        std::cout << prenom_ << " " << nom_ << " (" << age_ << " ans)\n";
    }

private:
    std::string prenom_;
    std::string nom_;
    int         age_;

    static int validerAge(int a) {
        if (a < 0 || a > 150)
            throw std::invalid_argument("Age invalide: " + std::to_string(a));
        return a;
    }
};

// ============================================================
// 3. explicit — empêche les conversions implicites indésirables
// ============================================================

class Fraction {
public:
    // Sans explicit : Fraction f = 5; compilerait silencieusement
    explicit Fraction(int numerateur, int denominateur = 1)
        : num_(numerateur), den_(verifierDen(denominateur))
    {
        simplifier();
    }

    explicit Fraction(double val)
        : num_(static_cast<int>(val * 1000)), den_(1000)
    {
        simplifier();
    }

    void afficher() const {
        if (den_ == 1)
            std::cout << num_;
        else
            std::cout << num_ << "/" << den_;
    }

    Fraction operator+(const Fraction& autre) const {
        return Fraction(num_ * autre.den_ + autre.num_ * den_,
                        den_ * autre.den_);
    }

    double valeur() const { return static_cast<double>(num_) / den_; }

private:
    int num_, den_;

    static int verifierDen(int d) {
        if (d == 0) throw std::invalid_argument("Dénominateur nul");
        return d > 0 ? d : -d;
    }

    // PGCD par l'algorithme d'Euclide
    static int pgcd(int a, int b) {
        a = a < 0 ? -a : a;
        b = b < 0 ? -b : b;
        while (b) { int t = b; b = a % b; a = t; }
        return a;
    }

    void simplifier() {
        if (den_ < 0) { num_ = -num_; den_ = -den_; }
        int g = pgcd(num_ < 0 ? -num_ : num_, den_);
        if (g > 1) { num_ /= g; den_ /= g; }
    }
};

// ============================================================
// 4. Classe Matrice — démontre la gestion de ressources
//    avec new[]/delete[], et la règle des 5
// ============================================================

class Matrice {
public:
    // Constructeur par défaut
    Matrice()
        : lignes_(0), cols_(0), data_(nullptr)
    {}

    // Constructeur avec dimensions
    Matrice(int lignes, int cols, double valInit = 0.0)
        : lignes_(verifierDim(lignes, "lignes")),
          cols_(verifierDim(cols, "cols")),
          data_(new double[static_cast<std::size_t>(lignes) * cols])
    {
        std::fill(data_, data_ + lignes_ * cols_, valInit);
    }

    // Constructeur de copie (deep copy — copie les données)
    Matrice(const Matrice& autre)
        : lignes_(autre.lignes_),
          cols_(autre.cols_),
          data_(autre.lignes_ * autre.cols_ > 0
                ? new double[static_cast<std::size_t>(autre.lignes_) * autre.cols_]
                : nullptr)
    {
        if (data_) {
            std::copy(autre.data_,
                      autre.data_ + lignes_ * cols_,
                      data_);
        }
        std::cout << "  [copie Matrice " << lignes_ << "x" << cols_ << "]\n";
    }

    // Opérateur d'affectation (copy-and-swap idiom)
    Matrice& operator=(const Matrice& autre) {
        if (this != &autre) {
            // Créer une copie temporaire, puis échanger
            Matrice temp(autre);
            swap(temp);
            std::cout << "  [affectation Matrice]\n";
        }
        return *this;
    }

    // Destructeur — libère la mémoire allouée dynamiquement
    ~Matrice() {
        delete[] data_; // safe même si data_ == nullptr
        data_ = nullptr;
        std::cout << "  [~Matrice " << lignes_ << "x" << cols_ << "]\n";
    }

    // Accesseurs
    int lignes() const { return lignes_; }
    int cols()   const { return cols_;   }

    // Opérateur () pour accéder à l'élément (i,j)
    double& operator()(int i, int j) {
        verifierIndice(i, j);
        return data_[static_cast<std::size_t>(i) * cols_ + j];
    }

    const double& operator()(int i, int j) const {
        verifierIndice(i, j);
        return data_[static_cast<std::size_t>(i) * cols_ + j];
    }

    // Remplissage avec une valeur
    void remplir(double val) {
        std::fill(data_, data_ + lignes_ * cols_, val);
    }

    // Addition de matrices
    Matrice operator+(const Matrice& autre) const {
        if (lignes_ != autre.lignes_ || cols_ != autre.cols_)
            throw std::invalid_argument("Dimensions incompatibles pour l'addition");
        Matrice res(lignes_, cols_);
        for (int k = 0; k < lignes_ * cols_; ++k)
            res.data_[k] = data_[k] + autre.data_[k];
        return res;
    }

    // Affichage
    void afficher(const std::string& label = "") const {
        if (!label.empty()) std::cout << label << " :\n";
        for (int i = 0; i < lignes_; ++i) {
            std::cout << "  [ ";
            for (int j = 0; j < cols_; ++j) {
                double v = (*this)(i, j);
                if (v >= 0) std::cout << " ";
                std::cout << v;
                if (j + 1 < cols_) std::cout << "  ";
            }
            std::cout << " ]\n";
        }
    }

private:
    int     lignes_;
    int     cols_;
    double* data_;   // pointeur vers les données sur le tas

    static int verifierDim(int d, const char* nom) {
        if (d <= 0)
            throw std::invalid_argument(std::string(nom) + " doit être > 0");
        return d;
    }

    void verifierIndice(int i, int j) const {
        if (i < 0 || i >= lignes_ || j < 0 || j >= cols_)
            throw std::out_of_range("Indice hors limites");
    }

    void swap(Matrice& autre) noexcept {
        std::swap(lignes_, autre.lignes_);
        std::swap(cols_,   autre.cols_);
        std::swap(data_,   autre.data_);
    }
};

// ============================================================
// main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Ordre construction / destruction
    // --------------------------------------------------------
    std::cout << "=== Ordre construction/destruction ===\n";
    {
        Journalise j1("Alpha");
        Journalise j2("Beta");
        Journalise j3(j1);       // constructeur de copie
        j2 = j3;                  // opérateur d'affectation
    } // destruction en ordre inverse : j3, j2, j1
    std::cout << "--- fin du bloc ---\n";

    // --------------------------------------------------------
    // 2. Classe Personne — délégation et liste d'init
    // --------------------------------------------------------
    std::cout << "\n=== Personne (délégation, liste d'init) ===\n";

    Personne p1;                              // constructeur par défaut (délègue)
    Personne p2("Alice", "Martin", 30);       // constructeur paramétré
    Personne p3 = p2;                         // constructeur de copie
    Personne p4("Bob", "Dupont", 25);

    p1.afficher();
    p2.afficher();
    p3.afficher();

    p1 = p4; // affectation
    p1.afficher();

    // Exception sur âge invalide
    try {
        Personne pMauvais("X", "Y", -5);
    } catch (const std::invalid_argument& e) {
        std::cout << "Erreur attendue : " << e.what() << "\n";
    }

    // --------------------------------------------------------
    // 3. explicit
    // --------------------------------------------------------
    std::cout << "\n=== explicit ===\n";

    Fraction f1(3, 4);          // 3/4
    Fraction f2(1, 2);          // 1/2
    Fraction f3 = f1 + f2;      // 3/4 + 1/2 = 5/4

    std::cout << "f1 = "; f1.afficher();
    std::cout << "\nf2 = "; f2.afficher();
    std::cout << "\nf1 + f2 = "; f3.afficher();
    std::cout << " = " << f3.valeur() << "\n";

    Fraction f4(6, 4);          // simplifié en 3/2
    std::cout << "6/4 simplifié = "; f4.afficher(); std::cout << "\n";

    // explicit empêche : Fraction f = 5; (conversion implicite interdite)
    // Fraction f5 = 5; // ERREUR de compilation
    Fraction f5(5);             // OK : appel explicite
    std::cout << "Fraction(5) = "; f5.afficher(); std::cout << "\n";

    // --------------------------------------------------------
    // 4. Classe Matrice — gestion de ressources
    // --------------------------------------------------------
    std::cout << "\n=== Matrice (new[]/delete[]) ===\n";

    {
        Matrice m1(3, 3, 0.0);

        // Remplissage : diagonale = 1 (matrice identité)
        for (int i = 0; i < 3; ++i)
            m1(i, i) = 1.0;
        m1.afficher("Identité 3x3");

        // Constructeur de copie
        Matrice m2 = m1;     // deep copy
        m2(0, 1) = 5.0;      // ne modifie pas m1
        m2.afficher("m2 (modifié)");
        m1.afficher("m1 (inchangé)");

        // Opérateur d'affectation
        Matrice m3(3, 3, 2.0);
        m3.afficher("m3 avant affectation");
        m3 = m1;
        m3.afficher("m3 après affectation");

        // Addition
        Matrice m4(3, 3, 1.0);
        Matrice m5 = m1 + m4;
        m5.afficher("m1 + m4");

        // Auto-affectation (doit être safe)
        m3 = m3;
        m3.afficher("m3 après m3=m3");

        // Exception hors limites
        try {
            double& v = m1(5, 5);
            (void)v;
        } catch (const std::out_of_range& e) {
            std::cout << "Erreur attendue : " << e.what() << "\n";
        }

    } // toutes les matrices sont détruites ici

    std::cout << "--- Fin du bloc Matrice ---\n";

    // --------------------------------------------------------
    // 5. = default et = delete
    // --------------------------------------------------------
    std::cout << "\n=== = default / = delete ===\n";

    // Matrice par défaut (constructeur par défaut)
    Matrice vide;
    std::cout << "Matrice vide : " << vide.lignes() << "x" << vide.cols() << "\n";

    std::cout << "\n--- Fin de main ---\n";
    return 0;
}
