// Chapitre 24 : Modules et Compilation Séparée
// Sujets : compilation séparée, header guards (#pragma once), extern, static,
//          namespaces imbriqués, variables inline (C++17), ODR (One Definition Rule)

// Ce programme utilise math_module.h / math_module.cpp pour illustrer
// la séparation interface/implémentation.

#include "math_module.h"   // notre module (interface)
#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

// ─────────────────────────────────────────────
// Alias de namespace pour raccourcir l'écriture
// ─────────────────────────────────────────────
namespace M = Tutoriel::Maths;
namespace S = Tutoriel::Stats;

// ─────────────────────────────────────────────
// Démonstration de la compilation séparée
// ─────────────────────────────────────────────

void demo_compilation_separee() {
    std::cout << "\n── Compilation séparée ──\n";
    std::cout << "Les fonctions de math_module.cpp sont appelées depuis main.cpp\n";
    std::cout << "Les deux fichiers .cpp sont compilés SÉPARÉMENT puis liés.\n";
    std::cout << "Changer l'implémentation dans math_module.cpp ne nécessite\n";
    std::cout << "de recompiler que math_module.cpp (pas main.cpp).\n";
}

// ─────────────────────────────────────────────
// Démonstration des namespaces imbriqués et constantes inline
// ─────────────────────────────────────────────

void demo_namespaces_et_inline() {
    std::cout << "\n── Namespaces imbriqués et variables inline ──\n";

    // Constantes inline : définies dans le header, accessibles partout
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "PI      = " << M::PI      << "\n";
    std::cout << "E       = " << M::E       << "\n";
    std::cout << "RACINE2 = " << M::RACINE2 << "\n";
    std::cout << std::defaultfloat;

    // Fonctions inline du header (substituées à la compilation)
    double rayon = 5.0;
    std::cout << "Cercle (r=5) : "
              << "aire=" << M::cercle_aire(rayon)
              << ", périmètre=" << M::cercle_perimetre(rayon) << "\n";

    std::cout << "45° en radians : " << M::deg_vers_rad(45.0) << "\n";
    std::cout << "π/4 en degrés  : " << M::rad_vers_deg(M::PI / 4.0) << "\n";

    // Template dans le header
    std::cout << "clamp(15, 0, 10) = " << M::clamp(15, 0, 10) << "\n";
    std::cout << "puissance(2, 10) = " << M::puissance(2, 10) << "\n";
    std::cout << "puissance(3.0, 4) = " << M::puissance(3.0, 4) << "\n";

    // Variable inline mutable (partagée entre TU)
    std::cout << "nb_appels_global avant appels : " << M::nb_appels_global << "\n";
}

// ─────────────────────────────────────────────
// Démonstration des fonctions mathématiques (définie dans math_module.cpp)
// ─────────────────────────────────────────────

