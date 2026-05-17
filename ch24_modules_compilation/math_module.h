#pragma once   // garde d'inclusion (alternative moderne à #ifndef/#define/#endif)

// ─────────────────────────────────────────────
// math_module.h — Déclarations du module mathématique
//
// Ce fichier illustre :
//   - #pragma once (garde d'inclusion)
//   - Namespaces imbriqués (C++17 syntax courte)
//   - Variables inline (C++17) : définies dans le header sans violation ODR
//   - extern : déclarations de variables définies dans math_module.cpp
//   - static (portée fichier) : non exposé à l'extérieur
//   - Fonctions inline dans le header
//   - Séparation déclaration / définition
// ─────────────────────────────────────────────

#include <cmath>
#include <string>
#include <vector>
#include <stdexcept>

// ─────────────────────────────────────────────
// Namespaces imbriqués (C++17 : syntaxe compacte)
// ─────────────────────────────────────────────

namespace Tutoriel::Maths {

    // ─── Constantes inline (C++17) ───
    // inline variable : peut apparaître dans plusieurs TU sans violer l'ODR
    // Il n'y a qu'une seule définition partagée par tout le programme.
    inline constexpr double PI      = 3.14159265358979323846;
    inline constexpr double E       = 2.71828182845904523536;
    inline constexpr double RACINE2 = 1.41421356237309504880;

    // Variable inline mutable (partagée entre tous les TU qui incluent ce header)
    inline int nb_appels_global = 0;   // compteur global des appels

    // ─── Fonctions déclarées ici, définies dans math_module.cpp ───

    // Factorielle (récursive)
    long long factorielle(int n);

    // Nombre de Fibonacci
    long long fibonacci(int n);

    // Test de primalité
    bool est_premier(int n);

    // PGCD
    int pgcd(int a, int b);

    // PPCM
    int ppcm(int a, int b);

    // Racine carrée de Newton (approximation itérative)
    double racine_newton(double x, double precision = 1e-9);

    // Affichage des statistiques d'appels
    void afficher_stats();

    // ─── Fonctions inline définies directement dans le header ───
    // Inline : le compilateur peut remplacer l'appel par le corps de la fonction
    // Doit être définie dans chaque TU qui l'utilise (pas de violation ODR)

    inline double cercle_aire(double rayon) noexcept {
        return PI * rayon * rayon;
    }

    inline double cercle_perimetre(double rayon) noexcept {
        return 2.0 * PI * rayon;
    }

    inline double deg_vers_rad(double deg) noexcept {
        return deg * PI / 180.0;
    }

    inline double rad_vers_deg(double rad) noexcept {
        return rad * 180.0 / PI;
    }

    // Template dans le header (doit toujours être dans le header)
    template<typename T>
    T clamp(T valeur, T min_val, T max_val) noexcept {
        if (valeur < min_val) return min_val;
        if (valeur > max_val) return max_val;
        return valeur;
    }

    template<typename T>
    T puissance(T base, int exp) {
        if (exp < 0) throw std::invalid_argument("Exposant négatif non supporté");
        T resultat = T{1};
        for (int i = 0; i < exp; ++i) resultat *= base;
        return resultat;
    }

}  // namespace Tutoriel::Maths

// ─────────────────────────────────────────────
// Namespace imbriqué pour les statistiques
// ─────────────────────────────────────────────

namespace Tutoriel::Stats {

    // Déclarations — définitions dans math_module.cpp
    double moyenne(const std::vector<double>& v);
    double variance(const std::vector<double>& v);
    double ecart_type(const std::vector<double>& v);
    double mediane(std::vector<double> v);  // prend par valeur (tri interne)

    // Variables extern : définies dans math_module.cpp, accessibles depuis d'autres TU
    extern int   nb_stats_calculees;      // compteur d'appels aux fonctions stats
    extern const std::string NOM_MODULE;  // nom du module (const string)

}  // namespace Tutoriel::Stats
