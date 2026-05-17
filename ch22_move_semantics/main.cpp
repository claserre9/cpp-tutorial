// Chapitre 22 : Sémantique de déplacement (Move Semantics)
// Sujets : lvalue/rvalue, std::move, références rvalue (&&),
//          constructeur de déplacement, affectation par déplacement,
//          perfect forwarding (std::forward), emplace_back vs push_back

#include <iostream>
#include <string>
#include <vector>
#include <utility>    // std::move, std::forward
#include <memory>     // std::make_unique
#include <chrono>     // mesure de temps

// ─────────────────────────────────────────────
// 1. lvalues et rvalues
// ─────────────────────────────────────────────

void demo_lvalue_rvalue() {
    std::cout << "\n── lvalues et rvalues ──\n";

    int x = 42;        // x est une lvalue (a un nom, adressable)
    int y = x + 1;     // (x + 1) est une rvalue (temporaire, sans nom)
    // int& ref_bad = x + 1;   // ERREUR : référence lvalue sur rvalue
    const int& cref = x + 1;  // OK : référence const peut lier une rvalue
    int&&  rref = x + 1;       // Référence rvalue : lie une rvalue

    std::cout << "x=" << x << ", y=" << y << ", cref=" << cref
              << ", rref=" << rref << "\n";

    // std::move : caste une lvalue en rvalue (permet le déplacement)
    std::string s = "Bonjour";
    std::string t = std::move(s);   // s est déplacé dans t
    std::cout << "Après move : s='" << s << "' (vidé), t='" << t << "'\n";

    // Après un move, s est dans un état "valide mais non-spécifié"
    // On peut lui réaffecter une valeur
    s = "Nouveau contenu";
    std::cout << "s après réaffectation : '" << s << "'\n";

    // Les temporaires sont des rvalues
    // std::string("bonjour") est une rvalue temporaire
    std::string u = std::string("Temporaire");  // move construction possible
    std::cout << "u = '" << u << "'\n";
}

// ─────────────────────────────────────────────
// 2. Classe avec sémantique de déplacement
// ─────────────────────────────────────────────

class Tampon {
    std::string  nom_;
    int*         data_;
    std::size_t  taille_;
    static int   nb_copies_;
    static int   nb_moves_;

public:
    // Constructeur
    explicit Tampon(std::string nom, std::size_t n)
        : nom_{std::move(nom)}, data_{new int[n]{}}, taille_{n}
    {
        std::cout << "  [Tampon] Construction : '" << nom_ << "' (n=" << n << ")\n";
        for (std::size_t i = 0; i < n; ++i) data_[i] = static_cast<int>(i * 10);
    }

    // Destructeur
    ~Tampon() {
        std::cout << "  [Tampon] Destruction : '" << nom_ << "'\n";
        delete[] data_;
    }

    // Constructeur de copie (LENT : alloue et copie)
    Tampon(const Tampon& autre)
        : nom_{autre.nom_ + "_copie"},
          data_{new int[autre.taille_]},
          taille_{autre.taille_}
    {
        std::memcpy(data_, autre.data_, taille_ * sizeof(int));
        ++nb_copies_;
        std::cout << "  [Tampon] COPIE (lente) : '" << nom_ << "'\n";
    }

    // Affectation par copie
    Tampon& operator=(const Tampon& autre) {
        if (this == &autre) return *this;
        delete[] data_;
        data_   = new int[autre.taille_];
        taille_ = autre.taille_;
        nom_    = autre.nom_ + "_copie";
        std::memcpy(data_, autre.data_, taille_ * sizeof(int));
        ++nb_copies_;
        std::cout << "  [Tampon] Affectation par copie : '" << nom_ << "'\n";
        return *this;
    }

    // Constructeur de déplacement (RAPIDE : vole les ressources)
    Tampon(Tampon&& autre) noexcept
        : nom_{std::move(autre.nom_)},
          data_{std::exchange(autre.data_, nullptr)},
          taille_{std::exchange(autre.taille_, 0)}
    {
        ++nb_moves_;
        std::cout << "  [Tampon] MOVE (rapide) : '" << nom_ << "'\n";
    }

    // Affectation par déplacement
    Tampon& operator=(Tampon&& autre) noexcept {
        if (this == &autre) return *this;
        delete[] data_;
        nom_   = std::move(autre.nom_);
        data_  = std::exchange(autre.data_, nullptr);
        taille_= std::exchange(autre.taille_, 0);
        ++nb_moves_;
        std::cout << "  [Tampon] Affectation move : '" << nom_ << "'\n";
        return *this;
    }

    const std::string& nom()    const { return nom_; }
    std::size_t        taille() const { return taille_; }
    bool               valide() const { return data_ != nullptr; }