void demo_maths() {
    std::cout << "\n── Fonctions mathématiques (math_module.cpp) ──\n";

    // Factorielle
    std::cout << "Factorielles :\n";
    for (int n : {0, 1, 5, 10, 15, 20}) {
        std::cout << "  " << n << "! = " << M::factorielle(n) << "\n";
    }

    // Fibonacci (avec cache)
    std::cout << "\nFibonacci (avec cache) :\n  ";
    for (int i = 0; i <= 15; ++i) {
        std::cout << M::fibonacci(i);
        if (i < 15) std::cout << ", ";
    }
    std::cout << "\n";

    // Nombres premiers (crible partiel)
    std::cout << "\nNombres premiers ≤ 50 : ";
    for (int n = 2; n <= 50; ++n) {
        if (M::est_premier(n)) std::cout << n << " ";
    }
    std::cout << "\n";

    // PGCD et PPCM
    std::cout << "\nPGCD / PPCM :\n";
    std::vector<std::pair<int,int>> paires{{12,8},{35,49},{100,75},{17,13}};
    for (const auto& [a, b] : paires) {
        std::cout << "  pgcd(" << a << "," << b << ")=" << M::pgcd(a, b)
                  << ", ppcm=" << M::ppcm(a, b) << "\n";
    }

    // Racine de Newton vs std::sqrt
    std::cout << "\nRacine de Newton vs std::sqrt :\n";
    for (double x : {2.0, 4.0, 9.0, 100.0, 1234567.0}) {
        double approx = M::racine_newton(x);
        double exact  = std::sqrt(x);
        std::cout << "  sqrt(" << x << ") : newton=" << approx
                  << ", exact=" << exact
                  << ", diff=" << std::abs(approx - exact) << "\n";
    }

    // Exception sur argument invalide
    std::cout << "\nTest exception (factorielle(-1)) :\n";
    try {
        M::factorielle(-1);
    } catch (const std::invalid_argument& e) {
        std::cout << "  Exception : " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
// Démonstration de extern et des variables de module
// ─────────────────────────────────────────────

void demo_extern() {
    std::cout << "\n── extern et variables de module ──\n";

    // S::nb_stats_calculees est défini DANS math_module.cpp
    // Déclaré extern dans math_module.h → accessible ici
    std::cout << "NOM_MODULE = " << S::NOM_MODULE << "\n";
    std::cout << "nb_stats_calculees avant : " << S::nb_stats_calculees << "\n";

    std::vector<double> donnees{4.0, 8.0, 6.0, 5.0, 3.0, 2.0, 8.0, 9.0, 2.0, 5.0};

    double moy  = S::moyenne(donnees);
    double var  = S::variance(donnees);
    double std_ = S::ecart_type(donnees);
    double med  = S::mediane(donnees);

    std::cout << "\nStatistiques sur " << donnees.size() << " éléments :\n";
    std::cout << "  Moyenne   : " << moy  << "\n";
    std::cout << "  Variance  : " << var  << "\n";
    std::cout << "  Écart-type: " << std_ << "\n";
    std::cout << "  Médiane   : " << med  << "\n";

    std::cout << "\nnb_stats_calculees après : " << S::nb_stats_calculees << "\n";
    std::cout << "nb_appels_global Maths   : " << M::nb_appels_global << "\n";
}

// ─────────────────────────────────────────────
// Démonstration de l'ODR (One Definition Rule)
// ─────────────────────────────────────────────

void demo_odr() {
    std::cout << "\n── One Definition Rule (ODR) ──\n";

    std::cout << "ODR : Règle d'une définition unique\n";
    std::cout << "  - Chaque variable / fonction peut être DÉCLARÉE plusieurs fois\n";
    std::cout << "    (via le header inclus dans plusieurs .cpp)\n";
    std::cout << "  - Mais DÉFINIE une seule fois (dans un seul .cpp)\n";
    std::cout << "  - Exception : fonctions inline et templates (définition dans header)\n";
    std::cout << "    → le compilateur garantit qu'une seule instance est liée\n";

    // La variable inline est partagée entre tous les TU
    // Si main.cpp et math_module.cpp l'utilisaient tous les deux,
    // ce serait le MÊME objet (pas de duplicate)
    std::cout << "\n  nb_appels_global (inline) = " << M::nb_appels_global
              << " (même objet dans tous les TU)\n";
}

// ─────────────────────────────────────────────
// Démonstration des static et des namespaces anonymes
// ─────────────────────────────────────────────

// Variable static à portée de fichier : visible UNIQUEMENT dans main.cpp
static int compteur_main = 0;

namespace {
    // Namespace anonyme : équivalent à static pour les fonctions/variables
    // Tout ici est invisible des autres TU
    void fonctionPriveeDeMMain() {
        ++compteur_main;
        // Cette fonction n'est pas accessible depuis math_module.cpp
    }
    int valeur_locale = 42;
}

void demo_static_portee() {
    std::cout << "\n── static et portée de fichier ──\n";

    fonctionPriveeDeMMain();
    fonctionPriveeDeMMain();
    fonctionPriveeDeMMain();
    std::cout << "compteur_main (static, local à main.cpp) : " << compteur_main << "\n";
    std::cout << "valeur_locale (namespace anonyme) : " << valeur_locale << "\n";

    // Nota : math_module.cpp a aussi ses propres variables static
    // (nb_factorielles, nb_fibonaccis, nb_premiers) qui sont INACCESSIBLES ici
    std::cout << "(les variables static de math_module.cpp sont inaccessibles ici)\n";
}

// ─────────────────────────────────────────────
// #pragma once — explication
// ─────────────────────────────────────────────

void demo_pragma_once() {
    std::cout << "\n── #pragma once ──\n";
    std::cout << "#pragma once : inclus une seule fois par unité de traduction\n";
    std::cout << "Équivalent à :\n";
    std::cout << "  #ifndef MATH_MODULE_H\n";
    std::cout << "  #define MATH_MODULE_H\n";
    std::cout << "  // ... contenu du header ...\n";
    std::cout << "  #endif\n";
    std::cout << "Avantage : plus concis, moins d'erreurs de nommage de garde.\n";
    std::cout << "Ici, math_module.h utilise #pragma once.\n";

    // Démonstration : même si on incluait math_module.h deux fois,
    // les définitions ne seraient pas dupliquées
    // (le préprocesseur empêche la double inclusion)
    #include "math_module.h"   // inclus une 2e fois : ignoré grâce à #pragma once
    std::cout << "Deuxième #include ignoré par #pragma once\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────

int main() {
    std::cout << "=== Chapitre 24 : Modules et Compilation Séparée ===\n";
    std::cout << std::boolalpha;

    demo_compilation_separee();
    demo_namespaces_et_inline();
    demo_maths();
    demo_extern();
    demo_odr();
    demo_static_portee();
    demo_pragma_once();

    // Afficher les stats internes à math_module.cpp
    M::afficher_stats();

    std::cout << "\n=== Fin du chapitre 24 ===\n";
    return 0;
}
