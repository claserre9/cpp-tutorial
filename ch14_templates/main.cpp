// Chapitre 14 : Templates
// Sujets : fonctions templates, classes templates (Stack<T>), spécialisation,
//          templates variadiques (C++17), concepts (C++20) avec requires

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <type_traits>
#include <concepts>
#include <numeric>
#include <sstream>

// ─────────────────────────────────────────────
// 1. Fonctions templates de base
// ─────────────────────────────────────────────

// Le compilateur génère une version pour chaque type utilisé
template<typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// Template avec plusieurs paramètres de type
template<typename T, typename U>
auto additionner(T a, U b) -> decltype(a + b) {
    return a + b;
}

// Template avec paramètre non-type
template<typename T, int N>
T puissance(T base) {
    T resultat = T{1};
    for (int i = 0; i < N; ++i) {
        resultat *= base;
    }
    return resultat;
}

// ─────────────────────────────────────────────
// 2. Spécialisation de fonctions templates
// ─────────────────────────────────────────────

// Spécialisation complète pour const char*
template<>
const char* maximum<const char*>(const char* a, const char* b) {
    return (std::string{a} > std::string{b}) ? a : b;
}

// Spécialisation partielle n'est pas possible pour les fonctions,
// on utilise des surcharges à la place :
template<typename T>
T maximum(T* a, T* b) {
    return (*a > *b) ? *a : *b;
}

// ─────────────────────────────────────────────
// 3. Classe template : Stack<T>
// ─────────────────────────────────────────────

template<typename T, std::size_t CapaciteMax = 100>
class Stack {
    std::vector<T> donnees_;
    std::size_t capaciteMax_;

public:
    explicit Stack(std::size_t cap = CapaciteMax) : capaciteMax_{cap} {
        donnees_.reserve(cap);
    }

    void empiler(const T& valeur) {
        if (donnees_.size() >= capaciteMax_) {
            throw std::overflow_error("Stack pleine");
        }
        donnees_.push_back(valeur);
    }

    void empiler(T&& valeur) {
        if (donnees_.size() >= capaciteMax_) {
            throw std::overflow_error("Stack pleine");
        }
        donnees_.push_back(std::move(valeur));
    }

    T depiler() {
        if (donnees_.empty()) {
            throw std::underflow_error("Stack vide");
        }
        T valeur = std::move(donnees_.back());
        donnees_.pop_back();
        return valeur;
    }

    const T& sommet() const {
        if (donnees_.empty()) throw std::underflow_error("Stack vide");
        return donnees_.back();
    }

    bool estVide() const { return donnees_.empty(); }
    std::size_t taille() const { return donnees_.size(); }

    void afficher() const {
        std::cout << "Stack [";
        for (std::size_t i = 0; i < donnees_.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << donnees_[i];
        }
        std::cout << "] (sommet à droite)\n";
    }
};

// Spécialisation complète de la classe pour bool (stockage optimisé)
template<>
class Stack<bool> {
    std::vector<uint8_t> octets_;   // 8 bool par octet
    std::size_t taille_{0};

public:
    void empiler(bool val) {
        if (taille_ % 8 == 0) octets_.push_back(0);
        if (val) octets_.back() |= static_cast<uint8_t>(1u << (taille_ % 8));
        ++taille_;
    }

    bool depiler() {
        if (taille_ == 0) throw std::underflow_error("Stack<bool> vide");
        --taille_;
        bool val = (octets_[taille_ / 8] >> (taille_ % 8)) & 1u;
        if (taille_ % 8 == 0 && !octets_.empty()) octets_.pop_back();
        return val;
    }

    bool estVide() const { return taille_ == 0; }
    std::size_t taille() const { return taille_; }

    void afficher() const {
        std::cout << "Stack<bool> [";
        for (std::size_t i = 0; i < taille_; ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << ((octets_[i / 8] >> (i % 8)) & 1u ? "true" : "false");
        }
        std::cout << "]\n";
    }
};

// ─────────────────────────────────────────────
// 4. Templates variadiques (C++11/17)
// ─────────────────────────────────────────────

// Cas de base (arrêt de la récursion)
void afficherTout() {
    std::cout << "\n";
}

// Cas récursif : un premier argument + le reste (pack)
template<typename Premier, typename... Reste>
void afficherTout(Premier&& p, Reste&&... reste) {
    std::cout << p;
    if constexpr (sizeof...(reste) > 0) {
        std::cout << ", ";
    }
    afficherTout(std::forward<Reste>(reste)...);
}

// Somme variadique avec fold expression (C++17)
template<typename... Ts>
auto somme(Ts... valeurs) {
    return (... + valeurs);   // fold expression de gauche à droite
}

// Produit avec fold
template<typename... Ts>
auto produit(Ts... valeurs) {
    return (... * valeurs);
}

// Compter le nombre d'arguments
template<typename... Ts>
constexpr std::size_t compterArgs(Ts...) {
    return sizeof...(Ts);
}

