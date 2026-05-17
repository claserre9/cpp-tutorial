// Chapitre 18 : Gestion de mémoire et RAII
// Sujets : principe RAII, classe avec ressource, constructeur/destructeur,
//          règle de cinq (copy ctor, copy assign, move ctor, move assign, dtor),
//          std::lock_guard comme exemple de RAII

#include <iostream>
#include <string>
#include <cstring>    // std::memcpy, std::strlen
#include <stdexcept>
#include <mutex>
#include <thread>
#include <vector>
#include <utility>    // std::exchange, std::move

// ─────────────────────────────────────────────
// 1. Principe RAII
// ─────────────────────────────────────────────
// Resource Acquisition Is Initialization :
//   - La ressource est acquise dans le constructeur.
//   - La ressource est libérée dans le destructeur.
//   - Le compilateur garantit que le destructeur est appelé
//     en fin de portée, même en cas d'exception.

// Classe RAII simple pour un tableau brut
class TamponBrut {
    int*   donnees_;
    size_t taille_;

public:
    // ─── Constructeur ───
    explicit TamponBrut(size_t n)
        : donnees_{new int[n]{}},   // alloue ET initialise à 0
          taille_{n}
    {
        std::cout << "  [TamponBrut] Allocation de " << n << " int\n";
    }

    // ─── Destructeur ───
    // Libère la ressource dans tous les cas (normal, exception, fin de portée)
    ~TamponBrut() {
        std::cout << "  [TamponBrut] Libération (" << taille_ << " int)\n";
        delete[] donnees_;
    }

    // ─── Constructeur de copie ───
    // Copie profonde : on alloue un nouveau tableau
    TamponBrut(const TamponBrut& autre)
        : donnees_{new int[autre.taille_]},
          taille_{autre.taille_}
    {
        std::cout << "  [TamponBrut] Copie profonde (" << taille_ << " int)\n";
        std::memcpy(donnees_, autre.donnees_, taille_ * sizeof(int));
    }

    // ─── Opérateur d'affectation par copie ───
    // Idiome "copy-and-swap" : exception-safe et sans auto-affectation problématique
    TamponBrut& operator=(TamponBrut autre) noexcept {
        // autre est déjà une copie (passée par valeur)
        std::cout << "  [TamponBrut] Affectation par copie\n";
        swap(*this, autre);   // échange : l'ancien état sera détruit avec 'autre'
        return *this;
    }

    // ─── Constructeur de déplacement ───
    // Vole les ressources de 'autre' sans allouer
    TamponBrut(TamponBrut&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)},
          taille_{std::exchange(autre.taille_, 0)}
    {
        std::cout << "  [TamponBrut] Déplacement (move ctor)\n";
    }

    // ─── Opérateur d'affectation par déplacement ───
    TamponBrut& operator=(TamponBrut&& autre) noexcept {
        std::cout << "  [TamponBrut] Affectation par déplacement (move assign)\n";
        if (this != &autre) {
            delete[] donnees_;                            // libérer l'ancienne ressource
            donnees_ = std::exchange(autre.donnees_, nullptr);
            taille_  = std::exchange(autre.taille_,  0);
        }
        return *this;
    }

    // ─── Interface publique ───
    size_t taille() const noexcept { return taille_; }

    int&       operator[](size_t i)       { return donnees_[i]; }
    const int& operator[](size_t i) const { return donnees_[i]; }

    bool estValide() const noexcept { return donnees_ != nullptr; }

    void remplir(int valeur) {
        for (size_t i = 0; i < taille_; ++i) donnees_[i] = valeur;
    }

    void afficher(const std::string& nom = "") const {
        if (!nom.empty()) std::cout << nom << " : ";
        std::cout << "[ ";
        for (size_t i = 0; i < taille_; ++i) std::cout << donnees_[i] << " ";
        std::cout << "]\n";
    }

    // Fonction amie pour le swap (utilisée par copy-and-swap)
    friend void swap(TamponBrut& a, TamponBrut& b) noexcept {
        using std::swap;
        swap(a.donnees_, b.donnees_);
        swap(a.taille_,  b.taille_);
    }
};

// ─────────────────────────────────────────────
// 2. Règle de cinq (Rule of Five) — démonstration
// ─────────────────────────────────────────────

void demo_regle_cinq() {
    std::cout << "\n── Règle de cinq ──\n";

    // Construction
    std::cout << "\n[1] Construction :\n";
    TamponBrut t1{4};
    t1.remplir(7);
    t1.afficher("t1");

    // Copie
    std::cout << "\n[2] Copie (copy ctor) :\n";
    TamponBrut t2{t1};                 // appelle le copy constructor
    t2.afficher("t2 (copie de t1)");
    t2[0] = 99;                        // modifier t2 ne modifie pas t1
    t1.afficher("t1 inchangé");

    // Affectation par copie
    std::cout << "\n[3] Affectation par copie (copy assign) :\n";
    TamponBrut t3{2};
    t3 = t1;                           // appelle copy assignment
    t3.afficher("t3 après affectation");

    // Déplacement (move)
    std::cout << "\n[4] Déplacement (move ctor) :\n";
    TamponBrut t4{std::move(t1)};      // t1 est vidé
    t4.afficher("t4 (volé de t1)");
    std::cout << "t1 valide après move : " << std::boolalpha << t1.estValide() << "\n";

    // Affectation par déplacement
    std::cout << "\n[5] Affectation par déplacement (move assign) :\n";
    TamponBrut t5{3};
    t5 = std::move(t2);                // t2 est vidé
    t5.afficher("t5 après move assign");
    std::cout << "t2 valide après move : " << t2.estValide() << "\n";

    // Les destructeurs sont appelés automatiquement ici (fin de portée)
    std::cout << "\n[Destructeurs en fin de portée] :\n";
}

