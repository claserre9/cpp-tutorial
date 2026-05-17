// Chapitre 15 : Conteneurs STL
// Sujets : vector, list, deque, array, map, unordered_map,
//          set, unordered_set, multimap — insertions, recherches, itération

#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <array>
#include <map>        // contient aussi std::multimap
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <algorithm>
#include <iterator>

// ─────────────────────────────────────────────
// Utilitaire d'affichage générique
// ─────────────────────────────────────────────
template<typename Conteneur>
void afficher(const Conteneur& c, const std::string& titre) {
    std::cout << titre << " : ";
    for (const auto& elem : c) {
        std::cout << elem << " ";
    }
    std::cout << "(taille=" << c.size() << ")\n";
}

// Affichage pour map / multimap (paires clé-valeur)
template<typename Map>
void afficherMap(const Map& m, const std::string& titre) {
    std::cout << titre << " :\n";
    for (const auto& [cle, val] : m) {   // déstructuration C++17
        std::cout << "  " << cle << " -> " << val << "\n";
    }
    std::cout << "  (taille=" << m.size() << ")\n";
}

// ─────────────────────────────────────────────
// 1. std::vector — tableau dynamique
// ─────────────────────────────────────────────
void demo_vector() {
    std::cout << "\n── std::vector ──\n";

    std::vector<int> v;
    v.reserve(10);                        // pré-allouer sans changer la taille

    // Insertions
    for (int i = 1; i <= 5; ++i) v.push_back(i * 10);
    v.insert(v.begin() + 2, 99);         // insertion à l'index 2
    v.emplace_back(60);                  // construction directe en place

    afficher(v, "après insertions");

    // Accès
    std::cout << "v[0]=" << v[0] << ", v.at(1)=" << v.at(1)
              << ", front=" << v.front() << ", back=" << v.back() << "\n";

    // Suppression
    v.erase(v.begin() + 2);             // supprimer l'élément à l'index 2
    afficher(v, "après erase(index 2)");

    v.pop_back();
    afficher(v, "après pop_back");

    // Recherche avec itérateur
    auto it = std::find(v.begin(), v.end(), 30);
    if (it != v.end()) {
        std::cout << "Trouvé 30 à l'index " << std::distance(v.begin(), it) << "\n";
    }

    // Capacité vs taille
    std::cout << "taille=" << v.size() << ", capacité=" << v.capacity() << "\n";
    v.shrink_to_fit();   // libérer la mémoire excédentaire
    std::cout << "après shrink_to_fit : capacité=" << v.capacity() << "\n";
}

// ─────────────────────────────────────────────
// 2. std::list — liste doublement chaînée
// ─────────────────────────────────────────────
void demo_list() {
    std::cout << "\n── std::list ──\n";

    std::list<int> lst{3, 1, 4, 1, 5, 9, 2, 6};

    // Insertions en tête et en queue : O(1)
    lst.push_front(100);
    lst.push_back(200);
    afficher(lst, "après push_front/back");

    // Suppression de toutes les occurrences de 1
    lst.remove(1);
    afficher(lst, "après remove(1)");

    // Tri de la liste
    lst.sort();
    afficher(lst, "après sort");

    // Suppression des doublons (sur liste triée)
    lst.unique();
    afficher(lst, "après unique");

    // Insertion en milieu (itérateur) : O(1) si on a déjà l'itérateur
    auto milieu = std::next(lst.begin(), lst.size() / 2);
    lst.insert(milieu, 999);
    afficher(lst, "après insert au milieu");

    // Fusion de deux listes triées
    std::list<int> autre{0, 50, 150, 250};
    lst.merge(autre);                   // autre est vidé
    afficher(lst, "après merge");
    std::cout << "autre est vide : " << std::boolalpha << autre.empty() << "\n";
}

// ─────────────────────────────────────────────
// 3. std::deque — file à double entrée
// ─────────────────────────────────────────────
void demo_deque() {
    std::cout << "\n── std::deque ──\n";

    std::deque<std::string> dq;

    // Insertions aux deux extrémités : O(1) amorti
    dq.push_back("milieu");
    dq.push_front("début");
    dq.push_back("fin");
    dq.push_front("tout début");

    afficher(dq, "après push_front/back");

    // Accès aléatoire : O(1) comme vector
    std::cout << "dq[1] = " << dq[1] << "\n";

    // Supprimer aux deux extrémités
    dq.pop_front();
    dq.pop_back();
    afficher(dq, "après pop_front/back");
}

// ─────────────────────────────────────────────
// 4. std::array — tableau de taille fixe
// ─────────────────────────────────────────────
void demo_array() {
    std::cout << "\n── std::array ──\n";

    // Taille connue à la compilation
    std::array<int, 5> arr{10, 30, 20, 50, 40};

    afficher(arr, "avant tri");
    std::sort(arr.begin(), arr.end());
    afficher(arr, "après tri");

    // fill : remplir tout le tableau
    std::array<double, 4> zeros;
    zeros.fill(0.0);
    afficher(zeros, "zeros");

    // Accès sécurisé
    try {
        std::cout << "arr.at(10) = " << arr.at(10) << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "Exception : " << e.what() << "\n";
    }

    // Taille connue à la compilation
    constexpr std::size_t N = std::tuple_size<decltype(arr)>::value;
    std::cout << "Taille (constexpr) : " << N << "\n";
}

