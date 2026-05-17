// Chapitre 20 : Lambdas et Foncteurs
// Sujets : syntaxe lambda, captures (=, &, par valeur, par ref, this),
//          lambdas génériques (C++14), std::function, foncteurs (operator()),
//          fonctions d'ordre supérieur

#include <iostream>
#include <functional>  // std::function
#include <vector>
#include <algorithm>   // sort, find_if, transform, for_each
#include <numeric>     // accumulate
#include <string>
#include <memory>

// ─────────────────────────────────────────────
// 1. Syntaxe de base des lambdas
// ─────────────────────────────────────────────

void demo_syntaxe_lambda() {
    std::cout << "\n── Syntaxe de base des lambdas ──\n";

    // Lambda minimale : aucune capture, aucun paramètre
    auto direBonjour = []() { std::cout << "Bonjour !\n"; };
    direBonjour();

    // Lambda avec paramètres et retour déduit
    auto additionner = [](int a, int b) { return a + b; };
    std::cout << "3 + 4 = " << additionner(3, 4) << "\n";

    // Lambda avec type de retour explicite
    auto diviser = [](double a, double b) -> double {
        if (b == 0.0) return 0.0;
        return a / b;
    };
    std::cout << "10.0 / 3.0 = " << diviser(10.0, 3.0) << "\n";

    // Lambda assignée à auto (type unique, non-nomable)
    auto carre = [](int x) { return x * x; };
    std::cout << "carre(7) = " << carre(7) << "\n";

    // Lambda appelée immédiatement (IIFE : Immediately Invoked Function Expression)
    int resultat = [](int x, int y) { return x * y; }(6, 7);
    std::cout << "IIFE 6*7 = " << resultat << "\n";

    // Lambda mutable : peut modifier ses copies de captures
    int compteur = 0;
    auto incrementer = [compteur]() mutable {
        ++compteur;   // modifie la COPIE locale
        return compteur;
    };
    std::cout << "incrementer() : " << incrementer() << "\n";
    std::cout << "incrementer() : " << incrementer() << "\n";
    std::cout << "compteur original inchangé : " << compteur << "\n";
}

// ─────────────────────────────────────────────
// 2. Captures
// ─────────────────────────────────────────────

void demo_captures() {
    std::cout << "\n── Captures ──\n";

    int a = 10, b = 20;
    std::string nom = "Monde";

    // Capture par valeur (=) : copie de toutes les variables locales utilisées
    auto parValeur = [=]() {
        std::cout << "Capture par valeur : a=" << a << ", b=" << b
                  << ", nom=" << nom << "\n";
        // a, b, nom sont des copies → l'original ne change pas
    };
    a = 99; b = 100;
    parValeur();   // affiche 10, 20, "Monde" (valeurs au moment de la capture)

    // Capture par référence (&) : référence aux variables locales
    a = 10; b = 20;
    auto parRef = [&]() {
        std::cout << "Capture par ref : a=" << a << ", b=" << b << "\n";
        a += 5;   // modifie la VARIABLE ORIGINALE
    };
    parRef();
    std::cout << "a après lambda [&] : " << a << "\n";   // a = 15

    // Capture sélective
    int x = 1, y = 2, z = 3;
    auto selectif = [x, &y]() {   // x par valeur, y par référence
        // z n'est pas accessible
        std::cout << "x=" << x << ", y=" << y << "\n";
        y *= 10;
    };
    selectif();
    std::cout << "y après lambda sélective : " << y << "\n";

    // Capture avec initialisation (C++14)
    auto initCapture = [valeur = a * 2, msg = std::string("salut")]() {
        std::cout << "Init capture : valeur=" << valeur << ", msg=" << msg << "\n";
    };
    initCapture();

    // Déplacer dans la capture (C++14) — utile pour les types non-copiables
    auto uptr = std::make_unique<int>(42);
    auto captureMove = [p = std::move(uptr)]() {
        std::cout << "Move capture : *p=" << *p << "\n";
    };
    captureMove();
    std::cout << "uptr après move capture : " << (uptr ? "valide" : "null") << "\n";
}

// ─────────────────────────────────────────────
// 3. Capture de this
// ─────────────────────────────────────────────

class Compteur {
    int valeur_{0};
    std::string nom_;
public:
    Compteur(std::string nom, int init = 0)
        : valeur_{init}, nom_{std::move(nom)} {}

    // Lambda capturant this : accès aux membres de la classe
    std::function<void()> creerIncrementeur(int pas) {
        return [this, pas]() {    // this : accès aux membres
            valeur_ += pas;
            std::cout << "  " << nom_ << " = " << valeur_ << "\n";
        };
    }