    static void afficherStats() {
        std::cout << "  Statistiques : copies=" << nb_copies_
                  << ", moves=" << nb_moves_ << "\n";
        nb_copies_ = 0;
        nb_moves_  = 0;
    }
};

int Tampon::nb_copies_ = 0;
int Tampon::nb_moves_  = 0;

void demo_move_class() {
    std::cout << "\n── Constructeur et affectation de déplacement ──\n";

    std::cout << "\n[Copie vs Move] :\n";
    Tampon t1{"original", 5};

    std::cout << "\nCopie (lente) :\n";
    Tampon t2{t1};   // copie
    std::cout << "t1 valide : " << std::boolalpha << t1.valide() << "\n";

    std::cout << "\nDéplacement (rapide) :\n";
    Tampon t3{std::move(t1)};   // déplacement
    std::cout << "t1 valide après move : " << t1.valide() << "\n";
    std::cout << "t3 valide : " << t3.valide() << "\n";

    Tampon::afficherStats();
}

// ─────────────────────────────────────────────
// 3. Retour par valeur et NRVO/RVO
// ─────────────────────────────────────────────

Tampon creerTampon(const std::string& nom, std::size_t n) {
    // Le compilateur peut appliquer RVO (Return Value Optimization) :
    // l'objet est construit directement dans la mémoire du site d'appel
    return Tampon{nom, n};
}

Tampon creerConditionnellement(bool grand) {
    // NRVO (Named Return Value Optimization) : si possible, le compilateur
    // élimine la copie/move même pour des variables nommées
    Tampon t{grand ? "grand" : "petit", grand ? 1000UL : 10UL};
    // ... traitements ...
    return t;   // NRVO peut éliminer le move
}

void demo_rvo() {
    std::cout << "\n── RVO / NRVO (Return Value Optimization) ──\n";

    std::cout << "\n[RVO] :\n";
    Tampon t = creerTampon("via_RVO", 3);   // probablement 0 copie/move
    std::cout << "Tampon créé : '" << t.nom() << "'\n";
    Tampon::afficherStats();

    std::cout << "\n[NRVO conditionnel] :\n";
    Tampon t2 = creerConditionnellement(false);
    std::cout << "Tampon : '" << t2.nom() << "'\n";
    Tampon::afficherStats();
}

// ─────────────────────────────────────────────
// 4. Perfect forwarding avec std::forward
// ─────────────────────────────────────────────

// Sans forwarding : les arguments sont toujours des lvalues dans le corps
void sansForwarding(std::string s) {
    std::cout << "  sansForwarding reçoit : '" << s << "'\n";
}

// Avec forwarding : préserve la valeur catégorie (lvalue → lvalue, rvalue → rvalue)
template<typename T>
void avecForwarding(T&& arg) {
    // std::forward<T>(arg) :
    //   - si T est déduit comme lvalue ref (T = X&), forward retourne une lvalue ref
    //   - si T est déduit comme rvalue ref (T = X), forward retourne une rvalue ref
    sansForwarding(std::forward<T>(arg));
}

// Wrapper qui construit T avec des arguments quelconques
template<typename T, typename... Args>
T construire(Args&&... args) {
    return T(std::forward<Args>(args)...);
}

// Démo de forwarding
template<typename F, typename... Args>
auto appelerEt(F&& f, Args&&... args) {
    std::cout << "  appelerEt : forwarding des args\n";
    return std::forward<F>(f)(std::forward<Args>(args)...);
}

void demo_perfect_forwarding() {
    std::cout << "\n── Perfect Forwarding (std::forward) ──\n";

    std::string lval = "je suis une lvalue";
    std::cout << "\n[Forwarding d'une lvalue] :\n";
    avecForwarding(lval);
    std::cout << "lval après : '" << lval << "' (non déplacée)\n";

    std::cout << "\n[Forwarding d'une rvalue] :\n";
    avecForwarding(std::string("je suis une rvalue temporaire"));

    std::cout << "\n[Forwarding d'une lvalue movée] :\n";
    avecForwarding(std::move(lval));
    std::cout << "lval après move+forward : '" << lval << "' (vidée)\n";

    // construire : factory générique
    std::cout << "\n[Factory avec perfect forwarding] :\n";
    auto s1 = construire<std::string>("Bonjour C++");
    auto s2 = construire<std::string>(5, 'X');   // "XXXXX"
    std::cout << "  s1 = '" << s1 << "'\n";
    std::cout << "  s2 = '" << s2 << "'\n";

    // appelerEt
    auto adder = [](int a, int b) { return a + b; };
    int r = appelerEt(adder, 3, 4);
    std::cout << "  Résultat : " << r << "\n";
}

// ─────────────────────────────────────────────
// 5. emplace_back vs push_back
// ─────────────────────────────────────────────

struct Point {
    double x, y, z;
    Point(double x, double y, double z) : x{x}, y{y}, z{z} {
        // Pas de cout ici pour ne pas polluer la démo perf
    }
    Point(const Point&) = default;
    Point(Point&&)      = default;
};

