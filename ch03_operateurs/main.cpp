// ============================================================
// Chapitre 3 — Opérateurs
// Sujets : arithmétiques (+,-,*,/,%), comparaison,
//          logiques (&&,||,!), bitwise, ternaire,
//          sizeof, cast
// Compilation : g++ -std=c++20 -o ch03 main.cpp
// ============================================================

#include <iostream>
#include <bitset>   // affichage binaire
#include <cstdint>  // uint8_t ...

int main()
{
    // --------------------------------------------------------
    // 1. Opérateurs arithmétiques
    // --------------------------------------------------------
    std::cout << "=== Opérateurs arithmétiques ===\n";

    int a = 17, b = 5;

    std::cout << a << " + " << b << " = " << (a + b) << "\n"; // 22
    std::cout << a << " - " << b << " = " << (a - b) << "\n"; // 12
    std::cout << a << " * " << b << " = " << (a * b) << "\n"; // 85
    std::cout << a << " / " << b << " = " << (a / b) << "\n"; // 3  (division entière)
    std::cout << a << " % " << b << " = " << (a % b) << "\n"; // 2  (reste)

    // Division flottante
    double x = 17.0, y = 5.0;
    std::cout << x << " / " << y << " = " << (x / y) << "\n"; // 3.4

    // Opérateurs d'affectation composés
    int n = 10;
    n += 3;  std::cout << "n += 3  -> " << n << "\n"; // 13
    n -= 2;  std::cout << "n -= 2  -> " << n << "\n"; // 11
    n *= 2;  std::cout << "n *= 2  -> " << n << "\n"; // 22
    n /= 4;  std::cout << "n /= 4  -> " << n << "\n"; // 5
    n %= 3;  std::cout << "n %= 3  -> " << n << "\n"; // 2

    // Incrément / décrément
    int c = 5;
    std::cout << "c++     -> " << c++ << " (post, c=" << c << ")\n"; // affiche 5, c=6
    std::cout << "++c     -> " << ++c << " (pré,  c=" << c << ")\n"; // affiche 7, c=7
    std::cout << "c--     -> " << c-- << " (post, c=" << c << ")\n"; // affiche 7, c=6
    std::cout << "--c     -> " << --c << " (pré,  c=" << c << ")\n"; // affiche 5, c=5

    // --------------------------------------------------------
    // 2. Opérateurs de comparaison (retournent bool)
    // --------------------------------------------------------
    std::cout << "\n=== Opérateurs de comparaison ===\n";
    std::cout << std::boolalpha;

    int p = 10, q = 20;
    std::cout << p << " == " << q << " : " << (p == q) << "\n"; // false
    std::cout << p << " != " << q << " : " << (p != q) << "\n"; // true
    std::cout << p << " <  " << q << " : " << (p <  q) << "\n"; // true
    std::cout << p << " >  " << q << " : " << (p >  q) << "\n"; // false
    std::cout << p << " <= " << q << " : " << (p <= q) << "\n"; // true
    std::cout << p << " >= " << q << " : " << (p >= q) << "\n"; // false

    // Opérateur spaceship <=> (C++20) : retourne -1, 0 ou +1 (ordering)
    auto ordre = (p <=> q);
    if (ordre < 0)       std::cout << p << " est plus petit que " << q << "\n";
    else if (ordre > 0)  std::cout << p << " est plus grand que " << q << "\n";
    else                 std::cout << p << " est égal à "         << q << "\n";

    // --------------------------------------------------------
    // 3. Opérateurs logiques
    // --------------------------------------------------------
    std::cout << "\n=== Opérateurs logiques ===\n";

    bool vrai = true, faux = false;

    std::cout << "true  && true  : " << (vrai && vrai)  << "\n"; // true
    std::cout << "true  && false : " << (vrai && faux)  << "\n"; // false
    std::cout << "false || true  : " << (faux || vrai)  << "\n"; // true
    std::cout << "false || false : " << (faux || faux)  << "\n"; // false
    std::cout << "!true          : " << (!vrai)         << "\n"; // false
    std::cout << "!false         : " << (!faux)         << "\n"; // true

    // Court-circuit (short-circuit evaluation)
    // Le second opérande n'est évalué que si nécessaire.
    int valeur = 0;
    bool test = (valeur != 0) && (10 / valeur > 2); // sûr : 10/0 jamais évalué
    std::cout << "Court-circuit && : " << test << "\n";

    // --------------------------------------------------------
    // 4. Opérateurs bit à bit (bitwise)
    // --------------------------------------------------------
    std::cout << "\n=== Opérateurs bit à bit ===\n";

    uint8_t u = 0b1100'1010; // 202
    uint8_t v = 0b1010'0101; // 165

    std::cout << "u       : " << std::bitset<8>(u) << " (" << (int)u << ")\n";
    std::cout << "v       : " << std::bitset<8>(v) << " (" << (int)v << ")\n";
    std::cout << "u & v   : " << std::bitset<8>(u & v)  << " (ET bit à bit)\n";
    std::cout << "u | v   : " << std::bitset<8>(u | v)  << " (OU bit à bit)\n";
    std::cout << "u ^ v   : " << std::bitset<8>(u ^ v)  << " (XOR bit à bit)\n";
    std::cout << "~u      : " << std::bitset<8>(~u)     << " (NON bit à bit)\n";
    std::cout << "u << 2  : " << std::bitset<8>(u << 2) << " (décalage gauche)\n";
    std::cout << "u >> 2  : " << std::bitset<8>(u >> 2) << " (décalage droite)\n";

    // Cas pratique : vérifier si un bit est à 1
    uint8_t flags = 0b0000'0101;
    bool bit2_actif = (flags & (1 << 2)) != 0; // bit 2 (valeur 4)
    std::cout << std::noboolalpha;
    std::cout << "Bit 2 actif dans 0b00000101 ? " << std::boolalpha << bit2_actif << "\n";

    // --------------------------------------------------------
    // 5. Opérateur ternaire (conditionnel)
    // --------------------------------------------------------
    std::cout << "\n=== Opérateur ternaire ===\n";

    // syntaxe : condition ? valeur_si_vrai : valeur_si_faux
    int score = 75;
    std::string resultat = (score >= 60) ? "Réussi" : "Échoué";
    std::cout << "Score " << score << " : " << resultat << "\n";

    int max = (p > q) ? p : q;
    std::cout << "max(" << p << ", " << q << ") = " << max << "\n";

    // Ternaires imbriqués (à utiliser avec parcimonie)
    int note = 85;
    std::string mention = (note >= 90) ? "Très bien"
                        : (note >= 75) ? "Bien"
                        : (note >= 60) ? "Passable"
                        :                "Insuffisant";
    std::cout << "Note " << note << " -> " << mention << "\n";

    // --------------------------------------------------------
    // 6. sizeof — taille en octets d'un type ou d'une variable
    // --------------------------------------------------------
    std::cout << "\n=== sizeof ===\n";

    std::cout << "sizeof(char)        : " << sizeof(char)        << " octet(s)\n";
    std::cout << "sizeof(short)       : " << sizeof(short)       << " octet(s)\n";
    std::cout << "sizeof(int)         : " << sizeof(int)         << " octet(s)\n";
    std::cout << "sizeof(long)        : " << sizeof(long)        << " octet(s)\n";
    std::cout << "sizeof(long long)   : " << sizeof(long long)   << " octet(s)\n";
    std::cout << "sizeof(float)       : " << sizeof(float)       << " octet(s)\n";
    std::cout << "sizeof(double)      : " << sizeof(double)      << " octet(s)\n";
    std::cout << "sizeof(bool)        : " << sizeof(bool)        << " octet(s)\n";

    int tableau[10];
    std::cout << "sizeof(tableau[10]) : " << sizeof(tableau)     << " octets\n";
    std::cout << "Nombre d'éléments   : " << sizeof(tableau)/sizeof(tableau[0]) << "\n";

    // --------------------------------------------------------
    // 7. Casts explicites
    // --------------------------------------------------------
    std::cout << "\n=== Casts explicites ===\n";

    double pi = 3.14159;

    // static_cast : conversion vérifiée à la compilation
    int pi_entier = static_cast<int>(pi);
    std::cout << "static_cast<int>(3.14159)  : " << pi_entier << "\n";

    // Conversion int → char
    int    code = 65;
    char   lettre = static_cast<char>(code);
    std::cout << "static_cast<char>(65)      : " << lettre << "\n"; // 'A'

    // Conversion implicite (attention aux surprises)
    int    diviseur = 3;
    double quotient = 7 / diviseur;           // division entière !
    double quotient2 = 7.0 / diviseur;        // OK : promotion flottante
    double quotient3 = static_cast<double>(7) / diviseur; // cast explicite
    std::cout << "7 / 3 (entier)             : " << quotient  << "\n"; // 2.0
    std::cout << "7.0 / 3                    : " << quotient2 << "\n"; // 2.333...
    std::cout << "static_cast<double>(7) / 3 : " << quotient3 << "\n"; // 2.333...

    // reinterpret_cast : réinterprétation brute de bits (avancé, à éviter)
    // const_cast       : supprime le qualificatif const (très rarement justifié)

    // --------------------------------------------------------
    // 8. Priorité des opérateurs (rappel)
    // --------------------------------------------------------
    std::cout << "\n=== Priorité des opérateurs ===\n";

    // Priorité décroissante (du plus fort au plus faible) :
    // (), ++/--, unaire !, ~, sizeof, cast
    // *, /, %
    // +, -
    // <<, >>
    // <, <=, >, >=
    // ==, !=
    // &, ^, |
    // &&
    // ||
    // ?:
    // =, +=, -= ...
    // ,

    int r1 = 2 + 3 * 4;       // 14, pas 20 (* avant +)
    int r2 = (2 + 3) * 4;     // 20, parenthèses en premier
    int r3 = 8 - 3 - 2;       // 3, associativité gauche→droite
    bool r4 = 2 + 3 > 4 && 1 != 0; // true : (2+3)>4 && 1!=0

    std::cout << "2 + 3 * 4        = " << r1 << "\n";
    std::cout << "(2 + 3) * 4      = " << r2 << "\n";
    std::cout << "8 - 3 - 2        = " << r3 << "\n";
    std::cout << "2+3>4 && 1!=0    = " << r4 << "\n";

    return 0;
}
