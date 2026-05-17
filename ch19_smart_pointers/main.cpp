// Chapitre 19 : Pointeurs intelligents
// Sujets : unique_ptr (make_unique, move, release, reset),
//          shared_ptr (make_shared, use_count, weak_ptr pour cycles),
//          custom deleter

#include <iostream>
#include <memory>      // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
#include <string>
#include <vector>
#include <functional>  // std::function (pour les deleters)
#include <cstdio>      // FILE*, fopen, fclose

// ─────────────────────────────────────────────
// Classe de test pour observer les constructions/destructions
// ─────────────────────────────────────────────

class Ressource {
    std::string nom_;
    int valeur_;
public:
    Ressource(std::string nom, int val = 0)
        : nom_{std::move(nom)}, valeur_{val}
    {
        std::cout << "  [+] Ressource('" << nom_ << "', " << valeur_ << ")\n";
    }
    ~Ressource() {
        std::cout << "  [-] ~Ressource('" << nom_ << "')\n";
    }

    void afficher() const {
        std::cout << "  Ressource : " << nom_ << " = " << valeur_ << "\n";
    }

    void setValeur(int v) { valeur_ = v; }
    const std::string& nom() const { return nom_; }
    int valeur() const { return valeur_; }
};

// ─────────────────────────────────────────────
// 1. std::unique_ptr — propriété exclusive
// ─────────────────────────────────────────────

void demo_unique_ptr() {
    std::cout << "\n── std::unique_ptr ──\n";

    // make_unique : crée l'objet et le pointeur en une seule opération (C++14)
    // Préférer make_unique à "new" pour éviter les fuites en cas d'exception
    std::cout << "\n[Construction avec make_unique] :\n";
    auto p1 = std::make_unique<Ressource>("Alpha", 42);
    p1->afficher();

    // Accès via -> et *
    std::cout << "Valeur via * : " << (*p1).valeur() << "\n";
    std::cout << "Valeur via -> : " << p1->valeur() << "\n";

    // Vérification de nullité
    if (p1) {
        std::cout << "p1 est valide\n";
    }

    // unique_ptr est non-copiable : un seul propriétaire
    // auto p2 = p1;   // ERREUR DE COMPILATION

    // Transfert de propriété avec std::move
    std::cout << "\n[Transfert de propriété (std::move)] :\n";
    auto p2 = std::move(p1);    // p1 devient nullptr
    std::cout << "p1 est null après move : " << std::boolalpha << (p1 == nullptr) << "\n";
    p2->afficher();

    // reset : remplacer la ressource (libère l'ancienne)
    std::cout << "\n[reset] :\n";
    p2.reset(new Ressource("Beta", 100));   // libère "Alpha", pointe vers "Beta"
    p2->afficher();

    p2.reset();   // libère "Beta", pointe vers nullptr
    std::cout << "p2 après reset() : " << (p2 ? "valide" : "null") << "\n";

    // release : cède la propriété sans libérer (DANGEREUX, à éviter sauf si nécessaire)
    std::cout << "\n[release] :\n";
    auto p3 = std::make_unique<Ressource>("Gamma", 7);
    Ressource* brut = p3.release();   // p3 devient null, brut possède la ressource
    std::cout << "p3 après release : " << (p3 ? "valide" : "null") << "\n";
    brut->afficher();
    delete brut;   // il faut libérer manuellement !

    // unique_ptr pour tableaux
    std::cout << "\n[unique_ptr<T[]> pour tableaux] :\n";
    auto tab = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) tab[i] = (i + 1) * 10;
    for (int i = 0; i < 5; ++i) std::cout << tab[i] << " ";
    std::cout << "\n";

    // Libération automatique à la fin du bloc
    std::cout << "\n[Libération automatique en fin de portée] :\n";
    {
        auto local = std::make_unique<Ressource>("Local", 0);
        std::cout << "Objet local créé\n";
    }  // "Local" libéré ici
    std::cout << "Après la portée\n";
}

// Fonction retournant un unique_ptr (transfert de propriété)
std::unique_ptr<Ressource> creerRessource(const std::string& nom, int val) {
    return std::make_unique<Ressource>(nom, val);
}

