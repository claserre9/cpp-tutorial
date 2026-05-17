// math_module.cpp — Définitions du module mathématique
//
// Ce fichier illustre :
//   - Compilation séparée : seul ce fichier est recompilé si les définitions changent
//   - static (portée fichier) : symboles invisibles hors de ce fichier
//   - extern : variables définies ici, déclarées extern dans le header
//   - ODR (One Definition Rule) : une seule définition par programme

#include "math_module.h"
#include <algorithm>  // std::sort
#include <iostream>
#include <cmath>      // std::sqrt

// ─────────────────────────────────────────────
// Variables à portée de fichier (static)
// static : le symbole n'est PAS exporté à l'éditeur de liens
// Invisible des autres unités de traduction (TU)
// ─────────────────────────────────────────────

// Compteurs internes (private à ce fichier)
static int nb_factorielles = 0;
static int nb_fibonaccis   = 0;
static int nb_premiers     = 0;

// Cache simple pour Fibonacci (portée fichier)
static long long cache_fib[100] = {};
static bool      cache_fib_init = false;

// ─────────────────────────────────────────────
// Définition des variables extern déclarées dans le header
// ─────────────────────────────────────────────

namespace Tutoriel::Stats {

    // Définition (une seule fois dans tout le programme — ODR)
    int         nb_stats_calculees = 0;
    const std::string NOM_MODULE = "Tutoriel::Stats v1.0";

}  // namespace Tutoriel::Stats

// ─────────────────────────────────────────────
// Namespace helper anonyme : interne à ce fichier (équivalent à static pour les fonctions)
// ─────────────────────────────────────────────

namespace {

    // Fonction utilitaire interne : invisible hors de ce fichier
    bool est_parfait(int n) {
        if (n <= 1) return false;
        int somme = 1;
        for (int i = 2; i * i <= n; ++i) {
            if (n % i == 0) {
                somme += i;
                if (i != n / i) somme += n / i;
            }
        }
        return somme == n;
    }

    // Initialisation du cache Fibonacci (appelée une seule fois)
    void init_cache_fib() {
        if (cache_fib_init) return;
        cache_fib[0] = 0;
        cache_fib[1] = 1;
        for (int i = 2; i < 100; ++i) {
            cache_fib[i] = cache_fib[i-1] + cache_fib[i-2];
        }
        cache_fib_init = true;
    }

}  // namespace anonyme

// ─────────────────────────────────────────────
// Définitions du namespace Tutoriel::Maths
// ─────────────────────────────────────────────

namespace Tutoriel::Maths {

    long long factorielle(int n) {
        ++nb_factorielles;
        ++nb_appels_global;   // variable inline partagée
        if (n < 0) throw std::invalid_argument("factorielle : n négatif");
        if (n == 0 || n == 1) return 1;
        long long resultat = 1;
        for (int i = 2; i <= n; ++i) resultat *= i;
        return resultat;
    }

    long long fibonacci(int n) {
        ++nb_fibonaccis;
        ++nb_appels_global;
        if (n < 0) throw std::invalid_argument("fibonacci : n négatif");
        if (n >= 100) throw std::out_of_range("fibonacci : n trop grand (max 99)");
        init_cache_fib();
        return cache_fib[n];
    }

    bool est_premier(int n) {
        ++nb_premiers;
        ++nb_appels_global;
        if (n < 2) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }

    int pgcd(int a, int b) {
        ++nb_appels_global;
        a = std::abs(a);
        b = std::abs(b);
        while (b != 0) {
            int tmp = b;
            b = a % b;
            a = tmp;
        }
        return a;
    }

    int ppcm(int a, int b) {
        ++nb_appels_global;
        int g = pgcd(a, b);
        if (g == 0) return 0;
        return std::abs(a / g * b);
    }

    double racine_newton(double x, double precision) {
        ++nb_appels_global;
        if (x < 0.0) throw std::domain_error("racine_newton : x négatif");
        if (x == 0.0) return 0.0;
        double approx = x / 2.0;
        while (std::abs(approx * approx - x) > precision) {
            approx = (approx + x / approx) / 2.0;
        }
        return approx;
    }

    void afficher_stats() {
        std::cout << "\n  [Stats internes à math_module.cpp] :\n";
        std::cout << "    factorielles appelées : " << nb_factorielles << "\n";
        std::cout << "    fibonaccis appelés    : " << nb_fibonaccis   << "\n";
        std::cout << "    tests primalité       : " << nb_premiers      << "\n";
        std::cout << "    total appels global   : " << nb_appels_global << "\n";

        // Démonstration de la fonction interne (portée fichier)
        std::cout << "  Nombres parfaits ≤ 500 : ";
        for (int i = 2; i <= 500; ++i) {
            if (est_parfait(i)) std::cout << i << " ";
        }
        std::cout << "\n";
    }

}  // namespace Tutoriel::Maths

// ─────────────────────────────────────────────
// Définitions du namespace Tutoriel::Stats
// ─────────────────────────────────────────────

namespace Tutoriel::Stats {

    double moyenne(const std::vector<double>& v) {
        ++nb_stats_calculees;
        if (v.empty()) throw std::invalid_argument("moyenne : vecteur vide");
        double s = 0.0;
        for (double x : v) s += x;
        return s / static_cast<double>(v.size());
    }

    double variance(const std::vector<double>& v) {
        ++nb_stats_calculees;
        if (v.size() < 2) throw std::invalid_argument("variance : au moins 2 éléments");
        double mu = moyenne(v);
        --nb_stats_calculees;  // ne pas compter deux fois
        double s = 0.0;
        for (double x : v) s += (x - mu) * (x - mu);
        return s / static_cast<double>(v.size() - 1);   // variance empirique (N-1)
    }

    double ecart_type(const std::vector<double>& v) {
        ++nb_stats_calculees;
        return std::sqrt(variance(v));
    }

    double mediane(std::vector<double> v) {
        ++nb_stats_calculees;
        if (v.empty()) throw std::invalid_argument("mediane : vecteur vide");
        std::sort(v.begin(), v.end());
        std::size_t n = v.size();
        if (n % 2 == 0) {
            return (v[n/2 - 1] + v[n/2]) / 2.0;
        } else {
            return v[n/2];
        }
    }

}  // namespace Tutoriel::Stats
