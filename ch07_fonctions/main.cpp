// ============================================================
// Chapitre 7 — Fonctions
// Sujets : déclaration/définition, paramètres par valeur/
//          référence/const-ref, valeur par défaut, surcharge,
//          récursion (fibonacci), inline
// Compilation : g++ -std=c++20 -o ch07 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <cmath>      // std::sqrt

// ============================================================
// 1. Déclarations (prototypes) — permettent d'utiliser les
//    fonctions avant leur définition complète
// ============================================================
int    addition(int a, int b);
double aireCercle(double rayon);
void   afficherVecteur(const std::vector<int>& v);
void   echanger(int& a, int& b);
int    fibonacci(int n);
double puissance(double base, int exposant = 2); // valeur par défaut

// ============================================================
// 2. Fonctions simples (passage par valeur)
// ============================================================

// Les paramètres sont des COPIES : modifier a ou b n'affecte pas l'appelant
int addition(int a, int b)
{
    return a + b;
}

double aireCercle(double rayon)
{
    constexpr double PI = 3.14159265358979;
    return PI * rayon * rayon;
}

// Fonction void : pas de valeur de retour
void direBonjour(const std::string& prenom)
{
    std::cout << "Bonjour, " << prenom << " !\n";
}

// ============================================================
// 3. Passage par référence — la fonction peut modifier l'original
// ============================================================

void echanger(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    // Les variables de l'appelant sont modifiées directement
}

void incrementer(int& valeur, int pas = 1)
{
    valeur += pas;
}

// ============================================================
// 4. Passage par const-référence — lecture sans copie
// ============================================================

// Efficace pour les gros objets : pas de copie, pas de modification
void afficherVecteur(const std::vector<int>& v)
{
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) std::cout << ", ";
    }
    std::cout << "]";
}

double sommeVecteur(const std::vector<double>& v)
{
    double somme = 0.0;
    for (double x : v) somme += x;
    return somme;
}

// ============================================================
// 5. Valeur par défaut
// ============================================================

// Les paramètres avec valeur par défaut doivent être en DERNIER
double puissance(double base, int exposant)
{
    double resultat = 1.0;
    for (int i = 0; i < exposant; ++i) resultat *= base;
    return resultat;
}

void afficherSeparateur(char c = '-', int longueur = 40)
{
    for (int i = 0; i < longueur; ++i) std::cout << c;
    std::cout << "\n";
}

// ============================================================
// 6. Surcharge de fonctions (overloading)
//    Même nom, signatures différentes
// ============================================================

// Surcharge sur le type des paramètres
int    maximum(int a, int b)    { return (a > b) ? a : b; }
double maximum(double a, double b) { return (a > b) ? a : b; }
int    maximum(int a, int b, int c) { return maximum(maximum(a, b), c); }

// Surcharge pour afficher différents types
void afficher(int n)         { std::cout << "int    : " << n        << "\n"; }
void afficher(double d)      { std::cout << "double : " << d        << "\n"; }
void afficher(const std::string& s) { std::cout << "string : " << s << "\n"; }
void afficher(bool b)        { std::cout << "bool   : " << std::boolalpha << b << "\n"; }

// ============================================================
// 7. Récursion — Fibonacci
// ============================================================

// Fibonacci récursif naïf : fib(n) = fib(n-1) + fib(n-2)
// Complexité exponentielle — uniquement pour illustration
int fibonacci(int n)
{
    if (n <= 0) return 0; // cas de base
    if (n == 1) return 1; // cas de base
    return fibonacci(n - 1) + fibonacci(n - 2); // appel récursif
}