// Fonction prenant un unique_ptr par valeur (prend la propriété)
void consommer(std::unique_ptr<Ressource> p) {
    std::cout << "  consommer : ";
    p->afficher();
    // p est libéré à la fin de cette fonction
}

// ─────────────────────────────────────────────
// 2. std::shared_ptr — propriété partagée
// ─────────────────────────────────────────────

void demo_shared_ptr() {
    std::cout << "\n── std::shared_ptr ──\n";

    // make_shared : une seule allocation (bloc de contrôle + objet)
    std::cout << "\n[Construction avec make_shared] :\n";
    auto sp1 = std::make_shared<Ressource>("Partagée", 55);
    std::cout << "use_count après création : " << sp1.use_count() << "\n";

    {
        auto sp2 = sp1;   // copie : le compteur de références augmente
        std::cout << "use_count après copie : " << sp1.use_count() << "\n";

        auto sp3 = sp1;
        std::cout << "use_count après 2e copie : " << sp1.use_count() << "\n";

        sp3->setValeur(99);
        sp1->afficher();   // la modification est visible par tous les propriétaires

        // sp2 et sp3 sont détruits ici → compteur diminue
        std::cout << "Sortie du bloc interne...\n";
    }
    std::cout << "use_count après destruction de sp2, sp3 : "
              << sp1.use_count() << "\n";

    // Vecteur de shared_ptr
    std::cout << "\n[Vecteur de shared_ptr] :\n";
    std::vector<std::shared_ptr<Ressource>> vec;
    vec.push_back(std::make_shared<Ressource>("A", 1));
    vec.push_back(std::make_shared<Ressource>("B", 2));
    vec.push_back(sp1);   // sp1 est partagé dans le vecteur aussi
    std::cout << "use_count de sp1 dans le vecteur : " << sp1.use_count() << "\n";

    for (const auto& r : vec) {
        r->afficher();
    }

    vec.clear();
    std::cout << "use_count de sp1 après clear : " << sp1.use_count() << "\n";
}

// ─────────────────────────────────────────────
// 3. std::weak_ptr — observer sans posséder (casser les cycles)
// ─────────────────────────────────────────────

// Sans weak_ptr : cycle de références → fuite mémoire
struct NoeudCycle {
    std::string nom;
    std::shared_ptr<NoeudCycle> suivant;   // fort : cycle → fuite !

    NoeudCycle(std::string n) : nom{std::move(n)} {
        std::cout << "  [+] NoeudCycle('" << nom << "')\n";
    }
    ~NoeudCycle() {
        std::cout << "  [-] ~NoeudCycle('" << nom << "')\n";
    }
};

// Avec weak_ptr : pas de cycle → pas de fuite
struct Noeud {
    std::string nom;
    std::shared_ptr<Noeud> suivant;    // fort : possède le suivant
    std::weak_ptr<Noeud>   precedent;  // faible : observe le précédent sans posséder

    Noeud(std::string n) : nom{std::move(n)} {
        std::cout << "  [+] Noeud('" << nom << "')\n";
    }
    ~Noeud() {
        std::cout << "  [-] ~Noeud('" << nom << "')\n";
    }
};

void demo_weak_ptr() {
    std::cout << "\n── std::weak_ptr (casser les cycles) ──\n";

    // Démonstration de fuite avec cycle
    std::cout << "\n[Cycle de références (fuite mémoire)] :\n";
    {
        auto a = std::make_shared<NoeudCycle>("A");
        auto b = std::make_shared<NoeudCycle>("B");
        a->suivant = b;
        b->suivant = a;   // cycle ! A → B → A → ...
        std::cout << "use_count A : " << a.use_count()
                  << ", B : " << b.use_count() << "\n";
        // En fin de portée : a.use_count() descend à 1 (tenu par B),
        // b.use_count() descend à 1 (tenu par A) → NI A NI B n'est libéré !
    }
    std::cout << "  (les destructeurs de A et B n'ont PAS été appelés → fuite)\n";

    // Solution avec weak_ptr
    std::cout << "\n[Correction avec weak_ptr] :\n";
    {
        auto n1 = std::make_shared<Noeud>("N1");
        auto n2 = std::make_shared<Noeud>("N2");
        auto n3 = std::make_shared<Noeud>("N3");

        // Liens "suivant" forts (chaque nœud possède le suivant)
        n1->suivant = n2;
        n2->suivant = n3;

        // Liens "précédent" faibles (ne créent pas de cycle de possession)
        n2->precedent = n1;
        n3->precedent = n2;

        std::cout << "use_count N1 : " << n1.use_count() << "\n";

        // Accéder via weak_ptr : il faut "verrouiller" pour obtenir un shared_ptr
        if (auto prev = n3->precedent.lock()) {  // lock() retourne shared_ptr ou null
            std::cout << "Précédent de N3 : " << prev->nom << "\n";
        }

        // Détecter si la cible a été détruite
        std::weak_ptr<Noeud> obs = n1;
        std::cout << "obs.expired() avant destruction : "
                  << std::boolalpha << obs.expired() << "\n";
        n1.reset();   // libère n1
        std::cout << "obs.expired() après reset : " << obs.expired() << "\n";

        // En fin de portée : n1 déjà libéré, n2 et n3 libérés dans l'ordre inverse
    }
    std::cout << "  (tous les nœuds ont bien été libérés)\n";
}