// ─────────────────────────────────────────────
// 5. std::map — dictionnaire trié
// ─────────────────────────────────────────────
void demo_map() {
    std::cout << "\n── std::map ──\n";

    std::map<std::string, int> scores;

    // Insertions
    scores["Alice"]   = 95;
    scores["Bob"]     = 82;
    scores["Charlie"] = 78;
    scores.insert({"David", 91});
    scores.emplace("Eve", 88);     // plus efficace que insert

    afficherMap(scores, "scores");

    // Recherche : O(log n)
    auto it = scores.find("Bob");
    if (it != scores.end()) {
        std::cout << "Score de Bob : " << it->second << "\n";
    }

    // contains (C++20)
    std::cout << "Alice présente : " << scores.contains("Alice") << "\n";
    std::cout << "Frank présent  : " << scores.contains("Frank") << "\n";

    // Mise à jour
    scores["Bob"] += 5;
    std::cout << "Nouveau score de Bob : " << scores.at("Bob") << "\n";

    // Suppression
    scores.erase("Charlie");
    std::cout << "Après suppression de Charlie : taille=" << scores.size() << "\n";

    // Itération par paire
    std::cout << "Tous les scores ≥ 88 :\n";
    for (const auto& [nom, score] : scores) {
        if (score >= 88) {
            std::cout << "  " << nom << " : " << score << "\n";
        }
    }

    // lower_bound / upper_bound
    auto lb = scores.lower_bound("C");   // premier ≥ "C"
    auto ub = scores.upper_bound("E");   // premier > "E"
    std::cout << "Plage [C, E] :\n";
    for (auto i = lb; i != ub; ++i) {
        std::cout << "  " << i->first << " : " << i->second << "\n";
    }
}

// ─────────────────────────────────────────────
// 6. std::unordered_map — dictionnaire haché
// ─────────────────────────────────────────────
void demo_unordered_map() {
    std::cout << "\n── std::unordered_map ──\n";

    // Recherche/insertion en O(1) moyen (pas de tri)
    std::unordered_map<std::string, int> frequences;

    std::vector<std::string> mots{"chat", "chien", "chat", "oiseau", "chien", "chat"};
    for (const auto& mot : mots) {
        ++frequences[mot];             // crée à 0 si absent, puis incrémente
    }

    std::cout << "Fréquences :\n";
    for (const auto& [mot, freq] : frequences) {
        std::cout << "  " << mot << " : " << freq << "\n";
    }

    // Facteur de charge
    std::cout << "Charge : " << frequences.load_factor()
              << ", buckets : " << frequences.bucket_count() << "\n";

    // Recherche
    if (auto it = frequences.find("chat"); it != frequences.end()) {
        std::cout << "chat apparaît " << it->second << " fois\n";
    }
}

// ─────────────────────────────────────────────
// 7. std::set et std::unordered_set
// ─────────────────────────────────────────────
void demo_set() {
    std::cout << "\n── std::set / unordered_set ──\n";

    // set : éléments uniques, triés, O(log n)
    std::set<int> s{5, 3, 8, 1, 9, 3, 5};  // doublons ignorés
    afficher(s, "set{5,3,8,1,9,3,5}");      // affiché trié

    s.insert(7);
    s.insert(3);                            // ignoré (doublon)
    afficher(s, "après insert(7) et insert(3)");

    auto [iter, insere] = s.insert(42);
    std::cout << "insert(42) : inséré=" << std::boolalpha << insere << "\n";

    // contains C++20
    std::cout << "s contient 8 : " << s.contains(8) << "\n";

    // Plage avec lower/upper_bound
    auto lo = s.lower_bound(4);
    auto hi = s.upper_bound(8);
    std::cout << "Éléments entre 4 et 8 : ";
    for (auto it = lo; it != hi; ++it) std::cout << *it << " ";
    std::cout << "\n";

    // unordered_set : O(1) moyen, non trié
    std::unordered_set<std::string> langages{"C++", "Python", "Rust", "Go", "C++"};
    afficher(langages, "unordered_set de langages");
    std::cout << "Contient 'Rust' : " << langages.contains("Rust") << "\n";
    langages.erase("Go");
    afficher(langages, "après erase('Go')");
}

// ─────────────────────────────────────────────
// 8. std::multimap — dictionnaire avec doublons
// ─────────────────────────────────────────────
void demo_multimap() {
    std::cout << "\n── std::multimap ──\n";

    // Plusieurs valeurs par clé
    std::multimap<std::string, std::string> annuaire;
    annuaire.insert({"Alice", "alice@work.com"});
    annuaire.insert({"Alice", "alice@home.com"});
    annuaire.insert({"Bob",   "bob@work.com"});
    annuaire.insert({"Bob",   "bob@gmail.com"});
    annuaire.insert({"Eve",   "eve@example.com"});

    afficherMap(annuaire, "annuaire");

    // Trouver toutes les entrées d'Alice
    auto range = annuaire.equal_range("Alice");
    std::cout << "Emails d'Alice :\n";
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << "  " << it->second << "\n";
    }

    std::cout << "Nombre d'entrées pour Bob : " << annuaire.count("Bob") << "\n";

    // Supprimer toutes les entrées d'Alice
    annuaire.erase("Alice");
    std::cout << "Après suppression d'Alice : taille=" << annuaire.size() << "\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 15 : Conteneurs STL ===\n";
    std::cout << std::boolalpha;   // afficher true/false au lieu de 1/0

    demo_vector();
    demo_list();
    demo_deque();
    demo_array();
    demo_map();
    demo_unordered_map();
    demo_set();
    demo_multimap();

    std::cout << "\n=== Fin du chapitre 15 ===\n";
    return 0;
}
