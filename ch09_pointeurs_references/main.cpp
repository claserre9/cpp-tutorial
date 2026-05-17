// ============================================================
// Chapitre 9 — Pointeurs et Références
// Sujets : pointeurs (*, &, ->, nullptr), références,
//          new/delete, new[]/delete[],
//          pointeurs vers fonctions, this
// Compilation : g++ -std=c++20 -o ch09 main.cpp
// ============================================================

#include <iostream>
#include <string>

// ============================================================
// Classes minimales pour illustrer -> et this
// ============================================================

struct Point {
    double x, y;

    // 'this' est un pointeur vers l'objet courant
    void afficher() const {
        std::cout << "Point(" << this->x << ", " << this->y << ")\n";
    }

    // Retourner *this permet le chaînage de méthodes
    Point& deplacer(double dx, double dy) {
        this->x += dx;
        this->y += dy;
        return *this;
    }

    double distanceOrigine() const {
        double dx = this->x, dy = this->y;
        // Calcul de sqrt manuellemnt pour eviter #include <cmath>
        // (sqrt n'est pas dispo sans cmath, on utilise une approche simple)
        double dist2 = dx*dx + dy*dy;
        // Newton-Raphson simplifié
        double r = dist2 / 2.0;
        for (int i = 0; i < 30 && r > 0; ++i) r = 0.5*(r + dist2/r);
        return r;
    }
};

// ============================================================
// Pointeurs vers fonctions
// ============================================================

int addition(int a, int b)      { return a + b; }
int multiplication(int a, int b){ return a * b; }
int maximum(int a, int b)       { return a > b ? a : b; }

// Fonction qui prend un pointeur de fonction en paramètre
void appliquerEtAfficher(int a, int b, int (*op)(int, int), const char* nom)
{
    std::cout << nom << "(" << a << ", " << b << ") = " << op(a, b) << "\n";
}

