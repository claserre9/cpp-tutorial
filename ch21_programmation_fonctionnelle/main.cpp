// Chapitre 21 : Programmation Fonctionnelle en C++
// Sujets : std::transform + lambdas, std::accumulate comme fold,
//          currying via lambda retournant lambda,
//          pipeline avec ranges::views (C++20) ou simulation

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>    // transform, sort, copy_if
#include <numeric>      // accumulate, iota
#include <functional>   // std::function
#include <iterator>     // back_inserter
#include <optional>     // std::optional
#include <map>          // std::map (utilisé dans la mémoïsation)
#include <ranges>       // C++20 ranges (views::filter, views::transform, etc.)
#include <sstream>

// ─────────────────────────────────────────────
// Utilitaire
// ─────────────────────────────────────────────
template<typename C>
void afficher(const C& c, const std::string& titre = "") {
    if (!titre.empty()) std::cout << titre << " : ";
    std::cout << "[ ";
    for (const auto& x : c) std::cout << x << " ";
    std::cout << "]\n";
}

// ─────────────────────────────────────────────
// 1. std::transform comme map fonctionnel
// ─────────────────────────────────────────────

void demo_transform_fp() {
    std::cout << "\n── transform (map fonctionnel) ──\n";

    std::vector<int> nombres{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Appliquer f(x) = x²
    std::vector<int> carres;
    std::transform(nombres.begin(), nombres.end(),
                   std::back_inserter(carres),
                   [](int x) { return x * x; });
    afficher(carres, "carrés");

    // Appliquer f(x) = 2x + 1
    std::vector<int> lineaire;
    std::transform(nombres.begin(), nombres.end(),
                   std::back_inserter(lineaire),
                   [](int x) { return 2 * x + 1; });
    afficher(lineaire, "2x+1");

    // Transformer des chaînes
    std::vector<std::string> mots{"bonjour", "monde", "c++", "est", "puissant"};
    std::vector<int> longueurs;
    std::transform(mots.begin(), mots.end(),
                   std::back_inserter(longueurs),
                   [](const std::string& s) { return static_cast<int>(s.size()); });
    afficher(longueurs, "longueurs des mots");

    // Zip : combiner deux collections élément par élément
    std::vector<int> a{1, 2, 3, 4, 5};
    std::vector<int> b{10, 20, 30, 40, 50};
    std::vector<int> sommes;
    std::transform(a.begin(), a.end(), b.begin(),
                   std::back_inserter(sommes),
                   [](int x, int y) { return x + y; });
    afficher(sommes, "zip somme");
}

// ─────────────────────────────────────────────
// 2. std::accumulate comme fold (réduction)
// ─────────────────────────────────────────────

void demo_accumulate_fold() {
    std::cout << "\n── accumulate (fold) ──\n";

    std::vector<int> v{1, 2, 3, 4, 5};

    // fold left : (((1 + 2) + 3) + 4) + 5
    int somme = std::accumulate(v.begin(), v.end(), 0,
        [](int acc, int x) { return acc + x; });
    std::cout << "fold_left (+) = " << somme << "\n";

    // fold left : produit
    int produit = std::accumulate(v.begin(), v.end(), 1,
        [](int acc, int x) { return acc * x; });
    std::cout << "fold_left (*) = " << produit << "\n";

    // Construire une chaîne (fold sur strings)
    std::vector<std::string> mots{"La", "programmation", "fonctionnelle", "en", "C++"};
    std::string phrase = std::accumulate(
        std::next(mots.begin()), mots.end(),
        mots.front(),
        [](const std::string& acc, const std::string& s) {
            return acc + " " + s;
        });
    std::cout << "fold string : " << phrase << "\n";

    // Maximum via fold
    auto maxi = std::accumulate(v.begin(), v.end(),
        std::numeric_limits<int>::min(),
        [](int acc, int x) { return std::max(acc, x); });
    std::cout << "fold max = " << maxi << "\n";

    // Histogramme : compter les fréquences
    std::vector<int> data{1, 2, 2, 3, 3, 3, 4, 4, 4, 4};
    auto frequences = std::accumulate(data.begin(), data.end(),
        std::vector<int>(5, 0),
        [](std::vector<int> histo, int x) {
            if (x >= 0 && x < static_cast<int>(histo.size())) ++histo[x];
            return histo;
        });
    std::cout << "Fréquences [0..4] : ";
    for (int i = 0; i < static_cast<int>(frequences.size()); ++i) {
        std::cout << i << ":" << frequences[i] << " ";
    }
    std::cout << "\n";

    // inner_product : produit scalaire
    std::vector<double> u{1.0, 2.0, 3.0};
    std::vector<double> w{4.0, 5.0, 6.0};
    double dot = std::inner_product(u.begin(), u.end(), w.begin(), 0.0);
    std::cout << "Produit scalaire = " << dot << "\n";  // 1*4 + 2*5 + 3*6 = 32
}

// ─────────────────────────────────────────────
// 3. Currying — lambda retournant lambda
// ─────────────────────────────────────────────

void demo_currying() {
    std::cout << "\n── Currying (lambda retournant lambda) ──\n";

    // Fonction curryfiée : ajouter(a)(b) au lieu de ajouter(a, b)
    auto ajouter = [](int a) {
        return [a](int b) {
            return a + b;
        };
    };
    std::cout << "ajouter(3)(4) = " << ajouter(3)(4) << "\n";

    // Application partielle : fixer le premier argument
    auto ajouter10 = ajouter(10);   // fonction partielle : ajouter 10 à quelque chose
    std::cout << "ajouter10(5)  = " << ajouter10(5) << "\n";
    std::cout << "ajouter10(20) = " << ajouter10(20) << "\n";

    // Utiliser l'application partielle avec transform
    std::vector<int> v{1, 2, 3, 4, 5};
    std::vector<int> result;
    std::transform(v.begin(), v.end(), std::back_inserter(result), ajouter10);
    afficher(result, "ajouter10 à chaque élément");

    // Curryfier une fonction à deux arguments
    auto multiplier = [](int a) {
        return [a](int b) { return a * b; };
    };
    auto fois3 = multiplier(3);
    auto fois7 = multiplier(7);
    std::cout << "fois3(9) = " << fois3(9) << "\n";
    std::cout << "fois7(6) = " << fois7(6) << "\n";

    // Curryfier à trois arguments
    auto entre = [](int min) {
        return [min](int max) {
            return [min, max](int val) {
                return val >= min && val <= max;
            };
        };
    };
    auto entre1et10 = entre(1)(10);
    std::vector<int> nums{-2, 0, 1, 5, 10, 11, 20};
    std::cout << "Éléments entre 1 et 10 : ";
    for (int x : nums) {
        if (entre1et10(x)) std::cout << x << " ";
    }
    std::cout << "\n";

    // Mémoïsation simple (cache des résultats)
    auto memoize = [](auto f) {
        std::map<int, int> cache;
        return [f, cache](int x) mutable -> int {
            if (auto it = cache.find(x); it != cache.end()) {
                return it->second;
            }
            auto result = f(x);
            cache[x] = result;
            return result;
        };
    };

    auto fib_lent = [](int n) -> int {
        // Version naive O(2^n) — pour illustrer la mémoïsation
        int a = 0, b = 1;
        for (int i = 0; i < n; ++i) { int tmp = a + b; a = b; b = tmp; }
        return a;
    };

    auto fib = memoize(fib_lent);
    std::cout << "Fibonacci mémoïsé : ";
    for (int i = 0; i <= 10; ++i) std::cout << fib(i) << " ";
    std::cout << "\n";
}

// ─────────────────────────────────────────────
// 4. Pipeline avec std::ranges::views (C++20)
// ─────────────────────────────────────────────

void demo_ranges_pipeline() {
    std::cout << "\n── Pipeline avec std::ranges (C++20) ──\n";

    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Pipeline : filtrer les pairs, doubler, prendre les 3 premiers
    // Les vues sont paresseuses (lazy) : rien n'est calculé tant qu'on n'itère pas
    auto pipeline = v
        | std::views::filter([](int x) { return x % 2 == 0; })   // garder les pairs
        | std::views::transform([](int x) { return x * 2; })      // doubler
        | std::views::take(3);                                     // 3 premiers

    std::cout << "Pairs doublés (3 premiers) : ";
    for (int x : pipeline) std::cout << x << " ";
    std::cout << "\n";

    // iota_view : séquence infinie (lazy) 0, 1, 2, ...
    auto pairs_infinis = std::views::iota(1)
        | std::views::filter([](int x) { return x % 2 == 0; })
        | std::views::take(5);

    std::cout << "5 premiers pairs (iota) : ";
    for (int x : pairs_infinis) std::cout << x << " ";
    std::cout << "\n";

    // reverse_view
    auto inverse = v | std::views::reverse | std::views::take(4);
    std::cout << "4 derniers éléments inversés : ";
    for (int x : inverse) std::cout << x << " ";
    std::cout << "\n";

    // transform view sur des chaînes
    std::vector<std::string> mots{"bonjour", "monde", "c++"};
    auto longueurs = mots | std::views::transform([](const std::string& s) {
        return s.size();
    });
    std::cout << "Longueurs (view) : ";
    for (auto l : longueurs) std::cout << l << " ";
    std::cout << "\n";

    // drop + take : fenêtre glissante
    auto milieu = v | std::views::drop(3) | std::views::take(4);
    std::cout << "Fenêtre [3..6] : ";
    for (int x : milieu) std::cout << x << " ";
    std::cout << "\n";

    // Collecter dans un vecteur (C++23 : views::to — C++20 : range constructor)
    auto vue_carres = v | std::views::transform([](int x){ return x * x; });
    std::vector<int> carres(vue_carres.begin(), vue_carres.end());
    afficher(carres, "carrés via range ctor");
}

// ─────────────────────────────────────────────
// 5. Simulation d'un pipeline sans ranges
// ─────────────────────────────────────────────

// Implémentation simplifiée de map/filter/take pour illustrer le concept
template<typename T>
struct Pipeline {
    std::vector<T> donnees_;

    explicit Pipeline(std::vector<T> d) : donnees_{std::move(d)} {}

    template<typename F>
    Pipeline<std::invoke_result_t<F, T>> map(F f) const {
        std::vector<std::invoke_result_t<F, T>> result;
        std::transform(donnees_.begin(), donnees_.end(),
                       std::back_inserter(result), f);
        return Pipeline<std::invoke_result_t<F, T>>{std::move(result)};
    }

    template<typename Pred>
    Pipeline<T> filter(Pred pred) const {
        std::vector<T> result;
        std::copy_if(donnees_.begin(), donnees_.end(),
                     std::back_inserter(result), pred);
        return Pipeline<T>{std::move(result)};
    }

    Pipeline<T> take(std::size_t n) const {
        auto fin = donnees_.begin() + std::min(n, donnees_.size());
        return Pipeline<T>{{donnees_.begin(), fin}};
    }

    T reduce(T init, std::function<T(T,T)> f) const {
        return std::accumulate(donnees_.begin(), donnees_.end(), init, f);
    }

    void afficher(const std::string& titre = "") const {
        if (!titre.empty()) std::cout << titre << " : ";
        std::cout << "[ ";
        for (const auto& x : donnees_) std::cout << x << " ";
        std::cout << "]\n";
    }
};

template<typename T>
Pipeline<T> depuis(std::vector<T> v) { return Pipeline<T>{std::move(v)}; }

void demo_pipeline_simule() {
    std::cout << "\n── Pipeline simulé sans ranges ──\n";

    std::vector<int> v;
    v.resize(10);
    std::iota(v.begin(), v.end(), 1);   // {1, 2, ..., 10}

    depuis(v)
        .filter([](int x) { return x % 2 != 0; })   // impairs
        .map([](int x) { return x * x; })             // carré
        .take(3)                                       // 3 premiers
        .afficher("impairs² (3 premiers)");

    int somme = depuis(v)
        .filter([](int x) { return x > 5; })
        .reduce(0, [](int acc, int x) { return acc + x; });
    std::cout << "Somme des éléments > 5 : " << somme << "\n";
}

// ─────────────────────────────────────────────
// 6. Fonctions pures et immutabilité
// ─────────────────────────────────────────────

// Fonction pure : même entrée → même sortie, pas d'effets de bord
constexpr int factorielle(int n) {
    return (n <= 1) ? 1 : n * factorielle(n - 1);
}

constexpr double hypotenuse(double a, double b) {
    return std::sqrt(a * a + b * b);
}

void demo_fonctions_pures() {
    std::cout << "\n── Fonctions pures et constexpr ──\n";

    // Calculé à la compilation si les arguments sont constexpr
    constexpr int f5 = factorielle(5);
    std::cout << "5! = " << f5 << "\n";

    // Séquence de Fibonacci constexpr
    auto fibonacci = [](int n) -> long long {
        long long a = 0, b = 1;
        for (int i = 0; i < n; ++i) {
            long long tmp = a + b;
            a = b; b = tmp;
        }
        return a;
    };

    std::cout << "Fibonacci(0..9) : ";
    for (int i = 0; i < 10; ++i) std::cout << fibonacci(i) << " ";
    std::cout << "\n";

    // Transformer avec des fonctions pures
    std::vector<int> v{1, 2, 3, 4, 5};
    std::vector<long long> fibs;
    std::transform(v.begin(), v.end(), std::back_inserter(fibs), fibonacci);
    afficher(fibs, "fib de chaque élément");
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 21 : Programmation Fonctionnelle ===\n";

    demo_transform_fp();
    demo_accumulate_fold();
    demo_currying();
    demo_ranges_pipeline();
    demo_pipeline_simule();
    demo_fonctions_pures();

    std::cout << "\n=== Fin du chapitre 21 ===\n";
    return 0;
}