// ─────────────────────────────────────────────
// 4. Custom deleters
// ─────────────────────────────────────────────

// Deleter pour un fichier C
struct FichierDeleter {
    void operator()(FILE* f) const {
        if (f) {
            std::cout << "  [CustomDeleter] Fermeture du fichier C\n";
            std::fclose(f);
        }
    }
};

// Deleter sous forme de lambda
auto faireDeleterAvecMsg = [](Ressource* r) {
    std::cout << "  [LambdaDeleter] Libération de '" << r->nom() << "'\n";
    delete r;
};

void demo_custom_deleter() {
    std::cout << "\n── Custom deleters ──\n";

    // unique_ptr avec deleter foncteur pour FILE*
    std::cout << "\n[unique_ptr<FILE, FichierDeleter>] :\n";
    {
        std::unique_ptr<FILE, FichierDeleter> fp{
            std::fopen("/tmp/ch19_test.txt", "w")
        };
        if (fp) {
            std::fputs("Test custom deleter\n", fp.get());
            std::cout << "  Écriture dans le fichier\n";
        }
        // FichierDeleter::operator() appelé ici
    }

    // unique_ptr avec lambda deleter
    std::cout << "\n[unique_ptr avec lambda deleter] :\n";
    {
        std::unique_ptr<Ressource, decltype(faireDeleterAvecMsg)>
            p{new Ressource("LambdaDel", 77), faireDeleterAvecMsg};
        p->afficher();
    }

    // shared_ptr : le deleter est effacé de type (type erasure)
    std::cout << "\n[shared_ptr avec custom deleter] :\n";
    {
        auto deleter = [](Ressource* r) {
            std::cout << "  [shared deleter] '" << r->nom() << "'\n";
            delete r;
        };
        // Le type du deleter n'apparaît PAS dans le type de shared_ptr
        std::shared_ptr<Ressource> sp{new Ressource("SharedCustom", 33), deleter};
        sp->afficher();
        std::cout << "use_count : " << sp.use_count() << "\n";
    }

    // Deleter pour tableau (utile quand unique_ptr<T[]> n'est pas disponible)
    std::cout << "\n[shared_ptr<int[]> avec array deleter] :\n";
    {
        std::shared_ptr<int> tab{
            new int[5]{10, 20, 30, 40, 50},
            [](int* p){ delete[] p; }
        };
        // shared_ptr<int[]> en C++17 :
        std::shared_ptr<int[]> tab2{new int[3]{1, 2, 3}};
        for (int i = 0; i < 3; ++i) std::cout << "  tab2[" << i << "]=" << tab2[i] << "\n";
    }
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 19 : Pointeurs intelligents ===\n";
    std::cout << std::boolalpha;

    demo_unique_ptr();

    std::cout << "\n── Transfert de propriété entre fonctions ──\n";
    auto r = creerRessource("Créée", 42);
    r->afficher();
    consommer(std::move(r));
    std::cout << "r après move vers consommer : " << (r ? "valide" : "null") << "\n";

    demo_shared_ptr();
    demo_weak_ptr();
    demo_custom_deleter();

    std::cout << "\n=== Fin du chapitre 19 ===\n";
    return 0;
}