    // C++17 : [*this] capture une COPIE de l'objet (pas un pointeur)
    std::function<int()> valeurActuelle() const {
        return [valeur = valeur_]() { return valeur; };  // capture par init
    }

    int valeur() const { return valeur_; }
};

void demo_capture_this() {
    std::cout << "\n── Capture de this ──\n";

    Compteur c{"MonCompteur", 0};
    auto incr = c.creerIncrementeur(5);
    incr();   // 5
    incr();   // 10
    incr();   // 15
    std::cout << "Valeur finale : " << c.valeur() << "\n";
}

// ─────────────────────────────────────────────
// 4. Lambdas génériques (C++14) avec auto
// ─────────────────────────────────────────────

void demo_lambdas_generiques() {
    std::cout << "\n── Lambdas génériques (C++14) ──\n";

    // auto dans les paramètres → le compilateur déduit le type (comme un template)
    auto afficher = [](const auto& val) {
        std::cout << "  " << val << "\n";
    };
    afficher(42);
    afficher(3.14);
    afficher("bonjour");

    // Lambda générique pour le maximum
    auto max_val = [](const auto& a, const auto& b) {
        return (a > b) ? a : b;
    };
    std::cout << "max(3, 7) = " << max_val(3, 7) << "\n";
    std::cout << "max(2.5, 1.8) = " << max_val(2.5, 1.8) << "\n";
    std::cout << "max(\"abc\", \"xyz\") = " << max_val(std::string{"abc"}, std::string{"xyz"}) << "\n";

    // Lambda générique avec forward perfect forwarding (C++14)
    auto appeler = [](auto&& f, auto&&... args)
        -> decltype(auto)
    {
        return std::forward<decltype(f)>(f)(
            std::forward<decltype(args)>(args)...);
    };
    std::cout << "appeler(max_val, 10, 20) = " << appeler(max_val, 10, 20) << "\n";

    // Utilisation avec les algorithmes
    std::vector<int> v{5, 3, 8, 1, 9, 2};
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b){
        return a < b;
    });
    std::cout << "Après tri : ";
    for (auto x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ─────────────────────────────────────────────
// 5. std::function — stocker n'importe quel callable
// ─────────────────────────────────────────────

// Fonction ordinaire
int doubler(int x) { return x * 2; }

// Compatibilité avec std::function
void appliquer(std::function<int(int)> f, int val) {
    std::cout << "  f(" << val << ") = " << f(val) << "\n";
}

void demo_std_function() {
    std::cout << "\n── std::function ──\n";

    // Stocker une fonction ordinaire
    std::function<int(int)> f1 = doubler;
    std::cout << "f1(5) = " << f1(5) << "\n";

    // Stocker une lambda
    std::function<int(int)> f2 = [](int x) { return x * x; };
    std::cout << "f2(4) = " << f2(4) << "\n";

    // Stocker un foncteur (voir section 6)
    // std::function<int(int)> f3 = MonFoncteur{};

    // Vérifier si une std::function est valide
    std::function<void()> fVide;
    std::cout << "fVide est vide : " << std::boolalpha << !fVide << "\n";
    if (fVide) { fVide(); } else { std::cout << "fVide ne peut pas être appelée\n"; }

    // Passer différents callables à la même fonction
    appliquer(doubler, 7);
    appliquer([](int x){ return x + 100; }, 7);
    appliquer(f2, 7);

    // Table de dispatch : std::function dans une map
    std::cout << "\n  Table de dispatch :\n";
    std::vector<std::pair<std::string, std::function<int(int)>>> ops = {
        {"doubler",   [](int x){ return x * 2; }},
        {"tripler",   [](int x){ return x * 3; }},
        {"carré",    [](int x){ return x * x; }},
        {"négatif",  [](int x){ return -x; }},
    };
    for (const auto& [nom, op] : ops) {
        std::cout << "  " << nom << "(5) = " << op(5) << "\n";
    }

    // Coût de std::function : peut utiliser de l'allocation dynamique
    // (type erasure a un coût si le callable ne tient pas dans le buffer interne)
    // Pour les performances critiques, préférer les templates ou auto.
}

// ─────────────────────────────────────────────
// 6. Foncteurs — objets avec operator()
// ─────────────────────────────────────────────

// Foncteur simple : comparateur personnalisé
struct ComparateurParLongueur {
    bool operator()(const std::string& a, const std::string& b) const {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;   // à longueur égale, ordre alphabétique
    }
};

// Foncteur avec état
struct MultiplieurParN {
    int n;
    explicit MultiplieurParN(int n) : n{n} {}
    int operator()(int x) const { return x * n; }
};

// Foncteur générique : prédicats
template<typename T>
struct EstSuperieurA {
    T seuil;
    explicit EstSuperieurA(T s) : seuil{s} {}
    bool operator()(const T& val) const { return val > seuil; }
};

void demo_foncteurs() {
    std::cout << "\n── Foncteurs ──\n";

    // Tri avec foncteur personnalisé
    std::vector<std::string> mots{"chat", "éléphant", "rat", "rhinocéros", "lion"};
    std::sort(mots.begin(), mots.end(), ComparateurParLongueur{});
    std::cout << "Trié par longueur : ";
    for (const auto& m : mots) std::cout << "'" << m << "' ";
    std::cout << "\n";

    // Foncteur avec état : multiplier par 3
    MultiplieurParN fois3{3};
    std::vector<int> v{1, 2, 3, 4, 5};
    std::vector<int> result;
    std::transform(v.begin(), v.end(), std::back_inserter(result), fois3);
    std::cout << "fois3 : ";
    for (int x : result) std::cout << x << " ";
    std::cout << "\n";

    // Changer l'état sans recréer le foncteur
    MultiplieurParN fois7{7};
    std::cout << "fois7(6) = " << fois7(6) << "\n";

    // Prédicat générique
    EstSuperieurA<int> plusDe5{5};
    auto it = std::find_if(v.begin(), v.end(), plusDe5);
    if (it != v.end()) {
        std::cout << "Premier > 5 : " << *it << "\n";
    }

    // count_if avec foncteur
    auto nb = std::count_if(v.begin(), v.end(), EstSuperieurA<int>{3});
    std::cout << "Éléments > 3 : " << nb << "\n";
}

// ─────────────────────────────────────────────
// 7. Fonctions d'ordre supérieur
// ─────────────────────────────────────────────

// map : applique une fonction à chaque élément
template<typename T, typename F>
std::vector<T> map_vec(const std::vector<T>& v, F f) {
    std::vector<T> result;
    result.reserve(v.size());
    std::transform(v.begin(), v.end(), std::back_inserter(result), f);
    return result;
}

// filter : garde les éléments satisfaisant le prédicat
template<typename T, typename F>
std::vector<T> filter_vec(const std::vector<T>& v, F pred) {
    std::vector<T> result;
    std::copy_if(v.begin(), v.end(), std::back_inserter(result), pred);
    return result;
}

// reduce : plie la collection en une valeur
template<typename T, typename F>
T reduce_vec(const std::vector<T>& v, T init, F f) {
    return std::accumulate(v.begin(), v.end(), init, f);
}

// compose : compose deux fonctions f(g(x))
template<typename F, typename G>
auto composer(F f, G g) {
    return [f, g](auto x) { return f(g(x)); };
}

void demo_higher_order() {
    std::cout << "\n── Fonctions d'ordre supérieur ──\n";

    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // map : doubler tous les éléments
    auto doubles = map_vec(v, [](int x){ return x * 2; });
    std::cout << "map (doubler) : ";
    for (int x : doubles) std::cout << x << " ";
    std::cout << "\n";

    // filter : garder les pairs
    auto pairs = filter_vec(v, [](int x){ return x % 2 == 0; });
    std::cout << "filter (pairs) : ";
    for (int x : pairs) std::cout << x << " ";
    std::cout << "\n";

    // reduce : somme
    int somme = reduce_vec(v, 0, [](int acc, int x){ return acc + x; });
    std::cout << "reduce (somme) : " << somme << "\n";

    // Composition de fonctions
    auto doubler_f = [](int x){ return x * 2; };
    auto ajouter1  = [](int x){ return x + 1; };
    auto doublePuis1 = composer(ajouter1, doubler_f);  // ajouter1(doubler(x))
    std::cout << "doublePuis1(5) = " << doublePuis1(5) << "\n";   // (5*2)+1 = 11

    // Chaîner map + filter + reduce
    auto resultat = reduce_vec(
        filter_vec(
            map_vec(v, [](int x){ return x * x; }),   // [1, 4, 9, 16, 25, ...]
            [](int x){ return x > 10; }                // [16, 25, 36, 49, 64, 81, 100]
        ),
        0,
        [](int acc, int x){ return acc + x; }          // somme
    );
    std::cout << "Somme des carrés > 10 : " << resultat << "\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 20 : Lambdas et Foncteurs ===\n";
    std::cout << std::boolalpha;

    demo_syntaxe_lambda();
    demo_captures();
    demo_capture_this();
    demo_lambdas_generiques();
    demo_std_function();
    demo_foncteurs();
    demo_higher_order();

    std::cout << "\n=== Fin du chapitre 20 ===\n";
    return 0;
}
