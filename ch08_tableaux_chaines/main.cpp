// ============================================================
// Chapitre 8 — Tableaux et Chaînes de caractères
// Sujets : tableaux C-style, std::array, std::vector,
//          std::string, std::string_view (C++17),
//          opérations sur chaînes
// Compilation : g++ -std=c++20 -o ch08 main.cpp
// ============================================================

#include <iostream>
#include <array>         // std::array
#include <vector>        // std::vector
#include <string>        // std::string
#include <string_view>   // std::string_view (C++17)
#include <algorithm>     // std::sort, std::find, std::reverse
#include <numeric>       // std::accumulate
#include <sstream>       // std::ostringstream

int main()
{
    // ========================================================
    // PARTIE 1 — TABLEAUX
    // ========================================================

    // --------------------------------------------------------
    // 1. Tableaux C-style (tableau brut)
    // --------------------------------------------------------
    std::cout << "=== Tableaux C-style ===\n";

    // Déclaration et initialisation
    int notes[5] = {18, 14, 9, 17, 12};

    // Taille : sizeof(tableau) / sizeof(élément)
    std::size_t taille = sizeof(notes) / sizeof(notes[0]);
    std::cout << "Taille : " << taille << "\n";

    // Accès par indice (commence à 0)
    std::cout << "notes[0] = " << notes[0] << "\n";
    std::cout << "notes[4] = " << notes[4] << "\n";

    // Parcours
    std::cout << "Toutes les notes : ";
    for (std::size_t i = 0; i < taille; ++i) {
        std::cout << notes[i] << " ";
    }
    std::cout << "\n";

    // Initialisation partielle (le reste est mis à 0)
    int zeros[8] = {1, 2, 3}; // {1, 2, 3, 0, 0, 0, 0, 0}
    std::cout << "Partiel : ";
    for (int v : zeros) std::cout << v << " ";
    std::cout << "\n";

    // Tableau de chars = chaîne C
    char prenom[] = "Alice"; // null-terminated : {'A','l','i','c','e','\0'}
    std::cout << "Prenom C-string : " << prenom << "\n";
    std::cout << "Longueur : " << sizeof(prenom) - 1 << " chars\n";

    // Tableau 2D C-style
    int grille[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    std::cout << "\nGrille 3x3 :\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << grille[i][j] << " ";
        }
        std::cout << "\n";
    }

    // --------------------------------------------------------
    // 2. std::array<T, N> — tableau de taille fixe moderne
    // --------------------------------------------------------
    std::cout << "\n=== std::array ===\n";

    std::array<int, 5> arr = {5, 3, 1, 4, 2};

    std::cout << "Taille : " << arr.size() << "\n";
    std::cout << "Premier : " << arr.front() << "\n";
    std::cout << "Dernier : " << arr.back()  << "\n";

    // Accès sécurisé avec .at() : lève std::out_of_range si hors plage
    std::cout << "arr.at(2) = " << arr.at(2) << "\n";

    // Tri
    std::sort(arr.begin(), arr.end());
    std::cout << "Après tri : ";
    for (int v : arr) std::cout << v << " ";
    std::cout << "\n";

    // std::array se copie par valeur
    std::array<int, 5> copie = arr;
    copie[0] = 99;
    std::cout << "arr[0]=" << arr[0] << " copie[0]=" << copie[0] << "\n";

    // Tableau 2D avec std::array
    std::array<std::array<int, 3>, 2> mat2d = {{{1, 2, 3}, {4, 5, 6}}};
    std::cout << "mat2d[1][2] = " << mat2d[1][2] << "\n";

    // --------------------------------------------------------
    // 3. std::vector<T> — tableau dynamique
    // --------------------------------------------------------
    std::cout << "\n=== std::vector ===\n";

    // Création et ajout
    std::vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    vec.push_back(40);
    vec.push_back(50);

    std::cout << "Taille : " << vec.size() << "\n";
    std::cout << "Capacité : " << vec.capacity() << "\n"; // espace alloué

    // Initialisation directe
    std::vector<double> prix = {9.99, 14.50, 3.75, 22.00, 5.49};

    // Accès
    std::cout << "vec[2] = " << vec[2] << "\n";
    std::cout << "vec.at(2) = " << vec.at(2) << "\n";

    // Insertion et suppression
    vec.insert(vec.begin() + 2, 25); // insère 25 à l'index 2
    std::cout << "Après insert(2,25) : ";
    for (int v : vec) std::cout << v << " ";
    std::cout << "\n";

    vec.erase(vec.begin() + 1); // supprime l'élément à l'index 1
    std::cout << "Après erase(1) : ";
    for (int v : vec) std::cout << v << " ";
    std::cout << "\n";

    vec.pop_back(); // supprime le dernier
    std::cout << "Après pop_back : ";
    for (int v : vec) std::cout << v << " ";
    std::cout << "\n";

    // Redimensionnement
    vec.resize(8, 0); // ajoute des 0 pour atteindre la taille 8
    std::cout << "Après resize(8,0) : ";
    for (int v : vec) std::cout << v << " ";
    std::cout << "\n";

    // Algorithmes STL sur vector
    std::vector<int> nums = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::sort(nums.begin(), nums.end());
    std::cout << "Trié : ";
    for (int v : nums) std::cout << v << " ";
    std::cout << "\n";

    auto it = std::find(nums.begin(), nums.end(), 7);
    if (it != nums.end())
        std::cout << "Trouvé 7 à l'index " << std::distance(nums.begin(), it) << "\n";

    int somme = std::accumulate(nums.begin(), nums.end(), 0);
    std::cout << "Somme = " << somme << "\n";

    // Vecteur de vecteurs (matrice dynamique)
    int lignes = 3, cols = 4;
    std::vector<std::vector<int>> mat(lignes, std::vector<int>(cols, 0));
    for (int i = 0; i < lignes; ++i)
        for (int j = 0; j < cols; ++j)
            mat[i][j] = i * cols + j;
    std::cout << "Matrice dynamique :\n";
    for (const auto& row : mat) {
        for (int v : row) std::cout << v << "\t";
        std::cout << "\n";
    }

    // ========================================================
    // PARTIE 2 — CHAÎNES DE CARACTÈRES
    // ========================================================

    // --------------------------------------------------------
    // 4. std::string — chaîne de caractères C++
    // --------------------------------------------------------
    std::cout << "\n=== std::string ===\n";

    std::string s1 = "Bonjour";
    std::string s2 = " le monde";
    std::string s3 = s1 + s2; // concaténation

    std::cout << "s3 = " << s3 << "\n";
    std::cout << "Taille : " << s3.size() << "\n"; // .length() identique
    std::cout << "Vide ? " << std::boolalpha << s3.empty() << "\n";

    // Accès aux caractères
    std::cout << "s3[0] = '" << s3[0] << "'\n";
    s3[0] = 'b'; // modifiable
    std::cout << "Après s3[0]='b' : " << s3 << "\n";

    // Sous-chaîne
    std::string sous = s3.substr(7, 7); // pos=7, longueur=7 → " le mon"
    std::cout << "substr(7,7) = \"" << sous << "\"\n";

    // Recherche
    std::string phrase = "le chat mange le poisson";
    std::size_t pos = phrase.find("le");
    std::cout << "Premier 'le' à : " << pos << "\n";

    pos = phrase.rfind("le"); // dernière occurrence
    std::cout << "Dernier 'le' à : " << pos << "\n";

    pos = phrase.find("chien");
    if (pos == std::string::npos)
        std::cout << "'chien' non trouvé\n";

    // Remplacement
    std::string modif = phrase;
    std::size_t p = modif.find("chat");
    if (p != std::string::npos)
        modif.replace(p, 4, "chien"); // remplace 4 chars par "chien"
    std::cout << "Remplacé : " << modif << "\n";

    // Insertion et suppression
    std::string test = "Hello World";
    test.insert(5, ","); // insère ',' après 'Hello'
    std::cout << "Après insert : " << test << "\n";
    test.erase(5, 1);   // supprime 1 char à la pos 5
    std::cout << "Après erase  : " << test << "\n";

    // Comparaison
    std::string a = "alpha", b = "beta";
    std::cout << "\"alpha\" < \"beta\" : " << (a < b) << "\n";
    std::cout << "a == a : " << (a == a) << "\n";

    // Conversion
    std::string numStr = std::to_string(42);
    std::cout << "to_string(42) = \"" << numStr << "\"\n";
    int val = std::stoi("123");
    std::cout << "stoi(\"123\") = " << val << "\n";
    double dval = std::stod("3.14");
    std::cout << "stod(\"3.14\") = " << dval << "\n";

    // Transformation manuelle (majuscules / minuscules)
    std::string mot = "Hello World";
    for (char& c : mot) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    std::cout << "Majuscules : " << mot << "\n";
    for (char& c : mot) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    std::cout << "Minuscules : " << mot << "\n";

    // --------------------------------------------------------
    // 5. std::string_view (C++17) — vue légère non propriétaire
    // --------------------------------------------------------
    std::cout << "\n=== std::string_view (C++17) ===\n";

    // string_view ne possède pas la chaîne, elle pointe vers une donnée existante
    // Aucune allocation mémoire → très efficace pour la lecture seule
    std::string_view sv1 = "Bonjour"; // pointeur vers le littéral
    std::string origStr = "C++ est super !";
    std::string_view sv2 = origStr;   // vue sur un std::string

    std::cout << "sv1 : " << sv1 << "  taille=" << sv1.size() << "\n";
    std::cout << "sv2 : " << sv2 << "\n";

    // Sous-vue sans allocation
    std::string_view sv3 = sv2.substr(0, 3); // "C++"
    std::cout << "sv2.substr(0,3) = \"" << sv3 << "\"\n";

    // Recherche
    auto idx = sv2.find("super");
    if (idx != std::string_view::npos)
        std::cout << "\"super\" trouvé à " << idx << "\n";

    // Passage de string_view à une fonction
    auto compter_espaces = [](std::string_view s) -> int {
        int n = 0;
        for (char c : s) if (c == ' ') ++n;
        return n;
    };
    std::cout << "Espaces dans sv2 : " << compter_espaces(sv2) << "\n";

    // Attention : ne pas retourner une string_view vers une variable locale !
    // string_view ne prolonge pas la durée de vie d'une temporaire.

    // --------------------------------------------------------
    // 6. Opérations avancées sur chaînes
    // --------------------------------------------------------
    std::cout << "\n=== Opérations avancées sur chaînes ===\n";

    // Découpage (split) manuel
    std::string csv = "Paris,Lyon,Marseille,Bordeaux,Lille";
    std::vector<std::string> villes;
    std::size_t debut = 0, fin;
    while ((fin = csv.find(',', debut)) != std::string::npos) {
        villes.push_back(csv.substr(debut, fin - debut));
        debut = fin + 1;
    }
    villes.push_back(csv.substr(debut)); // dernier champ
    std::cout << "Villes : ";
    for (const auto& v : villes) std::cout << "[" << v << "] ";
    std::cout << "\n";

    // Jointure
    std::string joint;
    for (std::size_t i = 0; i < villes.size(); ++i) {
        if (i > 0) joint += " | ";
        joint += villes[i];
    }
    std::cout << "Joint : " << joint << "\n";

    // Trim (suppression des espaces de début/fin)
    std::string padded = "   bonjour le monde   ";
    std::size_t first = padded.find_first_not_of(' ');
    std::size_t last  = padded.find_last_not_of(' ');
    std::string trimmed = (first != std::string::npos)
                        ? padded.substr(first, last - first + 1)
                        : "";
    std::cout << "Trim : \"" << trimmed << "\"\n";

    // Construction avec ostringstream
    std::ostringstream oss;
    oss << "Nom: Alice, Age: " << 30 << ", Note: " << 17.5;
    std::cout << "oss : " << oss.str() << "\n";

    return 0;
}
