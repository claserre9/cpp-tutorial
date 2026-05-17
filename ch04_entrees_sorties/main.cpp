// ============================================================
// Chapitre 4 — Entrées et Sorties
// Sujets : std::cin, std::cout, std::cerr,
//          formatage (setw, setprecision, fixed),
//          getline, stringstream
// Compilation : g++ -std=c++20 -o ch04 main.cpp
// ============================================================

#include <iostream>
#include <iomanip>    // setw, setprecision, fixed, left, right...
#include <sstream>    // std::stringstream, std::istringstream, std::ostringstream
#include <string>

int main()
{
    // --------------------------------------------------------
    // 1. std::cout — sortie standard
    // --------------------------------------------------------
    std::cout << "=== std::cout ===\n";

    // Opérateur << (insertion) peut être chaîné
    std::cout << "Valeur entière : " << 42 << "\n";
    std::cout << "Valeur réelle  : " << 3.14 << "\n";
    std::cout << "Booléen        : " << std::boolalpha << true << "\n";
    std::cout << std::noboolalpha; // désactiver boolalpha

    // std::endl insère '\n' ET vide le tampon (flush)
    // Préférer '\n' sauf si le flush immédiat est nécessaire
    std::cout << "Avec endl" << std::endl;
    std::cout << "Avec \\n\n";

    // --------------------------------------------------------
    // 2. std::cerr — sortie d'erreur (non tamponné)
    // --------------------------------------------------------
    std::cout << "\n=== std::cerr ===\n";

    // cerr n'est pas tamponné : les messages apparaissent immédiatement
    // Utilisé pour les messages d'erreur et de diagnostic
    std::cerr << "Message d'erreur : fichier non trouvé\n";
    std::cerr << "Attention : valeur hors plage\n";

    // std::clog est comme cerr mais tamponné
    std::clog << "Message de log (tamponné)\n";

    // --------------------------------------------------------
    // 3. Formatage avec <iomanip>
    // --------------------------------------------------------
    std::cout << "\n=== Formatage ===\n";

    // setw(n) : largeur minimale du prochain champ
    // (ne persiste pas — s'applique UNE SEULE fois)
    std::cout << "Tableau aligné à droite :\n";
    std::cout << std::right; // alignement à droite (défaut)
    std::cout << std::setw(10) << "Nom"    << std::setw(8) << "Age"  << "\n";
    std::cout << std::setw(10) << "Alice"  << std::setw(8) << 28     << "\n";
    std::cout << std::setw(10) << "Bob"    << std::setw(8) << 34     << "\n";
    std::cout << std::setw(10) << "Carole" << std::setw(8) << 22     << "\n";

    // Alignement à gauche
    std::cout << "\nTableau aligné à gauche :\n";
    std::cout << std::left;
    std::cout << std::setw(12) << "Produit" << std::setw(8) << "Prix" << "\n";
    std::cout << std::setw(12) << "Pomme"   << std::setw(8) << 1.20  << "\n";
    std::cout << std::setw(12) << "Banane"  << std::setw(8) << 0.85  << "\n";
    std::cout << std::right; // rétablir alignement droite

    // setfill(c) : caractère de remplissage (défaut : espace)
    std::cout << "\nRemplissage personnalisé :\n";
    std::cout << std::setfill('*') << std::setw(20) << "Titre" << "\n";
    std::cout << std::setfill('-') << std::setw(20) << 42      << "\n";
    std::cout << std::setfill(' '); // rétablir l'espace

    // Précision des flottants
    std::cout << "\nPrécision des flottants :\n";
    double pi = 3.14159265358979;

    // defaultfloat (par défaut) : 6 chiffres significatifs
    std::cout << "defaultfloat  : " << pi << "\n";

    // fixed : nombre fixe de décimales
    std::cout << std::fixed;
    std::cout << "fixed (6 déc) : " << pi << "\n";
    std::cout << "fixed (2 déc) : " << std::setprecision(2) << pi << "\n";
    std::cout << "fixed (10 déc): " << std::setprecision(10) << pi << "\n";

    // scientific : notation scientifique
    std::cout << std::scientific << std::setprecision(4);
    std::cout << "scientific    : " << pi << "\n";
    std::cout << "Avogadro      : " << 6.022e23 << "\n";

    // Rétablir le format par défaut
    std::cout << std::defaultfloat << std::setprecision(6);

    // Bases numériques : hex, oct, dec
    std::cout << "\nBases numériques :\n";
    int valeur = 255;
    std::cout << std::dec << "dec : " << valeur << "\n"; // 255
    std::cout << std::hex << "hex : " << valeur << "\n"; // ff
    std::cout << std::showbase;
    std::cout << std::hex << "hex (showbase) : " << valeur << "\n"; // 0xff
    std::cout << std::oct << "oct (showbase) : " << valeur << "\n"; // 0377
    std::cout << std::dec << std::noshowbase; // rétablir

    // --------------------------------------------------------
    // 4. std::cin — entrée standard
    // --------------------------------------------------------
    std::cout << "\n=== std::cin (simulation) ===\n";

    // En mode interactif normal :
    //   int age;
    //   std::cout << "Entrez votre age : ";
    //   std::cin >> age;
    //   std::cout << "Vous avez " << age << " ans.\n";
    //
    // std::cin >> ignore les espaces/newlines en tête.
    // Plusieurs valeurs sur la même ligne :
    //   int x, y;
    //   std::cin >> x >> y;
    //
    // Vérification d'erreur :
    //   if (!(std::cin >> age)) { std::cerr << "Entrée invalide\n"; }

    // Simulation avec istringstream pour l'exemple
    {
        std::string donnees = "25 3.14 Alice";
        std::istringstream iss(donnees);

        int    age;
        double prix;
        std::string nom;

        iss >> age >> prix >> nom;
        std::cout << "Simulé depuis \"" << donnees << "\" :\n";
        std::cout << "  age  = " << age  << "\n";
        std::cout << "  prix = " << prix << "\n";
        std::cout << "  nom  = " << nom  << "\n";
    }

    // --------------------------------------------------------
    // 5. std::getline — lire une ligne entière
    // --------------------------------------------------------
    std::cout << "\n=== std::getline ===\n";

    // getline lit jusqu'au '\n' (ou délimiteur spécifié), espaces inclus.
    // Attention : après std::cin >>, il reste un '\n' dans le tampon.
    // Il faut alors appeler std::cin.ignore() avant getline.

    // Simulation
    {
        std::istringstream iss("Bonjour tout le monde\nDeuxième ligne");
        std::string ligne;

        while (std::getline(iss, ligne)) {
            std::cout << "Ligne lue : [" << ligne << "]\n";
        }
    }

    // getline avec délimiteur personnalisé
    {
        std::istringstream iss("champ1:champ2:champ3");
        std::string champ;
        std::cout << "Champs séparés par ':' :\n";
        while (std::getline(iss, champ, ':')) {
            std::cout << "  [" << champ << "]\n";
        }
    }

    // --------------------------------------------------------
    // 6. std::stringstream — flux sur chaîne de caractères
    // --------------------------------------------------------
    std::cout << "\n=== std::stringstream ===\n";

    // ostringstream : écriture dans une chaîne
    {
        std::ostringstream oss;
        oss << "Résultat : " << 42 << ", Pi = " << std::fixed
            << std::setprecision(2) << 3.14159;
        std::string s = oss.str();
        std::cout << "ostringstream : " << s << "\n";
    }

    // istringstream : lecture depuis une chaîne
    {
        std::string csv = "Jean 30 1.75";
        std::istringstream iss(csv);
        std::string prenom;
        int         age;
        double      taille;
        iss >> prenom >> age >> taille;
        std::cout << "Nom=" << prenom << " Age=" << age
                  << " Taille=" << taille << "m\n";
    }

    // stringstream (lecture + écriture) : conversion int↔string
    {
        // int → string
        int nombre = 12345;
        std::stringstream ss;
        ss << nombre;
        std::string chaine = ss.str();
        std::cout << "int -> string : \"" << chaine << "\"\n";

        // string → int
        std::string s2 = "6789";
        int val;
        std::stringstream ss2(s2);
        ss2 >> val;
        std::cout << "string -> int : " << val << "\n";
    }

    // --------------------------------------------------------
    // 7. Récapitulatif des manipulateurs courants
    // --------------------------------------------------------
    std::cout << "\n=== Récapitulatif manipulateurs ===\n";
    std::cout << std::left  << std::setw(20) << "std::endl"       << "saut de ligne + flush\n";
    std::cout << std::setw(20) << "std::setw(n)"     << "largeur du prochain champ\n";
    std::cout << std::setw(20) << "std::setfill(c)"  << "caractère de remplissage\n";
    std::cout << std::setw(20) << "std::setprecision" << "précision des flottants\n";
    std::cout << std::setw(20) << "std::fixed"        << "notation décimale fixe\n";
    std::cout << std::setw(20) << "std::scientific"   << "notation scientifique\n";
    std::cout << std::setw(20) << "std::left/right"   << "alignement\n";
    std::cout << std::setw(20) << "std::boolalpha"    << "affiche true/false\n";
    std::cout << std::setw(20) << "std::hex/oct/dec"  << "base numérique\n";
    std::cout << std::setw(20) << "std::showbase"     << "préfixe 0x, 0, etc.\n";
    std::cout << std::right; // rétablir

    return 0;
}
