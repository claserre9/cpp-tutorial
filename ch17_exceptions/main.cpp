// Chapitre 17 : Exceptions
// Sujets : try/catch/throw, hiérarchie std::exception, exceptions personnalisées,
//          noexcept, déroulement de pile (stack unwinding)

#include <iostream>
#include <stdexcept>   // std::runtime_error, std::logic_error, etc.
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <cerrno>
#include <cstring>

// ─────────────────────────────────────────────
// 1. Hiérarchie std::exception
// ─────────────────────────────────────────────
// std::exception
//   ├── std::logic_error
//   │     ├── std::invalid_argument
//   │     ├── std::domain_error
//   │     ├── std::length_error
//   │     └── std::out_of_range
//   └── std::runtime_error
//         ├── std::range_error
//         ├── std::overflow_error
//         └── std::underflow_error

// ─────────────────────────────────────────────
// 2. Exceptions personnalisées
// ─────────────────────────────────────────────

// Exception de base pour notre application
class AppException : public std::runtime_error {
    int code_;
public:
    AppException(const std::string& msg, int code)
        : std::runtime_error(msg), code_{code} {}

    int code() const noexcept { return code_; }
};

// Exception spécialisée pour les erreurs de validation
class ValidationException : public AppException {
    std::string champ_;
public:
    ValidationException(const std::string& champ, const std::string& raison)
        : AppException("Validation échouée pour '" + champ + "' : " + raison, 400)
        , champ_{champ} {}

    const std::string& champ() const noexcept { return champ_; }
};

// Exception spécialisée pour les erreurs réseau (simulées)
class ReseauException : public AppException {
public:
    explicit ReseauException(const std::string& msg)
        : AppException("Erreur réseau : " + msg, 503) {}
};

// Exception pour division par zéro (dérivant de std::domain_error)
class DivisionParZeroException : public std::domain_error {
public:
    DivisionParZeroException()
        : std::domain_error("Division par zéro interdite") {}
};

// ─────────────────────────────────────────────
// 3. Fonctions qui lèvent des exceptions
// ─────────────────────────────────────────────

double diviser(double a, double b) {
    if (b == 0.0) {
        throw DivisionParZeroException{};
    }
    return a / b;
}

int lireAge(const std::string& saisie) {
    // Peut lever std::invalid_argument ou std::out_of_range
    int age = std::stoi(saisie);   // lève invalid_argument si non-numérique
    if (age < 0 || age > 150) {
        throw ValidationException{"age", "doit être entre 0 et 150"};
    }
    return age;
}

// noexcept : garantit de ne jamais lever d'exception
// Le compilateur peut optimiser l'appel
int additionner(int a, int b) noexcept {
    return a + b;
}

// noexcept conditionnel : dépend du type
template<typename T>
T copier(const T& val) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    return val;
}

// ─────────────────────────────────────────────
// 4. Démonstration du déroulement de pile
// ─────────────────────────────────────────────

// Classe RAII pour observer le déroulement de pile
class GardePile {
    std::string nom_;
public:
    explicit GardePile(std::string nom) : nom_{std::move(nom)} {
        std::cout << "  [RAII] Construction de '" << nom_ << "'\n";
    }
    ~GardePile() {
        // Appelé automatiquement même lors d'une exception
        std::cout << "  [RAII] Destruction de '" << nom_ << "'\n";
    }
};

void fonctionC() {
    GardePile g{"C"};
    std::cout << "  fonctionC : lève une exception\n";
    throw std::runtime_error("Erreur dans fonctionC");
}

void fonctionB() {
    GardePile g{"B"};
    std::cout << "  fonctionB : appelle fonctionC\n";
    fonctionC();
    std::cout << "  fonctionB : ligne jamais atteinte\n";
}

void fonctionA() {
    GardePile g{"A"};
    std::cout << "  fonctionA : appelle fonctionB\n";
    fonctionB();
    std::cout << "  fonctionA : ligne jamais atteinte\n";
}

void demo_stack_unwinding() {
    std::cout << "\n── Déroulement de pile (stack unwinding) ──\n";
    std::cout << "Appel de fonctionA :\n";
    try {
        fonctionA();
    } catch (const std::runtime_error& e) {
        std::cout << "Exception attrapée : " << e.what() << "\n";
    }
    // Les destructeurs de A, B, C ont été appelés dans l'ordre inverse
}

// ─────────────────────────────────────────────
// 5. Blocs try/catch imbriqués et re-throw
// ─────────────────────────────────────────────

void demo_nested_try() {
    std::cout << "\n── try/catch imbriqués et re-throw ──\n";

    try {
        try {
            throw ValidationException{"email", "format invalide"};
        } catch (const ValidationException& e) {
            std::cout << "Catch interne : " << e.what()
                      << " (champ='" << e.champ() << "')\n";
            // Re-lancer l'exception pour la propager au niveau supérieur
            throw;  // re-throw : relance l'exception originale sans la copier
        }
    } catch (const AppException& e) {
        std::cout << "Catch externe : " << e.what()
                  << " (code=" << e.code() << ")\n";
    }
}