// ─────────────────────────────────────────────
// 3. RAII pour une ressource fichier
// ─────────────────────────────────────────────

class FichierRAII {
    FILE* fichier_;
    std::string chemin_;
public:
    explicit FichierRAII(const std::string& chemin, const char* mode)
        : fichier_{std::fopen(chemin.c_str(), mode)}, chemin_{chemin}
    {
        if (!fichier_) {
            throw std::runtime_error("Impossible d'ouvrir : " + chemin);
        }
        std::cout << "  [FichierRAII] Ouverture : " << chemin << "\n";
    }

    ~FichierRAII() {
        if (fichier_) {
            std::fclose(fichier_);
            std::cout << "  [FichierRAII] Fermeture automatique : " << chemin_ << "\n";
        }
    }

    // Interdire la copie (une ressource fichier ne se copie pas)
    FichierRAII(const FichierRAII&) = delete;
    FichierRAII& operator=(const FichierRAII&) = delete;

    // Autoriser le déplacement
    FichierRAII(FichierRAII&& autre) noexcept
        : fichier_{std::exchange(autre.fichier_, nullptr)},
          chemin_{std::move(autre.chemin_)} {}

    void ecrire(const std::string& texte) {
        std::fputs(texte.c_str(), fichier_);
    }

    FILE* get() const { return fichier_; }
};

void demo_raii_fichier() {
    std::cout << "\n── RAII pour fichier ──\n";
    try {
        FichierRAII f{"/tmp/ch18_test.txt", "w"};
        f.ecrire("Bonjour depuis RAII\n");
        std::cout << "Écriture réussie\n";
        // Le fichier est fermé automatiquement ici
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << "\n";
    }

    // Même si une exception est levée, le destructeur est appelé
    std::cout << "Test RAII avec exception :\n";
    try {
        FichierRAII f{"/tmp/ch18_test2.txt", "w"};
        f.ecrire("ligne 1\n");
        throw std::runtime_error("Erreur simulée");
        f.ecrire("ligne 2\n");  // jamais atteint
    } catch (const std::exception& e) {
        std::cout << "Exception : " << e.what() << "\n";
        // Le fichier a quand même été fermé par le destructeur
    }
}

// ─────────────────────────────────────────────
// 4. std::lock_guard — RAII pour mutex
// ─────────────────────────────────────────────

std::mutex mtxCompteur;
int compteurPartagé = 0;

void incrementer(int nbFois, int id) {
    for (int i = 0; i < nbFois; ++i) {
        // lock_guard : acquiert le mutex dans le constructeur,
        // le libère dans le destructeur (même en cas d'exception)
        std::lock_guard<std::mutex> garde{mtxCompteur};
        ++compteurPartagé;
        // Le mutex est libéré automatiquement à la fin du bloc
    }
    std::cout << "  Thread " << id << " terminé\n";
}

void demo_lock_guard() {
    std::cout << "\n── std::lock_guard (RAII pour mutex) ──\n";
    compteurPartagé = 0;

    const int NTHREADS = 4;
    const int OPS = 1000;
    std::vector<std::thread> threads;
    threads.reserve(NTHREADS);

    for (int i = 0; i < NTHREADS; ++i) {
        threads.emplace_back(incrementer, OPS, i);
    }
    for (auto& t : threads) t.join();

    std::cout << "Résultat attendu : " << NTHREADS * OPS << "\n";
    std::cout << "Résultat obtenu  : " << compteurPartagé << "\n";
    std::cout << "(sans lock_guard, on obtiendrait moins à cause des races)\n";
}

// ─────────────────────────────────────────────
// 5. Règle du zéro — préférer les types qui gèrent eux-mêmes leurs ressources
// ─────────────────────────────────────────────

// Si on utilise std::string et std::vector au lieu de pointeurs bruts,
// la classe n'a pas besoin de définir les 5 fonctions spéciales :
class PersonneZero {
    std::string nom_;
    std::vector<std::string> competences_;
public:
    PersonneZero(std::string nom, std::vector<std::string> comps)
        : nom_{std::move(nom)}, competences_{std::move(comps)} {}

    // Pas de destructeur, copie, move : la règle du ZÉRO
    // Les membres gèrent eux-mêmes leurs ressources

    void afficher() const {
        std::cout << "  Personne : " << nom_ << " [";
        for (size_t i = 0; i < competences_.size(); ++i) {
            if (i) std::cout << ", ";
            std::cout << competences_[i];
        }
        std::cout << "]\n";
    }
};

void demo_regle_zero() {
    std::cout << "\n── Règle du zéro ──\n";
    PersonneZero p1{"Alice", {"C++", "Python", "Rust"}};
    PersonneZero p2 = p1;          // copie auto-générée
    PersonneZero p3{std::move(p1)}; // move auto-généré
    p2.afficher();
    p3.afficher();
    std::cout << "Règle du zéro : aucune fonction spéciale écrite manuellement\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 18 : Gestion mémoire et RAII ===\n";
    std::cout << std::boolalpha;

    demo_regle_cinq();
    demo_raii_fichier();
    demo_lock_guard();
    demo_regle_zero();

    std::cout << "\n=== Fin du chapitre 18 ===\n";
    return 0;
}