struct ObjetLourde {
    std::string donnees_;

    explicit ObjetLourde(std::string d) : donnees_{std::move(d)} {
        std::cout << "  [ObjetLourde] Construit : '" << donnees_ << "'\n";
    }
    ObjetLourde(const ObjetLourde& o) : donnees_{o.donnees_} {
        std::cout << "  [ObjetLourde] COPIÉ : '" << donnees_ << "'\n";
    }
    ObjetLourde(ObjetLourde&& o) noexcept : donnees_{std::move(o.donnees_)} {
        std::cout << "  [ObjetLourde] DÉPLACÉ : '" << donnees_ << "'\n";
    }
};

void demo_emplace_vs_push() {
    std::cout << "\n── emplace_back vs push_back ──\n";

    std::cout << "\n[push_back avec objet temporaire] :\n";
    std::vector<ObjetLourde> v1;
    v1.reserve(3);
    // push_back d'un temporaire : construit puis move dans le vecteur
    v1.push_back(ObjetLourde{"alpha"});
    // push_back d'une lvalue : construit puis COPIE dans le vecteur
    ObjetLourde lval{"beta"};
    v1.push_back(lval);
    std::cout << "  (une copie a été faite pour 'beta')\n";

    std::cout << "\n[emplace_back : construit directement dans le vecteur] :\n";
    std::vector<ObjetLourde> v2;
    v2.reserve(3);
    // emplace_back : transfère les arguments au constructeur IN PLACE
    // Pas de temporaire créé → plus efficace
    v2.emplace_back("gamma");     // construit directement avec "gamma"
    v2.emplace_back("delta");     // idem

    std::cout << "\n[emplace_back pour Point (agrégat 3D)] :\n";
    std::vector<Point> points;
    points.reserve(5);

    // push_back : doit construire un Point puis le copier/déplacer
    // points.push_back(Point{1.0, 2.0, 3.0}); // crée un temporaire Point, puis move

    // emplace_back : construit directement avec les arguments
    points.emplace_back(1.0, 2.0, 3.0);   // appelle Point(1.0, 2.0, 3.0) en place
    points.emplace_back(4.0, 5.0, 6.0);
    std::cout << "  " << points.size() << " points créés directement (aucune copie)\n";

    // Benchmark simplifié : comparer le nombre d'opérations
    std::cout << "\n[Benchmark push_back vs emplace_back (1000 éléments)] :\n";
    const int N = 1000;
    {
        std::vector<std::string> v;
        v.reserve(N);
        auto t1 = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            v.push_back(std::to_string(i));   // crée string, puis move
        }
        auto t2 = std::chrono::high_resolution_clock::now();
        auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
        std::cout << "  push_back : " << dur << " µs\n";
    }
    {
        std::vector<std::string> v;
        v.reserve(N);
        auto t1 = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            v.emplace_back(std::to_string(i));  // construit en place
        }
        auto t2 = std::chrono::high_resolution_clock::now();
        auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
        std::cout << "  emplace_back : " << dur << " µs\n";
    }
}

// ─────────────────────────────────────────────
// 6. std::move dans les cas pratiques
// ─────────────────────────────────────────────

void demo_move_pratique() {
    std::cout << "\n── std::move dans la pratique ──\n";

    // Déplacer dans un conteneur
    std::vector<std::string> dest;
    dest.reserve(5);
    std::string s1 = "alpha";
    std::string s2 = "beta";
    dest.push_back(std::move(s1));   // s1 est déplacé (plus besoin de s1)
    dest.push_back(std::move(s2));
    std::cout << "s1 après move : '" << s1 << "' (vide)\n";

    // move dans les initialiseurs de membres
    struct Config {
        std::string nom;
        std::vector<int> valeurs;
        Config(std::string n, std::vector<int> v)
            : nom{std::move(n)}, valeurs{std::move(v)} {}
    };
    std::vector<int> vals{1, 2, 3, 4, 5};
    Config cfg{"MaConfig", std::move(vals)};
    std::cout << "cfg.nom = " << cfg.nom << "\n";
    std::cout << "vals vidé : " << std::boolalpha << vals.empty() << "\n";

    // swap (repose sur le move)
    std::string a = "premier", b = "second";
    std::swap(a, b);   // implémenté avec move pour l'efficacité
    std::cout << "Après swap : a='" << a << "', b='" << b << "'\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 22 : Sémantique de Déplacement ===\n";
    std::cout << std::boolalpha;

    demo_lvalue_rvalue();
    demo_move_class();
    demo_rvo();
    demo_perfect_forwarding();
    demo_emplace_vs_push();
    demo_move_pratique();

    std::cout << "\n=== Fin du chapitre 22 ===\n";
    return 0;
}