// ─────────────────────────────────────────────
// 6. Ordre d'interception (du plus spécifique au plus général)
// ─────────────────────────────────────────────

void demo_ordre_catch() {
    std::cout << "\n── Ordre des catch (du plus spécifique au plus général) ──\n";

    auto testerException = [](int cas) {
        std::cout << "\nCas " << cas << " : ";
        try {
            switch (cas) {
                case 1: throw ValidationException{"nom", "trop court"};
                case 2: throw ReseauException{"timeout"};
                case 3: throw std::overflow_error{"entier trop grand"};
                case 4: throw std::string{"chaîne non-standard"};
                default: throw 42;  // type non-standard
            }
        } catch (const ValidationException& e) {
            std::cout << "ValidationException → " << e.what() << "\n";
        } catch (const AppException& e) {
            std::cout << "AppException → " << e.what()
                      << " (code=" << e.code() << ")\n";
        } catch (const std::runtime_error& e) {
            std::cout << "runtime_error → " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "std::exception → " << e.what() << "\n";
        } catch (const std::string& s) {
            std::cout << "std::string → " << s << "\n";
        } catch (...) {
            // Attrape tout le reste (y compris int, pointeurs, etc.)
            std::cout << "Exception inconnue (...)\n";
        }
    };

    for (int i = 1; i <= 5; ++i) testerException(i);
}

// ─────────────────────────────────────────────
// 7. Exception dans les constructeurs
// ─────────────────────────────────────────────

class FichierLog {
    std::string chemin_;
    std::ofstream flux_;
public:
    explicit FichierLog(const std::string& chemin) : chemin_{chemin} {
        flux_.open(chemin);
        if (!flux_.is_open()) {
            // L'objet n'est jamais construit → son destructeur ne sera PAS appelé
            // mais les membres déjà construits SONT détruits correctement
            throw std::runtime_error(
                "Impossible d'ouvrir '" + chemin + "' : " + std::strerror(errno));
        }
        std::cout << "FichierLog ouvert : " << chemin << "\n";
    }
    ~FichierLog() {
        std::cout << "FichierLog fermé : " << chemin_ << "\n";
    }
    void ecrire(const std::string& msg) {
        if (!flux_) throw std::runtime_error("Flux invalide");
        flux_ << msg << "\n";
    }
};

void demo_exception_constructeur() {
    std::cout << "\n── Exception dans un constructeur ──\n";

    // Fichier valide
    try {
        FichierLog log{"/tmp/test_cpp_ch17.log"};
        log.ecrire("Test d'écriture");
        std::cout << "Écriture réussie\n";
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << "\n";
    }

    // Fichier invalide (répertoire inexistant)
    try {
        FichierLog log{"/repertoire_inexistant/test.log"};
    } catch (const std::exception& e) {
        std::cout << "Exception attrapée : " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
// 8. noexcept et std::terminate
// ─────────────────────────────────────────────

void demo_noexcept() {
    std::cout << "\n── noexcept ──\n";

    // Vérifier si une expression est noexcept
    std::cout << "additionner est noexcept : "
              << std::boolalpha << noexcept(additionner(1, 2)) << "\n";
    std::cout << "lireAge est noexcept : "
              << noexcept(lireAge("")) << "\n";

    // copier<int> est noexcept (int est nothrow_copy_constructible)
    std::cout << "copier<int> est noexcept : "
              << noexcept(copier<int>(42)) << "\n";

    // std::vector<int> : copy peut lever (allocation)
    std::vector<int> v{1, 2, 3};
    std::cout << "copier<vector<int>> est noexcept : "
              << noexcept(copier(v)) << "\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 17 : Exceptions ===\n";
    std::cout << std::boolalpha;

    // --- try/catch de base ---
    std::cout << "\n── Exceptions de base ──\n";
    try {
        double r = diviser(10.0, 0.0);
        std::cout << "Résultat : " << r << "\n";
    } catch (const DivisionParZeroException& e) {
        std::cout << "Attrapé : " << e.what() << "\n";
    }

    // --- std::stoi peut lever ---
    std::cout << "\n── Conversion et validation ──\n";
    for (const auto& saisie : {"25", "abc", "200", "-5"}) {
        try {
            int age = lireAge(saisie);
            std::cout << "Age valide : " << age << "\n";
        } catch (const ValidationException& e) {
            std::cout << "Validation : " << e.what() << "\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "Format invalide pour '" << saisie << "'\n";
        }
    }

    demo_stack_unwinding();
    demo_nested_try();
    demo_ordre_catch();
    demo_exception_constructeur();
    demo_noexcept();

    std::cout << "\n=== Fin du chapitre 17 ===\n";
    return 0;
}
