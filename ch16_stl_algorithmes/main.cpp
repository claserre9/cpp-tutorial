// Chapitre 16 : Algorithmes STL
// Sujets : sort, find, find_if, count_if, transform, accumulate, for_each,
//          copy, remove_if, partition, next_permutation — avec lambdas

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>   // sort, find, find_if, count_if, transform, for_each,
                       // copy, remove_if, partition, next_permutation
#include <numeric>     // accumulate, iota
#include <iterator>    // back_inserter, ostream_iterator
#include <functional>  // greater<>

// ─────────────────────────────────────────────
// Utilitaire d'affichage
// ─────────────────────────────────────────────
template<typename C>
void afficher(const C& c, const std::string& titre = "") {
    if (!titre.empty()) std::cout << titre << " : ";
    std::cout << "[ ";
    for (const auto& x : c) std::cout << x << " ";
    std::cout << "]\n";
}

// ─────────────────────────────────────────────
// 1. std::sort — tri
// ─────────────────────────────────────────────
void demo_sort() {
    std::cout << "\n── std::sort ──\n";

    std::vector<int> v{5, 3, 8, 1, 9, 2, 7, 4, 6};
    afficher(v, "avant tri");

    // Tri croissant (par défaut)
    std::sort(v.begin(), v.end());
    afficher(v, "tri croissant");

    // Tri décroissant avec comparateur
    std::sort(v.begin(), v.end(), std::greater<int>{});
    afficher(v, "tri décroissant");

    // Tri avec lambda personnalisé : tri par valeur absolue de (x - 5)
    std::sort(v.begin(), v.end(), [](int a, int b) {
        return std::abs(a - 5) < std::abs(b - 5);
    });
    afficher(v, "tri par distance de 5");

    // Tri stable : préserve l'ordre relatif des égaux
    std::vector<std::pair<int,char>> paires{{3,'a'},{1,'b'},{2,'c'},{1,'d'},{2,'e'}};
    std::stable_sort(paires.begin(), paires.end(),
        [](const auto& x, const auto& y){ return x.first < y.first; });
    std::cout << "stable_sort par clé : ";
    for (const auto& [k, v2] : paires) std::cout << "(" << k << "," << v2 << ") ";
    std::cout << "\n";

    // partial_sort : trier seulement les 3 plus petits
    std::vector<int> w{9, 3, 7, 1, 5, 8, 2};
    std::partial_sort(w.begin(), w.begin() + 3, w.end());
    afficher(w, "partial_sort (3 premiers triés)");

    // nth_element : l'élément à la position k est le bon, reste non trié
    std::vector<int> u{5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::nth_element(u.begin(), u.begin() + 4, u.end());
    std::cout << "nth_element(4) : médiane = " << u[4] << "\n";
}

// ─────────────────────────────────────────────
// 2. std::find / find_if — recherche
// ─────────────────────────────────────────────
void demo_find() {
    std::cout << "\n── std::find / find_if ──\n";

    std::vector<int> v{10, 20, 30, 40, 50, 60};

    // find : première occurrence d'une valeur
    auto it = std::find(v.begin(), v.end(), 30);
    if (it != v.end()) {
        std::cout << "Trouvé 30 à l'index "
                  << std::distance(v.begin(), it) << "\n";
    }

    // find_if : premier élément satisfaisant le prédicat
    auto it2 = std::find_if(v.begin(), v.end(),
        [](int x){ return x > 35; });
    if (it2 != v.end()) {
        std::cout << "Premier élément > 35 : " << *it2 << "\n";
    }

    // find_if_not : premier élément ne satisfaisant PAS le prédicat
    auto it3 = std::find_if_not(v.begin(), v.end(),
        [](int x){ return x < 40; });
    std::cout << "Premier élément >= 40 : " << *it3 << "\n";

    // binary_search sur tableau trié : O(log n)
    bool trouve = std::binary_search(v.begin(), v.end(), 40);
    std::cout << "binary_search(40) : " << std::boolalpha << trouve << "\n";

    // lower_bound / upper_bound
    auto lo = std::lower_bound(v.begin(), v.end(), 25);
    auto hi = std::upper_bound(v.begin(), v.end(), 45);
    std::cout << "Éléments dans [25, 45] : ";
    for (auto i = lo; i != hi; ++i) std::cout << *i << " ";
    std::cout << "\n";
}

// ─────────────────────────────────────────────
// 3. std::count_if — comptage
// ─────────────────────────────────────────────
void demo_count_if() {
    std::cout << "\n── std::count_if ──\n";

    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Compter les éléments pairs
    auto nb_pairs = std::count_if(v.begin(), v.end(),
        [](int x){ return x % 2 == 0; });
    std::cout << "Nombres pairs : " << nb_pairs << "\n";

    // Compter les éléments > 5
    auto nb_grands = std::count_if(v.begin(), v.end(),
        [seuil = 5](int x){ return x > seuil; });  // capture avec init
    std::cout << "Éléments > 5 : " << nb_grands << "\n";

    // count : occurrences exactes
    std::vector<int> w{1, 2, 2, 3, 2, 4, 2};
    std::cout << "Occurrences de 2 : " << std::count(w.begin(), w.end(), 2) << "\n";

    // Compter les chaînes de longueur > 4
    std::vector<std::string> mots{"chat", "chien", "rat", "éléphant", "lion"};
    auto nb_longs = std::count_if(mots.begin(), mots.end(),
        [](const std::string& s){ return s.size() > 4; });
    std::cout << "Mots > 4 lettres : " << nb_longs << "\n";
}

// ─────────────────────────────────────────────
// 4. std::transform — transformation
// ─────────────────────────────────────────────
void demo_transform() {
    std::cout << "\n── std::transform ──\n";

    std::vector<int> v{1, 2, 3, 4, 5};

    // Transformation sur place : doubler chaque élément
    std::transform(v.begin(), v.end(), v.begin(),
        [](int x){ return x * 2; });
    afficher(v, "doublés");

    // Transformation vers un nouveau conteneur
    std::vector<int> carres;
    std::transform(v.begin(), v.end(), std::back_inserter(carres),
        [](int x){ return x * x; });
    afficher(carres, "carrés");

    // Transformation binaire : somme élément par élément
    std::vector<int> a{1, 2, 3}, b{10, 20, 30}, sommes;
    std::transform(a.begin(), a.end(), b.begin(), std::back_inserter(sommes),
        [](int x, int y){ return x + y; });
    afficher(sommes, "a+b élément par élément");

    // Transformer des chaînes en majuscules
    std::vector<std::string> mots{"bonjour", "monde", "c++"};
    std::transform(mots.begin(), mots.end(), mots.begin(),
        [](std::string s) {
            std::transform(s.begin(), s.end(), s.begin(), ::toupper);
            return s;
        });
    afficher(mots, "en majuscules");
}

// ─────────────────────────────────────────────
// 5. std::accumulate — réduction / fold
// ─────────────────────────────────────────────
void demo_accumulate() {
    std::cout << "\n── std::accumulate ──\n";

    std::vector<int> v{1, 2, 3, 4, 5};

    // Somme (opération par défaut : +)
    int somme = std::accumulate(v.begin(), v.end(), 0);
    std::cout << "Somme : " << somme << "\n";

    // Produit
    int produit = std::accumulate(v.begin(), v.end(), 1,
        [](int acc, int x){ return acc * x; });
    std::cout << "Produit (factorielle) : " << produit << "\n";

    // Construire une chaîne
    std::vector<std::string> mots{"Hello", "beautiful", "world"};
    std::string phrase = std::accumulate(
        std::next(mots.begin()), mots.end(),
        mots.front(),
        [](const std::string& acc, const std::string& s){
            return acc + " " + s;
        });
    std::cout << "Phrase : " << phrase << "\n";

    // Maximum avec accumulate
    int maxi = std::accumulate(v.begin(), v.end(),
        std::numeric_limits<int>::min(),
        [](int acc, int x){ return std::max(acc, x); });
    std::cout << "Maximum : " << maxi << "\n";

    // Somme pondérée
    std::vector<double> poids{0.1, 0.3, 0.4, 0.15, 0.05};
    std::vector<double> valeurs{10.0, 20.0, 15.0, 30.0, 25.0};
    double sp = std::inner_product(valeurs.begin(), valeurs.end(),
                                   poids.begin(), 0.0);
    std::cout << "Somme pondérée : " << sp << "\n";
}

// ─────────────────────────────────────────────
// 6. std::for_each — appliquer une fonction
// ─────────────────────────────────────────────
void demo_for_each() {
    std::cout << "\n── std::for_each ──\n";

    std::vector<int> v{1, 2, 3, 4, 5};

    // Afficher chaque élément
    std::cout << "Éléments : ";
    std::for_each(v.begin(), v.end(),
        [](int x){ std::cout << x << " "; });
    std::cout << "\n";

    // Accumuler dans une capture par référence
    int somme = 0;
    std::for_each(v.begin(), v.end(),
        [&somme](int x){ somme += x; });
    std::cout << "Somme via for_each : " << somme << "\n";

    // for_each_n (C++17) : appliquer sur n éléments
    std::cout << "3 premiers : ";
    std::for_each_n(v.begin(), 3,
        [](int x){ std::cout << x << " "; });
    std::cout << "\n";
}

// ─────────────────────────────────────────────
// 7. std::copy — copie
// ─────────────────────────────────────────────
void demo_copy() {
    std::cout << "\n── std::copy ──\n";

    std::vector<int> src{1, 2, 3, 4, 5, 6, 7};

    // Copier dans un vecteur destination
    std::vector<int> dst;
    dst.reserve(src.size());
    std::copy(src.begin(), src.end(), std::back_inserter(dst));
    afficher(dst, "copie complète");

    // Copier vers la sortie standard
    std::cout << "copy vers cout : ";
    std::copy(src.begin(), src.end(),
              std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\n";

    // copy_if : copier seulement les impairs
    std::vector<int> impairs;
    std::copy_if(src.begin(), src.end(), std::back_inserter(impairs),
        [](int x){ return x % 2 != 0; });
    afficher(impairs, "copier les impairs");

    // copy_n : copier n éléments
    std::vector<int> premiers3;
    std::copy_n(src.begin(), 3, std::back_inserter(premiers3));
    afficher(premiers3, "copy_n(3)");

    // move : plus efficace pour les objets coûteux à copier
    std::vector<std::string> mots{"alpha", "beta", "gamma"};
    std::vector<std::string> dst2;
    std::move(mots.begin(), mots.end(), std::back_inserter(dst2));
    afficher(dst2, "après move");
    std::cout << "mots[0] après move : '"
              << (mots[0].empty() ? "(vide)" : mots[0]) << "'\n";
}

// ─────────────────────────────────────────────
// 8. std::remove_if — suppression conditionnelle
// ─────────────────────────────────────────────
void demo_remove_if() {
    std::cout << "\n── std::remove_if ──\n";

    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    afficher(v, "avant");

    // Idiome "erase-remove" : remove_if déplace les éléments à garder
    // en début, retourne un itérateur vers la "nouvelle fin"
    auto nouvelleFin = std::remove_if(v.begin(), v.end(),
        [](int x){ return x % 2 == 0; });   // supprimer les pairs

    // Effacer les éléments "morts" en queue
    v.erase(nouvelleFin, v.end());
    afficher(v, "après erase-remove des pairs");

    // En C++20 : std::erase_if (plus concis)
    std::vector<int> w{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::erase_if(w, [](int x){ return x % 3 == 0; });  // supprimer multiples de 3
    afficher(w, "erase_if(multiples de 3)");

    // remove (valeur exacte)
    std::vector<char> lettres{'a','b','c','a','d','a'};
    lettres.erase(std::remove(lettres.begin(), lettres.end(), 'a'),
                  lettres.end());
    afficher(lettres, "retirer tous les 'a'");
}

// ─────────────────────────────────────────────
// 9. std::partition — partitionner
// ─────────────────────────────────────────────
void demo_partition() {
    std::cout << "\n── std::partition ──\n";

    std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    afficher(v, "avant partition");

    // Partition : éléments pairs en premier, impairs en second
    // (ne préserve PAS l'ordre relatif)
    auto pivot = std::partition(v.begin(), v.end(),
        [](int x){ return x % 2 == 0; });

    std::cout << "Pairs : ";
    for (auto it = v.begin(); it != pivot; ++it) std::cout << *it << " ";
    std::cout << "\nImpairs : ";
    for (auto it = pivot; it != v.end(); ++it) std::cout << *it << " ";
    std::cout << "\n";

    // stable_partition : préserve l'ordre relatif
    std::vector<int> w{3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    auto pivot2 = std::stable_partition(w.begin(), w.end(),
        [](int x){ return x < 5; });

    std::cout << "stable_partition (< 5) : ";
    for (auto it = w.begin(); it != pivot2; ++it) std::cout << *it << " ";
    std::cout << "| ";
    for (auto it = pivot2; it != w.end(); ++it) std::cout << *it << " ";
    std::cout << "\n";

    // is_partitioned
    std::cout << "Est partitionné : "
              << std::boolalpha
              << std::is_partitioned(w.begin(), w.end(),
                     [](int x){ return x < 5; }) << "\n";
}

// ─────────────────────────────────────────────
// 10. std::next_permutation — permutations
// ─────────────────────────────────────────────
void demo_next_permutation() {
    std::cout << "\n── std::next_permutation ──\n";

    std::vector<int> v{1, 2, 3};
    std::cout << "Toutes les permutations de {1,2,3} :\n";

    // La séquence doit commencer par la permutation la plus petite
    std::sort(v.begin(), v.end());
    int count = 0;
    do {
        std::cout << "  ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
        ++count;
    } while (std::next_permutation(v.begin(), v.end()));

    std::cout << "Total : " << count << " permutations\n";

    // prev_permutation : sens inverse
    std::vector<int> w{3, 2, 1};
    std::cout << "Quelques permutations inverses de {3,2,1} :\n";
    for (int i = 0; i < 4 && std::prev_permutation(w.begin(), w.end()); ++i) {
        for (int x : w) std::cout << x << " ";
        std::cout << "\n";
    }
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 16 : Algorithmes STL ===\n";
    std::cout << std::boolalpha;

    demo_sort();
    demo_find();
    demo_count_if();
    demo_transform();
    demo_accumulate();
    demo_for_each();
    demo_copy();
    demo_remove_if();
    demo_partition();
    demo_next_permutation();

    std::cout << "\n=== Fin du chapitre 16 ===\n";
    return 0;
}
