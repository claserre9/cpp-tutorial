// ============================================================
// Chapitre 6 — Boucles
// Sujets : for, while, do-while, range-for,
//          break/continue, boucles imbriquées (matrice)
// Compilation : g++ -std=c++20 -o ch06 main.cpp
// ============================================================

#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <iomanip>    // std::setfill, std::setw
#include <numeric>    // std::iota

int main()
{
    // --------------------------------------------------------
    // 1. Boucle for classique
    // --------------------------------------------------------
    std::cout << "=== Boucle for classique ===\n";

    // Syntaxe : for (init ; condition ; incrément)
    for (int i = 0; i < 5; ++i) {
        std::cout << "i = " << i << "\n";
    }

    // Décrémentation
    std::cout << "Compte à rebours : ";
    for (int i = 5; i > 0; --i) {
        std::cout << i << " ";
    }
    std::cout << "Décollage !\n";

    // Pas différent de 1
    std::cout << "Multiples de 3 : ";
    for (int i = 0; i <= 30; i += 3) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    // Plusieurs variables dans le for (C++)
    std::cout << "Deux indices : ";
    for (int i = 0, j = 10; i < j; ++i, --j) {
        std::cout << "(" << i << "," << j << ") ";
    }
    std::cout << "\n";

    // --------------------------------------------------------
    // 2. Boucle while
    // --------------------------------------------------------
    std::cout << "\n=== Boucle while ===\n";

    // Exécutée 0 ou N fois selon la condition initiale
    int n = 1;
    while (n < 100) {
        std::cout << n << " ";
        n *= 2; // doubles successifs
    }
    std::cout << "\n";

    // Algorithme d'Euclide : PGCD
    int a = 252, b = 105;
    int a0 = a, b0 = b;
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    std::cout << "PGCD(" << a0 << ", " << b0 << ") = " << a << "\n";

    // Boucle infinie avec break
    std::cout << "Boucle jusqu'à 7 : ";
    int compteur = 0;
    while (true) {
        std::cout << compteur << " ";
        ++compteur;
        if (compteur >= 8) break; // sortie explicite
    }
    std::cout << "\n";

    // --------------------------------------------------------
    // 3. Boucle do-while
    // --------------------------------------------------------
    std::cout << "\n=== Boucle do-while ===\n";

    // Le corps est exécuté AU MOINS UNE FOIS,
    // puis la condition est vérifiée.
    int valeur = 1;
    do {
        std::cout << valeur << " ";
        valeur *= 3;
    } while (valeur < 100);
    std::cout << "\n";

    // Exemple : validation d'une entrée (simulée)
    int tentative = 0;
    int motDePasse = 1234;
    int saisie;
    do {
        // Simulation : on teste plusieurs valeurs
        int candidats[] = {0000, 9999, 1234};
        saisie = candidats[tentative];
        ++tentative;
        std::cout << "Tentative " << tentative << " : " << saisie;
        if (saisie == motDePasse)
            std::cout << " -> OK\n";
        else
            std::cout << " -> Incorrect\n";
    } while (saisie != motDePasse && tentative < 3);

    // --------------------------------------------------------
    // 4. Boucle range-for (C++11) — for each
    // --------------------------------------------------------
    std::cout << "\n=== Range-for (for each) ===\n";

    // Sur tableau C-style
    int nombres[] = {10, 20, 30, 40, 50};
    std::cout << "Tableau C : ";
    for (int v : nombres) {
        std::cout << v << " ";
    }
    std::cout << "\n";

    // Sur std::array
    std::array<std::string, 4> fruits = {"pomme", "banane", "cerise", "datte"};
    std::cout << "std::array : ";
    for (const std::string& f : fruits) { // const ref : évite la copie
        std::cout << f << " ";
    }
    std::cout << "\n";

    // Sur std::vector
    std::vector<double> prix = {9.99, 14.50, 3.75, 22.00};
    double total = 0.0;
    for (double p : prix) {
        total += p;
    }
    std::cout << "Total panier : " << total << " €\n";

    // Modification en place (référence non-const)
    std::vector<int> v = {1, 2, 3, 4, 5};
    for (int& elem : v) {
        elem *= elem; // mise au carré
    }
    std::cout << "Carrés : ";
    for (int elem : v) std::cout << elem << " ";
    std::cout << "\n";

    // Sur std::string (caractère par caractère)
    std::string message = "Bonjour";
    std::cout << "Caractères : ";
    for (char c : message) std::cout << c << "-";
    std::cout << "\n";

    // auto& dans un range-for
    std::vector<std::string> mots = {"Hello", "World", "C++"};
    for (const auto& mot : mots) {
        std::cout << "[" << mot << "] ";
    }
    std::cout << "\n";

    // --------------------------------------------------------
    // 5. break et continue
    // --------------------------------------------------------
    std::cout << "\n=== break et continue ===\n";

    // break : sort immédiatement de la boucle courante
    std::cout << "Cherche premier diviseur de 91 > 1 : ";
    for (int i = 2; i <= 91; ++i) {
        if (91 % i == 0) {
            std::cout << i << "\n";
            break; // sort dès qu'on trouve
        }
    }

    // continue : passe à l'itération suivante (skip)
    std::cout << "Nombres de 1 à 20 non divisibles par 3 : ";
    for (int i = 1; i <= 20; ++i) {
        if (i % 3 == 0) continue; // ignore les multiples de 3
        std::cout << i << " ";
    }
    std::cout << "\n";

    // --------------------------------------------------------
    // 6. Boucles imbriquées — exemple avec une matrice
    // --------------------------------------------------------
    std::cout << "\n=== Boucles imbriquées — Matrice ===\n";

    // Déclaration d'une matrice 4x4
    const int LIGNES = 4;
    const int COLS   = 4;
    int matrice[LIGNES][COLS];

    // Remplissage : matrice[i][j] = i*10 + j
    for (int i = 0; i < LIGNES; ++i) {
        for (int j = 0; j < COLS; ++j) {
            matrice[i][j] = i * 10 + j;
        }
    }

    // Affichage formaté
    std::cout << "Matrice 4x4 :\n";
    for (int i = 0; i < LIGNES; ++i) {
        for (int j = 0; j < COLS; ++j) {
            std::cout << std::setfill(' '); // pas de setfill sans <iomanip>
            // Simple alignement manuel
            if (matrice[i][j] < 10) std::cout << " ";
            std::cout << matrice[i][j] << " ";
        }
        std::cout << "\n";
    }

    // Calcul de la trace (somme des éléments diagonaux)
    int trace = 0;
    for (int i = 0; i < LIGNES; ++i) {
        trace += matrice[i][i];
    }
    std::cout << "Trace = " << trace << "\n";

    // Table de multiplication
    std::cout << "\nTable de multiplication (1-6) :\n";
    std::cout << "   ";
    for (int j = 1; j <= 6; ++j) std::cout << "  " << j;
    std::cout << "\n";
    for (int i = 1; i <= 6; ++i) {
        std::cout << " " << i << " ";
        for (int j = 1; j <= 6; ++j) {
            int prod = i * j;
            if (prod < 10) std::cout << "  " << prod;
            else           std::cout << " "  << prod;
        }
        std::cout << "\n";
    }

    // Recherche dans la matrice avec break sur boucle externe
    // (utiliser un flag ou goto/lambda — ici flag)
    std::cout << "\nRecherche de 23 dans la matrice :\n";
    bool trouve = false;
    int li = -1, col = -1;
    for (int i = 0; i < LIGNES && !trouve; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (matrice[i][j] == 23) {
                li = i; col = j;
                trouve = true;
                break; // sort de la boucle interne
            }
        }
    }
    if (trouve)
        std::cout << "Trouvé en [" << li << "][" << col << "]\n";
    else
        std::cout << "Non trouvé\n";

    // --------------------------------------------------------
    // 7. Motifs avec boucles imbriquées
    // --------------------------------------------------------
    std::cout << "\n=== Motifs ===\n";

    // Triangle de Pascal simplifié (triangle d'étoiles)
    std::cout << "Triangle :\n";
    for (int i = 1; i <= 5; ++i) {
        for (int j = 0; j < i; ++j) {
            std::cout << "* ";
        }
        std::cout << "\n";
    }

    // Losange simple
    std::cout << "\nLosange (n=5) :\n";
    int taille = 5;
    for (int i = 1; i <= taille; i += 2) {
        // Espaces de début
        for (int s = 0; s < (taille - i) / 2; ++s) std::cout << " ";
        // Étoiles
        for (int e = 0; e < i; ++e) std::cout << "*";
        std::cout << "\n";
    }
    for (int i = taille - 2; i >= 1; i -= 2) {
        for (int s = 0; s < (taille - i) / 2; ++s) std::cout << " ";
        for (int e = 0; e < i; ++e) std::cout << "*";
        std::cout << "\n";
    }

    return 0;
}