// Fibonacci itératif (efficace, O(n))
long long fibonacciIteratif(int n)
{
    if (n <= 0) return 0;
    if (n == 1) return 1;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        long long temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

// Factorielle récursive
long long factorielle(int n)
{
    if (n <= 1) return 1;           // cas de base
    return n * factorielle(n - 1); // cas récursif
}

// Puissance récursive (diviser pour régner, O(log n))
double puissanceRapide(double base, int exp)
{
    if (exp == 0) return 1.0;
    if (exp % 2 == 0) {
        double demi = puissanceRapide(base, exp / 2);
        return demi * demi;
    }
    return base * puissanceRapide(base, exp - 1);
}

// ============================================================
// 8. inline — suggestion au compilateur de substituer l'appel
// ============================================================

// Le compilateur peut choisir d'ignorer la suggestion
inline double carre(double x) { return x * x; }
inline double cube(double x)  { return x * x * x; }

// En C++20, les fonctions très courtes sont souvent inlinées automatiquement
inline bool estPair(int n) { return n % 2 == 0; }

// ============================================================
// 9. Pointeur de fonction — pour aller plus loin
// ============================================================

// Un pointeur de fonction pointe vers une fonction
int appliquer(int a, int b, int (*operation)(int, int))
{
    return operation(a, b);
}

int multiplier(int a, int b) { return a * b; }
int soustraire(int a, int b) { return a - b; }

// ============================================================
// main
// ============================================================
int main()
{
    // --------------------------------------------------------
    // 1. Fonctions simples
    // --------------------------------------------------------
    std::cout << "=== Fonctions simples ===\n";

    std::cout << "3 + 4 = " << addition(3, 4) << "\n";
    std::cout << "Aire cercle (r=5) = " << aireCercle(5.0) << "\n";
    direBonjour("Alice");
    direBonjour("Bob");

    // --------------------------------------------------------
    // 2. Passage par valeur (copie)
    // --------------------------------------------------------
    std::cout << "\n=== Passage par valeur ===\n";

    int original = 42;
    // La fonction reçoit une copie — original inchangé
    int copie = original;
    copie += 100;
    std::cout << "original=" << original << " copie=" << copie << "\n";

    // --------------------------------------------------------
    // 3. Passage par référence
    // --------------------------------------------------------
    std::cout << "\n=== Passage par référence ===\n";

    int x = 10, y = 25;
    std::cout << "Avant : x=" << x << " y=" << y << "\n";
    echanger(x, y);
    std::cout << "Après echanger : x=" << x << " y=" << y << "\n";

    int compteur = 0;
    incrementer(compteur);      // pas=1 par défaut
    incrementer(compteur);
    incrementer(compteur, 5);   // pas=5
    std::cout << "compteur = " << compteur << "\n"; // 7

    // --------------------------------------------------------
    // 4. Passage par const-référence
    // --------------------------------------------------------
    std::cout << "\n=== Passage par const-référence ===\n";

    std::vector<int>    entiers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<double> reels   = {1.1, 2.2, 3.3, 4.4, 5.5};

    std::cout << "Vecteur : "; afficherVecteur(entiers); std::cout << "\n";
    std::cout << "Somme doubles : " << sommeVecteur(reels) << "\n";

    // --------------------------------------------------------
    // 5. Valeurs par défaut
    // --------------------------------------------------------
    std::cout << "\n=== Valeurs par défaut ===\n";

    std::cout << "2^2 = " << puissance(2.0)      << "\n"; // exposant=2 par défaut
    std::cout << "2^8 = " << puissance(2.0, 8)   << "\n";
    std::cout << "3^4 = " << puissance(3.0, 4)   << "\n";

    afficherSeparateur();           // '-', 40
    afficherSeparateur('=');        // '=', 40
    afficherSeparateur('*', 20);    // '*', 20

    // --------------------------------------------------------
    // 6. Surcharge
    // --------------------------------------------------------
    std::cout << "\n=== Surcharge de fonctions ===\n";

    std::cout << "max(3,7)       = " << maximum(3, 7)         << "\n";
    std::cout << "max(3.5,2.1)   = " << maximum(3.5, 2.1)     << "\n";
    std::cout << "max(1,8,5)     = " << maximum(1, 8, 5)       << "\n";

    std::cout << "\nSurcharge afficher :\n";
    afficher(42);
    afficher(3.14);
    afficher(std::string("Bonjour"));
    afficher(true);

    // --------------------------------------------------------
    // 7. Récursion
    // --------------------------------------------------------
    std::cout << "\n=== Récursion — Fibonacci ===\n";

    std::cout << "Suite de Fibonacci (récursif) : ";
    for (int i = 0; i <= 10; ++i) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << "\n";

    std::cout << "Suite de Fibonacci (itératif) : ";
    for (int i = 0; i <= 15; ++i) {
        std::cout << fibonacciIteratif(i) << " ";
    }
    std::cout << "\n";

    std::cout << "\nFactorielles : ";
    for (int i = 0; i <= 10; ++i) {
        std::cout << i << "!=" << factorielle(i) << " ";
    }
    std::cout << "\n";

    std::cout << "\nPuissance rapide : 2^10 = " << puissanceRapide(2.0, 10) << "\n";
    std::cout << "Puissance rapide : 3^5  = " << puissanceRapide(3.0, 5)  << "\n";

    // --------------------------------------------------------
    // 8. inline
    // --------------------------------------------------------
    std::cout << "\n=== Fonctions inline ===\n";

    for (double v : {1.0, 2.0, 3.0, 4.0}) {
        std::cout << v << "² = " << carre(v)
                  << "  " << v << "³ = " << cube(v) << "\n";
    }

    std::cout << "6 est pair : " << std::boolalpha << estPair(6) << "\n";
    std::cout << "7 est pair : " << estPair(7)   << "\n";

    // --------------------------------------------------------
    // 9. Pointeurs de fonctions
    // --------------------------------------------------------
    std::cout << "\n=== Pointeurs de fonctions ===\n";

    // Déclaration d'un pointeur de fonction
    int (*opPtr)(int, int) = nullptr;

    opPtr = addition;
    std::cout << "addition  via pointeur : " << appliquer(10, 5, opPtr)   << "\n";

    opPtr = multiplier;
    std::cout << "multiplier via pointeur: " << appliquer(10, 5, opPtr)   << "\n";

    opPtr = soustraire;
    std::cout << "soustraire via pointeur: " << appliquer(10, 5, opPtr)   << "\n";

    // --------------------------------------------------------
    // 10. Portée et durée de vie des variables locales
    // --------------------------------------------------------
    std::cout << "\n=== Portée et durée de vie ===\n";

    {
        int local = 10;
        std::cout << "Variable locale : " << local << "\n";
    }
    // local n'existe plus ici

    // Variable statique locale : initialisée UNE SEULE FOIS, persiste
    auto compterAppels = []() -> int {
        static int count = 0;
        return ++count;
    };
    std::cout << "Appel " << compterAppels() << "\n";
    std::cout << "Appel " << compterAppels() << "\n";
    std::cout << "Appel " << compterAppels() << "\n";

    return 0;
}
