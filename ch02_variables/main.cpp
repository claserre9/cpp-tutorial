// ============================================================
// Chapitre 2 — Variables et types de données
// Sujets : int, double, float, char, bool, string,
//          auto, const, constexpr, narrowing conversion
// Compilation : g++ -std=c++20 -o ch02 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <limits>   // std::numeric_limits
#include <cstdint>  // int8_t, int16_t, int32_t, int64_t ...

int main()
{
    // --------------------------------------------------------
    // 1. Types entiers
    // --------------------------------------------------------
    int          a = 42;          // entier signé (généralement 32 bits)
    short        b = 1000;        // entier court (généralement 16 bits)
    long         c = 1000000L;    // entier long  (généralement 32/64 bits)
    long long    d = 9000000000LL;// entier très long (64 bits)
    unsigned int e = 42u;         // entier non signé (toujours >= 0)

    std::cout << "=== Types entiers ===\n";
    std::cout << "int          : " << a << "\n";
    std::cout << "short        : " << b << "\n";
    std::cout << "long         : " << c << "\n";
    std::cout << "long long    : " << d << "\n";
    std::cout << "unsigned int : " << e << "\n";

    // Types entiers à largeur fixe (C++11, recommandés pour la portabilité)
    int8_t  i8  = 127;
    int16_t i16 = 32767;
    int32_t i32 = 2147483647;
    int64_t i64 = 9223372036854775807LL;
    std::cout << "int8_t  : " << static_cast<int>(i8) << "\n";
    std::cout << "int64_t : " << i64 << "\n";

    // Limites des types
    std::cout << "int max : " << std::numeric_limits<int>::max() << "\n";
    std::cout << "int min : " << std::numeric_limits<int>::min() << "\n";

    // --------------------------------------------------------
    // 2. Types flottants
    // --------------------------------------------------------
    float       f   = 3.14f;           // précision simple (~7 chiffres)
    double      pi  = 3.14159265358979;// précision double (~15 chiffres)
    long double ld  = 3.14159265358979323846L; // précision étendue

    std::cout << "\n=== Types flottants ===\n";
    std::cout << "float       : " << f  << "\n";
    std::cout << "double      : " << pi << "\n";
    std::cout << "long double : " << static_cast<double>(ld) << "\n";

    // Notation scientifique
    double avogadro = 6.022e23;
    std::cout << "Avogadro    : " << avogadro << "\n";

    // --------------------------------------------------------
    // 3. Caractères
    // --------------------------------------------------------
    char lettre   = 'A';     // un seul caractère ASCII
    char newline  = '\n';    // séquence d'échappement
    int  code_ascii = lettre;// un char est un petit entier

    std::cout << "\n=== Caractères ===\n";
    std::cout << "char   : " << lettre << "\n";
    std::cout << "ASCII  : " << code_ascii << "\n";
    std::cout << "char+1 : " << static_cast<char>(lettre + 1) << "\n"; // 'B'

    // --------------------------------------------------------
    // 4. Booléens
    // --------------------------------------------------------
    bool vrai  = true;
    bool faux  = false;

    std::cout << "\n=== Booléens ===\n";
    std::cout << std::boolalpha; // affiche "true"/"false" plutôt que 1/0
    std::cout << "vrai : " << vrai << "\n";
    std::cout << "faux : " << faux << "\n";
    std::cout << std::noboolalpha; // restaure l'affichage 1/0

    // --------------------------------------------------------
    // 5. std::string
    // --------------------------------------------------------
    std::string prenom  = "Alice";
    std::string nom     = "Martin";
    std::string complet = prenom + " " + nom; // concaténation

    std::cout << "\n=== std::string ===\n";
    std::cout << "Prénom  : " << prenom  << "\n";
    std::cout << "Complet : " << complet << "\n";
    std::cout << "Longueur: " << complet.size() << " caractères\n";
    std::cout << "Majuscule 0 : " << static_cast<char>(complet[0]) << "\n";

    // --------------------------------------------------------
    // 6. auto — déduction automatique de type (C++11)
    // --------------------------------------------------------
    auto x     = 10;          // int
    auto y     = 3.14;        // double
    auto texte = std::string("auto string"); // std::string
    auto lettre2 = 'Z';       // char

    std::cout << "\n=== auto ===\n";
    std::cout << "auto int    : " << x      << "\n";
    std::cout << "auto double : " << y      << "\n";
    std::cout << "auto string : " << texte  << "\n";
    std::cout << "auto char   : " << lettre2 << "\n";

    // --------------------------------------------------------
    // 7. const — valeur immuable à l'exécution
    // --------------------------------------------------------
    const double TVA = 0.20; // ne peut plus être modifiée
    // TVA = 0.21; // ERREUR de compilation

    std::cout << "\n=== const ===\n";
    std::cout << "TVA (const) : " << TVA * 100 << " %\n";

    // --------------------------------------------------------
    // 8. constexpr — évaluation à la compilation (C++11)
    // --------------------------------------------------------
    constexpr int    TAILLE_MAX  = 100;
    constexpr double PI_APPROX   = 3.14159265358979;
    constexpr int    CARRE       = TAILLE_MAX * TAILLE_MAX; // calculé à la compil.

    std::cout << "\n=== constexpr ===\n";
    std::cout << "TAILLE_MAX : " << TAILLE_MAX << "\n";
    std::cout << "CARRE      : " << CARRE      << "\n";
    std::cout << "PI_APPROX  : " << PI_APPROX  << "\n";

    // --------------------------------------------------------
    // 9. Narrowing conversion — conversions rétrécissantes
    // --------------------------------------------------------
    // Une conversion rétrécissante peut entraîner une perte de données.
    // Toujours utiliser static_cast<> pour être explicite.

    double grand  = 9.99;
    int    tronque = static_cast<int>(grand); // troncature, pas arrondi

    int    entier  = 1000;
    short  petit   = static_cast<short>(entier); // OK ici, valeur dans la plage

    int    debordement = 300;
    // signed char va de -128 à 127 → 300 est hors plage !
    signed char sc = static_cast<signed char>(debordement); // comportement défini (modulo)

    std::cout << "\n=== Narrowing conversion ===\n";
    std::cout << "double 9.99 -> int   : " << tronque << " (troncature)\n";
    std::cout << "int 1000   -> short  : " << petit   << "\n";
    std::cout << "int 300    -> schar  : " << static_cast<int>(sc)
              << " (débordement, résultat dépend de l'implémentation)\n";

    // Initialisation par accolades (C++11) interdit les narrowings implicites :
    // int mauvais {3.7}; // ERREUR de compilation (narrowing interdit)
    int correct {42};     // OK, aucune perte
    std::cout << "Initialisation {} : " << correct << "\n";

    // --------------------------------------------------------
    // 10. Littéraux binaires, octaux et hexadécimaux (C++14 : séparateur ')
    // --------------------------------------------------------
    int bin  = 0b1010'1010; // binaire  (C++14)
    int oct  = 0755;        // octal
    int hex  = 0xFF'00'AA;  // hexadécimal (C++14)

    std::cout << "\n=== Littéraux ===\n";
    std::cout << "Binaire 0b10101010  : " << bin << "\n";
    std::cout << "Octal   0755        : " << oct << "\n";
    std::cout << "Hex     0xFF00AA    : " << hex << "\n";

    return 0;
}
