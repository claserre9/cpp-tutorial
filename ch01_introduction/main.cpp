// ============================================================
// Chapitre 1 — Introduction au C++
// Sujets : Hello World, std::cout, commentaires,
//          structure d'un programme C++
// Compilation : g++ -std=c++20 -o ch01 main.cpp
// ============================================================

// Les directives #include importent des bibliothèques standard.
// <iostream> fournit les flux d'entrée/sortie (cin, cout, cerr).
#include <iostream>

// <string> fournit la classe std::string.
#include <string>

// Commentaire sur une seule ligne (style C++)

/*
   Commentaire sur
   plusieurs lignes
   (style C)
*/

/**
 * Commentaire de documentation (style Doxygen).
 * @brief Point d'entrée du programme.
 * @return 0 si le programme se termine normalement.
 */
int main()
{
    // --- Structure minimale d'un programme C++ ---
    // Tout programme C++ doit posséder une fonction main().
    // Elle retourne un entier : 0 signifie « succès ».

    // std::cout : flux de sortie standard (console)
    // <<         : opérateur d'insertion
    // std::endl  : insère un saut de ligne ET vide le tampon
    // "\n"       : saut de ligne (plus rapide, sans vider le tampon)
    std::cout << "Bonjour, monde !" << std::endl;

    // Plusieurs insertions peuvent être chaînées
    std::cout << "Bienvenue " << "dans le tutoriel C++ !" << "\n";

    // Affichage de différents types directement
    std::cout << "L'année courante : " << 2024 << "\n";
    std::cout << "Pi approximé    : " << 3.14159 << "\n";
    std::cout << "Vrai ou faux ?   " << true << "\n"; // affiche 1

    // --- Utilisation de std::string ---
    std::string langage = "C++";
    std::cout << "Langage de programmation : " << langage << "\n";

    // --- Séquences d'échappement courantes ---
    std::cout << "Tabulation :\tvaleur\n";
    std::cout << "Guillemets : \"entre guillemets\"\n";
    std::cout << "Antislash : \\\n";

    // --- Bonne pratique : utiliser '\n' plutôt que std::endl ---
    // std::endl vide le tampon (flush) à chaque appel, ce qui peut
    // ralentir les programmes affichant beaucoup de lignes.
    std::cout << "Fin du chapitre 1.\n";

    // La valeur de retour 0 indique au système d'exploitation
    // que le programme s'est terminé sans erreur.
    return 0;
}
