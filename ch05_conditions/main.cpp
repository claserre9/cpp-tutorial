// ============================================================
// Chapitre 5 — Conditions
// Sujets : if/else if/else, switch/case,
//          if constexpr (C++17), structured bindings
// Compilation : g++ -std=c++20 -o ch05 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <tuple>      // std::tuple, std::make_tuple
#include <utility>    // std::pair, std::make_pair

// --------------------------------------------------------
// Fonctions utilitaires pour les exemples
// --------------------------------------------------------

// Retourne une paire {quotient, reste}
std::pair<int,int> divisionEuclidienne(int a, int b)
{
    return {a / b, a % b};
}

// Retourne un tuple {min, max, somme}
std::tuple<int,int,int> analyser(int x, int y, int z)
{
    int mn  = x < y ? (x < z ? x : z) : (y < z ? y : z);
    int mx  = x > y ? (x > z ? x : z) : (y > z ? y : z);
    int som = x + y + z;
    return {mn, mx, som};
}

// Fonction template pour illustrer if constexpr
template<typename T>
std::string typeDescription()
{
    // if constexpr : condition évaluée À LA COMPILATION
    // Seul le bloc vrai est instancié (l'autre est ignoré)
    if constexpr (std::is_integral_v<T>)
        return "type entier";
    else if constexpr (std::is_floating_point_v<T>)
        return "type flottant";
    else
        return "autre type";
}