// ============================================================
// main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Pointeurs — concept de base
    // --------------------------------------------------------
    std::cout << "=== Pointeurs — bases ===\n";

    int valeur = 42;

    // & : opérateur d'adresse — retourne l'adresse mémoire de la variable
    int* ptr = &valeur; // ptr contient l'adresse de 'valeur'

    std::cout << "valeur       = " << valeur  << "\n";
    std::cout << "adresse (&v) = " << ptr     << "\n"; // adresse hexadécimale
    std::cout << "*ptr         = " << *ptr    << "\n"; // déréférencement : la valeur

    // Modifier via le pointeur
    *ptr = 100;
    std::cout << "Après *ptr=100 : valeur=" << valeur << "\n";

    // Pointeur nul — nullptr (C++11, remplace NULL et 0)
    int* ptrNul = nullptr;
    std::cout << "ptrNul == nullptr : " << std::boolalpha << (ptrNul == nullptr) << "\n";

    // Toujours vérifier avant de déréférencer
    if (ptrNul != nullptr) {
        std::cout << "Valeur : " << *ptrNul << "\n";
    } else {
        std::cout << "Pointeur nul — déréférencement impossible\n";
    }

    // --------------------------------------------------------
    // 2. Arithmétique des pointeurs
    // --------------------------------------------------------
    std::cout << "\n=== Arithmétique des pointeurs ===\n";

    int tab[] = {10, 20, 30, 40, 50};
    int* p = tab; // p pointe vers tab[0]

    std::cout << "p[0] = " << p[0] << "  *p = " << *p << "\n";
    std::cout << "p[1] = " << p[1] << "  *(p+1) = " << *(p+1) << "\n";

    // Parcours par arithmétique de pointeur
    std::cout << "Tableau via ptr : ";
    for (int* q = tab; q < tab + 5; ++q) {
        std::cout << *q << " ";
    }
    std::cout << "\n";

    // Différence de pointeurs = nombre d'éléments entre eux
    int* debut = tab;
    int* fin   = tab + 5;
    std::ptrdiff_t dist = fin - debut;
    std::cout << "Distance début-fin = " << dist << "\n";

    // --------------------------------------------------------
    // 3. Pointeurs et const
    // --------------------------------------------------------
    std::cout << "\n=== Pointeurs et const ===\n";

    int a = 10, b2 = 20;

    // Pointeur vers const : on ne peut pas modifier *p via ce pointeur
    const int* pConstVal = &a;
    // *pConstVal = 99; // ERREUR : la valeur est const
    pConstVal = &b2;    // OK : on peut changer où pointe le pointeur
    std::cout << "*pConstVal = " << *pConstVal << "\n";

    // Pointeur const : le pointeur lui-même ne peut pas changer
    int* const pConstPtr = &a;
    *pConstPtr = 99;   // OK : on peut modifier la valeur
    // pConstPtr = &b; // ERREUR : le pointeur ne peut pas changer
    std::cout << "a après *pConstPtr=99 : " << a << "\n";

    // Pointeur const vers const : rien ne peut changer
    const int* const pCC = &a;
    std::cout << "*pCC = " << *pCC << "\n";

    // --------------------------------------------------------
    // 4. Références
    // --------------------------------------------------------
    std::cout << "\n=== Références ===\n";

    int original = 42;
    int& ref = original; // ref EST original (alias)

    std::cout << "original = " << original << "\n";
    std::cout << "ref      = " << ref      << "\n";
    std::cout << "Même adresse ? " << (&original == &ref) << "\n"; // true

    ref = 99; // modifie original
    std::cout << "Après ref=99 : original=" << original << "\n";

    // Référence constante (const ref)
    const int& cref = original;
    std::cout << "cref = " << cref << "\n";
    // cref = 0; // ERREUR

    // Référence sur une temporaire (const ref uniquement, durée prolongée)
    const int& refTemp = 2 + 3; // la valeur 5 reste en vie le temps de refTemp
    std::cout << "refTemp = " << refTemp << "\n";

    // Différences pointeurs / références :
    // - une référence DOIT être initialisée
    // - une référence ne peut pas être réassignée pour pointer ailleurs
    // - les références n'ont pas de valeur "nulle"
    // - syntaxe plus propre que les pointeurs pour la plupart des usages

    // --------------------------------------------------------
    // 5. new / delete — allocation dynamique
    // --------------------------------------------------------
    std::cout << "\n=== new / delete ===\n";

    // Allocation d'un seul entier sur le tas (heap)
    int* dynInt = new int(42);
    std::cout << "*dynInt = " << *dynInt << "\n";
    *dynInt = 100;
    std::cout << "*dynInt modifié = " << *dynInt << "\n";
    delete dynInt;    // libération obligatoire
    dynInt = nullptr; // bonne pratique : évite le dangling pointer

    // Allocation d'un objet
    Point* dynPoint = new Point{3.0, 4.0};
    std::cout << "dynPoint : ";
    dynPoint->afficher(); // opérateur -> : équivalent à (*dynPoint).afficher()
    std::cout << "Distance origine = " << dynPoint->distanceOrigine() << "\n";
    delete dynPoint;
    dynPoint = nullptr;

    // --------------------------------------------------------
    // 6. new[] / delete[] — tableaux dynamiques
    // --------------------------------------------------------
    std::cout << "\n=== new[] / delete[] ===\n";

    int taille = 5;
    int* tableau = new int[taille]; // alloue 5 ints

    // Initialisation du tableau
    for (int i = 0; i < taille; ++i) {
        tableau[i] = (i + 1) * 10;
    }

    std::cout << "Tableau dynamique : ";
    for (int i = 0; i < taille; ++i) {
        std::cout << tableau[i] << " ";
    }
    std::cout << "\n";

    delete[] tableau; // IMPORTANT : delete[] pour un tableau (pas delete)
    tableau = nullptr;

    // new[] avec valeur par défaut : new int[5]() initialise à 0
    double* darray = new double[4]();
    std::cout << "Tableau zéro-initialisé : ";
    for (int i = 0; i < 4; ++i) std::cout << darray[i] << " ";
    std::cout << "\n";
    delete[] darray;

    // --------------------------------------------------------
    // 7. Opérateur -> et this
    // --------------------------------------------------------
    std::cout << "\n=== Opérateur -> et this ===\n";

    // Via valeur (pas de pointeur)
    Point p1{1.0, 2.0};
    p1.afficher();

    // Via pointeur (opérateur ->)
    Point* pp = &p1;
    pp->afficher(); // équivalent à (*pp).afficher()
    pp->deplacer(1.5, 2.5).afficher(); // chaînage grâce à return *this

    // Allocation dynamique + ->
    Point* p2 = new Point{0.0, 0.0};
    p2->deplacer(3.0, 4.0);
    std::cout << "Distance : " << p2->distanceOrigine() << "\n"; // 5.0
    delete p2;

    // --------------------------------------------------------
    // 8. Pointeurs vers fonctions
    // --------------------------------------------------------
    std::cout << "\n=== Pointeurs vers fonctions ===\n";

    // Déclaration : type_retour (*nom)(paramètres)
    int (*opPtr)(int, int) = nullptr;

    // Affectation et appel
    opPtr = addition;
    std::cout << "addition(3, 4) = " << opPtr(3, 4) << "\n";

    opPtr = multiplication;
    std::cout << "multiplication(3, 4) = " << opPtr(3, 4) << "\n";

    // Tableau de pointeurs de fonctions
    int (*ops[])(int, int) = {addition, multiplication, maximum};
    const char* noms[]     = {"addition", "multiplication", "maximum"};

    for (int i = 0; i < 3; ++i) {
        appliquerEtAfficher(6, 7, ops[i], noms[i]);
    }

    // Pointeur vers fonction passé en paramètre
    appliquerEtAfficher(10, 3, addition,       "addition");
    appliquerEtAfficher(10, 3, multiplication, "multiplication");

    // --------------------------------------------------------
    // 9. Double pointeur (pointeur de pointeur)
    // --------------------------------------------------------
    std::cout << "\n=== Double pointeur ===\n";

    int x2   = 42;
    int*  p_x  = &x2;
    int** pp_x = &p_x;  // pointeur vers le pointeur

    std::cout << "x2    = " << x2    << "\n";
    std::cout << "*p_x  = " << *p_x  << "\n";
    std::cout << "**pp_x = " << **pp_x << "\n"; // double déréférencement

    **pp_x = 99;
    std::cout << "Après **pp_x=99 : x2=" << x2 << "\n";

    // --------------------------------------------------------
    // 10. Résumé des bonnes pratiques
    // --------------------------------------------------------
    std::cout << "\n=== Bonnes pratiques ===\n";
    std::cout << "1. Toujours initialiser les pointeurs (nullptr si pas encore de cible)\n";
    std::cout << "2. Vérifier != nullptr avant de déréférencer\n";
    std::cout << "3. delete → nullptr après libération (évite dangling pointer)\n";
    std::cout << "4. Utiliser new[]/delete[] ensemble (jamais delete sur new[])\n";
    std::cout << "5. Préférer les smart pointers (ch19) en C++ moderne\n";
    std::cout << "6. Préférer les références aux pointeurs quand possible\n";

    return 0;
}