// Tuple-like : accéder au N-ième type d'un pack
template<typename T, typename... Ts>
struct Premier {
    using type = T;
};

// ─────────────────────────────────────────────
// 5. Concepts C++20 avec requires
// ─────────────────────────────────────────────

// Concept : un type doit supporter +, -, *, /
template<typename T>
concept Numerique = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
    { a - b } -> std::convertible_to<T>;
    { a * b } -> std::convertible_to<T>;
    { a / b } -> std::convertible_to<T>;
};

// Concept : un type doit être comparable avec <
template<typename T>
concept Comparable = requires(T a, T b) {
    { a < b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a == b } -> std::convertible_to<bool>;
};

// Concept : conteneur STL (a begin, end, size)
template<typename C>
concept Conteneur = requires(C c) {
    { c.begin() } -> std::input_or_output_iterator;
    { c.end() }   -> std::input_or_output_iterator;
    { c.size() }  -> std::convertible_to<std::size_t>;
};

// Fonction contrainte par concept
template<Numerique T>
T moyenne(T a, T b) {
    return (a + b) / T{2};
}

// Syntaxe alternative avec requires clause
template<typename T>
    requires Comparable<T>
T clamp(T valeur, T min, T max) {
    if (valeur < min) return min;
    if (valeur > max) return max;
    return valeur;
}

// Concept composé
template<typename T>
concept NumeriqueEtComparable = Numerique<T> && Comparable<T>;

template<NumeriqueEtComparable T>
T maximum_concept(T a, T b) {
    return (a > b) ? a : b;
}

// Affichage de tout conteneur STL
template<Conteneur C>
void afficherConteneur(const C& c, const std::string& nom = "") {
    if (!nom.empty()) std::cout << nom << " : ";
    std::cout << "[";
    bool premier = true;
    for (const auto& elem : c) {
        if (!premier) std::cout << ", ";
        std::cout << elem;
        premier = false;
    }
    std::cout << "] (" << c.size() << " éléments)\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────

int main() {
    std::cout << "=== Chapitre 14 : Templates ===\n\n";

    // --- Fonctions templates ---
    std::cout << "-- Fonctions templates --\n";
    std::cout << "maximum(3, 7) = " << maximum(3, 7) << "\n";
    std::cout << "maximum(3.14, 2.72) = " << maximum(3.14, 2.72) << "\n";
    std::cout << "maximum<const char*>(\"banane\", \"abricot\") = "
              << maximum<const char*>("banane", "abricot") << "\n";

    std::cout << "additionner(3, 4.5) = " << additionner(3, 4.5) << "\n";
    std::cout << "puissance<int,3>(2) = " << puissance<int, 3>(2) << "\n";
    std::cout << "puissance<double,4>(1.5) = " << puissance<double, 4>(1.5) << "\n";

    // --- Stack<T> ---
    std::cout << "\n-- Stack<int> --\n";
    Stack<int> pileInt;
    pileInt.empiler(10);
    pileInt.empiler(20);
    pileInt.empiler(30);
    pileInt.afficher();
    std::cout << "Dépile : " << pileInt.depiler() << "\n";
    pileInt.afficher();

    std::cout << "\n-- Stack<std::string> --\n";
    Stack<std::string> pileStr;
    pileStr.empiler("bonjour");
    pileStr.empiler("monde");
    pileStr.empiler("C++");
    pileStr.afficher();

    std::cout << "\n-- Stack<bool> (spécialisation) --\n";
    Stack<bool> pileBool;
    pileBool.empiler(true);
    pileBool.empiler(false);
    pileBool.empiler(true);
    pileBool.afficher();

    // --- Templates variadiques ---
    std::cout << "\n-- Templates variadiques --\n";
    std::cout << "afficherTout : ";
    afficherTout(42, "bonjour", 3.14, 'X');

    std::cout << "somme(1,2,3,4,5) = " << somme(1, 2, 3, 4, 5) << "\n";
    std::cout << "produit(1,2,3,4,5) = " << produit(1, 2, 3, 4, 5) << "\n";
    std::cout << "compterArgs(a,b,c) = " << compterArgs('a', 'b', 'c') << "\n";

    // --- Concepts C++20 ---
    std::cout << "\n-- Concepts C++20 --\n";
    std::cout << "moyenne(10, 20) = " << moyenne(10, 20) << "\n";
    std::cout << "moyenne(1.5, 2.5) = " << moyenne(1.5, 2.5) << "\n";

    std::cout << "clamp(15, 0, 10) = " << clamp(15, 0, 10) << "\n";
    std::cout << "clamp(-3, 0, 10) = " << clamp(-3, 0, 10) << "\n";
    std::cout << "clamp(5, 0, 10) = " << clamp(5, 0, 10) << "\n";

    std::cout << "maximum_concept(100, 42) = " << maximum_concept(100, 42) << "\n";

    std::vector<int> v{5, 3, 8, 1, 9, 2};
    afficherConteneur(v, "vecteur");

    std::cout << "\n=== Fin du chapitre 14 ===\n";
    return 0;
}
