# Chapitre 8 — Tableaux et chaînes

## Table des matières
1. [Tableaux C-style](#tableaux-c-style)
2. [std::array](#stdarray)
3. [std::vector](#stdvector)
4. [std::string](#stdstring)
5. [std::string_view](#stdstring_view)
6. [Algorithmes STL sur les collections](#algorithmes-stl-sur-les-collections)

---

## Tableaux C-style

```cpp
#include <iostream>

int main() {
    // Déclaration et initialisation
    int arr[5] = {1, 2, 3, 4, 5};
    double prix[] = {1.99, 2.49, 0.99}; // taille déduite

    // Accès par indice
    arr[0] = 10;
    std::cout << arr[2] << "\n"; // 3

    // Parcours
    for (int i = 0; i < 5; i++) std::cout << arr[i] << " ";
    std::cout << "\n";

    // Taille
    int n = sizeof(arr) / sizeof(arr[0]); // 5

    // Tableaux 2D
    int mat[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            std::cout << mat[i][j] << " ";
        std::cout << "\n";
    }
}
```

> **Danger :** Pas de vérification de bornes, pas de taille stockée, décroît en pointeur lors du passage en fonction. Préférez `std::array` ou `std::vector`.

---

## std::array

Tableau de taille fixe, type sûr, avec accès par indice vérifié.

```cpp
#include <iostream>
#include <array>
#include <algorithm>

int main() {
    std::array<int, 5> arr = {5, 3, 1, 4, 2};

    // Taille connue
    std::cout << "Taille : " << arr.size() << "\n";

    // Accès sécurisé (lève std::out_of_range)
    try {
        std::cout << arr.at(10) << "\n";
    } catch (const std::out_of_range& e) {
        std::cerr << "Hors bornes : " << e.what() << "\n";
    }

    // Tri
    std::sort(arr.begin(), arr.end());
    for (int x : arr) std::cout << x << " "; // 1 2 3 4 5
    std::cout << "\n";

    // Front/back
    std::cout << "Premier : " << arr.front() << "\n";
    std::cout << "Dernier : " << arr.back() << "\n";

    // Remplir
    std::array<int, 10> zeros{};
    zeros.fill(42);
}
```

---

## std::vector

Tableau dynamique — s'agrandit automatiquement. À préférer dans la plupart des cas.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    // Création
    std::vector<int> v;
    std::vector<int> v2 = {1, 2, 3};
    std::vector<int> v3(5, 0);   // 5 zéros
    std::vector<int> v4(v2);     // copie

    // Ajout d'éléments
    v.push_back(10);
    v.push_back(20);
    v.emplace_back(30); // construit sur place (plus efficace pour objets)

    // Taille et capacité
    std::cout << "size=" << v.size() << " capacity=" << v.capacity() << "\n";

    // Réserver de la place (évite les réallocations)
    v.reserve(100);
    std::cout << "capacity après reserve=" << v.capacity() << "\n";

    // Accès
    v[0] = 100;          // pas de vérification
    v.at(1) = 200;       // avec vérification

    // Insertion et suppression
    v.insert(v.begin(), 5);             // avant le premier
    v.insert(v.begin() + 2, 15);       // à l'indice 2
    v.erase(v.begin());                 // supprimer le premier
    v.pop_back();                       // supprimer le dernier

    // Tri
    std::sort(v.begin(), v.end());
    std::sort(v.begin(), v.end(), std::greater<int>()); // décroissant

    // Recherche
    auto it = std::find(v.begin(), v.end(), 200);
    if (it != v.end()) std::cout << "Trouvé à l'indice " << (it - v.begin()) << "\n";

    // Vider
    v.clear();
    std::cout << "Vide ? " << v.empty() << "\n";

    // Redimensionner
    v.resize(10, -1); // 10 éléments, nouveaux initialisés à -1
}
```

### Invalidation des itérateurs

```cpp
std::vector<int> v = {1, 2, 3};
auto it = v.begin();  // itérateur valide
v.push_back(4);       // DANGER : peut invalider it si réallocation !
// Ne jamais utiliser it après push_back sans le recapturer
```

---

## std::string

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "Bonjour";
    std::string t("monde");

    // Concaténation
    std::string phrase = s + " " + t + "!";
    std::cout << phrase << "\n";

    // Taille
    std::cout << "Longueur : " << phrase.size() << "\n";
    std::cout << "Vide ? " << phrase.empty() << "\n";

    // Accès aux caractères
    std::cout << phrase[0] << "\n";    // B
    std::cout << phrase.front() << "\n"; // B
    std::cout << phrase.back() << "\n";  // !

    // Sous-chaîne (position, longueur)
    std::string sub = phrase.substr(8, 5); // "monde"

    // Recherche
    std::size_t pos = phrase.find("monde");
    if (pos != std::string::npos)
        std::cout << "Trouvé à " << pos << "\n";

    // Remplacement
    phrase.replace(pos, 5, "C++");
    std::cout << phrase << "\n"; // Bonjour C++!

    // Comparaison
    std::string a = "abc", b = "abd";
    std::cout << (a < b) << "\n";   // true
    std::cout << (a == "abc") << "\n"; // true

    // Conversion
    int n = 42;
    std::string ns = std::to_string(n);
    int m = std::stoi("123");
    double d = std::stod("3.14");

    // Itération
    for (char c : phrase) std::cout << c;
    std::cout << "\n";

    // Modifier
    for (char& c : phrase) c = toupper(c);
    std::cout << phrase << "\n";

    // Insertion et effacement
    phrase.insert(7, " beau ");
    phrase.erase(7, 6);
}
```

### Lire une ligne entière

```cpp
#include <iostream>
#include <string>

int main() {
    std::string ligne;
    std::cout << "Entrez une phrase : ";
    std::getline(std::cin, ligne);
    std::cout << "Vous avez tapé : " << ligne << "\n";

    // Après cin >>, vider le tampon avant getline
    int n;
    std::cin >> n;
    std::cin.ignore();  // consommer le '\n' résiduel
    std::getline(std::cin, ligne);
}
```

---

## std::string_view

C++17 : référence légère vers une chaîne (pas de copie, pas de propriété).

```cpp
#include <iostream>
#include <string_view>
#include <string>

// Accepte string, string_view, const char* — sans copie
void afficher(std::string_view sv) {
    std::cout << sv << " (taille=" << sv.size() << ")\n";
}

int main() {
    afficher("littéral");         // const char*
    afficher(std::string("obj")); // std::string
    std::string_view sv = "hello world";
    afficher(sv.substr(6, 5));   // "world" — vue, pas copie

    // DANGER : string_view ne possède pas la chaîne
    std::string_view dangereux;
    {
        std::string tmp = "temporaire";
        dangereux = tmp; // dangereux pointe vers tmp
    }
    // tmp est détruit — dangereux est un pointeur suspendu !
    // Ne jamais retourner un string_view vers une variable locale
}
```

---

## Algorithmes STL sur les collections

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

int main() {
    std::vector<int> v = {5, 3, 8, 1, 9, 2, 7};

    // Tri
    std::sort(v.begin(), v.end());

    // Min et max
    std::cout << "min=" << *std::min_element(v.begin(), v.end()) << "\n";
    std::cout << "max=" << *std::max_element(v.begin(), v.end()) << "\n";

    // Somme
    int sum = std::accumulate(v.begin(), v.end(), 0);
    std::cout << "somme=" << sum << "\n";

    // Compter
    std::cout << "nombre de pairs : "
              << std::count_if(v.begin(), v.end(), [](int x){ return x % 2 == 0; })
              << "\n";

    // Inverser
    std::reverse(v.begin(), v.end());

    // Permutation aléatoire
    // std::shuffle(v.begin(), v.end(), std::mt19937{std::random_device{}()});

    // Chaînes de caractères
    std::string s = "Bonjour le Monde";
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    std::cout << s << "\n";
}
```

---

## Récapitulatif

| Type | Taille | Accès | Ajout | Quand utiliser |
|------|--------|-------|-------|----------------|
| `T[]` | Fixe (compile) | O(1) | — | Interop C, taille petite connue |
| `std::array<T,N>` | Fixe (compile) | O(1) vérifiable | — | Taille fixe, type sûr |
| `std::vector<T>` | Dynamique | O(1) | O(1) amorti | Cas général |
| `std::string` | Dynamique | O(1) | O(1) amorti | Texte modifiable |
| `std::string_view` | Ref | O(1) | — | Lire sans copier |