int main()
{
    // --------------------------------------------------------
    // 1. if / else if / else
    // --------------------------------------------------------
    std::cout << "=== if / else if / else ===\n";

    int note = 72;

    if (note >= 90) {
        std::cout << "Mention : Très bien\n";
    } else if (note >= 75) {
        std::cout << "Mention : Bien\n";
    } else if (note >= 60) {
        std::cout << "Mention : Passable\n";
    } else if (note >= 0) {
        std::cout << "Mention : Insuffisant\n";
    } else {
        std::cout << "Note invalide\n";
    }

    // if avec initialisation (C++17) — portée limitée au bloc
    if (int reste = note % 10; reste >= 5) {
        std::cout << "Arrondissable au dessus (reste=" << reste << ")\n";
    } else {
        std::cout << "Pas arrondi (reste=" << reste << ")\n";
    }

    // Conditions composées
    int age = 25;
    bool aPermis = true;

    if (age >= 18 && aPermis) {
        std::cout << "Peut conduire\n";
    }
    if (age < 16 || !aPermis) {
        std::cout << "Ne peut pas conduire\n";
    } else {
        std::cout << "Conduite possible sous conditions\n";
    }

    // Comparaison de chaînes
    std::string motdepasse = "secret123";
    if (motdepasse == "secret123") {
        std::cout << "Mot de passe correct\n";
    } else {
        std::cout << "Mot de passe incorrect\n";
    }

    // --------------------------------------------------------
    // 2. switch / case
    // --------------------------------------------------------
    std::cout << "\n=== switch / case ===\n";

    // switch fonctionne uniquement avec des types entiers et énumérations
    int jour = 3; // 1=Lundi, 2=Mardi, ...

    switch (jour) {
        case 1:
            std::cout << "Lundi\n";
            break;
        case 2:
            std::cout << "Mardi\n";
            break;
        case 3:
            std::cout << "Mercredi\n";
            break;
        case 4:
            std::cout << "Jeudi\n";
            break;
        case 5:
            std::cout << "Vendredi\n";
            break;
        case 6:
        case 7:
            // Regroupement de cas (fall-through intentionnel)
            std::cout << "Week-end !\n";
            break;
        default:
            std::cout << "Jour invalide\n";
            break;
    }

    // switch sur char
    char operation = '+';
    int x = 10, y = 4;

    switch (operation) {
        case '+':
            std::cout << x << " + " << y << " = " << (x + y) << "\n";
            break;
        case '-':
            std::cout << x << " - " << y << " = " << (x - y) << "\n";
            break;
        case '*':
            std::cout << x << " * " << y << " = " << (x * y) << "\n";
            break;
        case '/':
            if (y != 0)
                std::cout << x << " / " << y << " = " << (x / y) << "\n";
            else
                std::cerr << "Division par zéro!\n";
            break;
        default:
            std::cerr << "Opération inconnue: " << operation << "\n";
    }

    // switch avec initialisation (C++17)
    switch (int val = note / 10; val) {
        case 10:
        case 9:  std::cout << "Note " << note << " : A\n"; break;
        case 8:  std::cout << "Note " << note << " : B\n"; break;
        case 7:  std::cout << "Note " << note << " : C\n"; break;
        case 6:  std::cout << "Note " << note << " : D\n"; break;
        default: std::cout << "Note " << note << " : F\n"; break;
    }

    // Fall-through intentionnel avec [[fallthrough]] (C++17)
    int niveau = 2;
    std::cout << "Accès niveau " << niveau << " : ";
    switch (niveau) {
        case 3:
            std::cout << "[admin] ";
            [[fallthrough]]; // indique au compilateur que c'est voulu
        case 2:
            std::cout << "[moderateur] ";
            [[fallthrough]];
        case 1:
            std::cout << "[utilisateur]\n";
            break;
        default:
            std::cout << "aucun accès\n";
    }

    // --------------------------------------------------------
    // 3. if constexpr (C++17) — condition à la compilation
    // --------------------------------------------------------
    std::cout << "\n=== if constexpr ===\n";

    std::cout << "int         : " << typeDescription<int>()         << "\n";
    std::cout << "double      : " << typeDescription<double>()      << "\n";
    std::cout << "std::string : " << typeDescription<std::string>() << "\n";

    // if constexpr avec constexpr variable locale
    constexpr bool MODE_DEBUG = false;
    if constexpr (MODE_DEBUG) {
        std::cout << "[DEBUG] Ce message n'apparaît pas en production\n";
    } else {
        std::cout << "Mode production activé\n";
    }

    // --------------------------------------------------------
    // 4. Structured bindings (C++17) avec conditions
    // --------------------------------------------------------
    std::cout << "\n=== Structured bindings ===\n";

    // Déstructuration d'une paire
    auto [quotient, reste] = divisionEuclidienne(17, 5);
    std::cout << "17 / 5 = " << quotient << " reste " << reste << "\n";

    if (auto [q, r] = divisionEuclidienne(100, 7); r == 0) {
        std::cout << "100 est divisible par 7\n";
    } else {
        std::cout << "100 / 7 = " << q << " (reste " << r << ")\n";
    }

    // Déstructuration d'un tuple
    auto [mn, mx, somme] = analyser(4, 9, 2);
    std::cout << "min=" << mn << " max=" << mx << " somme=" << somme << "\n";

    // Déstructuration dans un range-for sur tableau de paires
    std::pair<std::string, int> capitales[] = {
        {"Paris",    2161},
        {"Londres",  8982},
        {"Berlin",   3645}
    };

    std::cout << "\nCapitales européennes :\n";
    for (const auto& [ville, population] : capitales) {
        std::cout << "  " << ville << " : " << population << " milliers d'hab.\n";
    }

    // --------------------------------------------------------
    // 5. Opérateur conditionnel ternaire (rappel)
    // --------------------------------------------------------
    std::cout << "\n=== Opérateur ternaire ===\n";

    int temperature = 18;
    std::string conseil = (temperature >= 20) ? "Mettez un t-shirt"
                                              : "Prenez une veste";
    std::cout << temperature << "°C -> " << conseil << "\n";

    // Ternaire dans une expression
    for (int i = 1; i <= 5; ++i) {
        std::cout << i << " est " << (i % 2 == 0 ? "pair" : "impair") << "\n";
    }

    return 0;
}
