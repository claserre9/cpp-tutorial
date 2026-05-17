# Chapitre 1 : Introduction au C++

## Table des matières

1. [Histoire du C++](#histoire-du-c)
2. [C++ vs C](#c-vs-c)
3. [Les compilateurs](#les-compilateurs)
4. [Environnements de développement (IDE)](#environnements-de-développement-ide)
5. [Structure d'un programme C++](#structure-dun-programme-c)
6. [Le programme Hello World expliqué](#le-programme-hello-world-expliqué)
7. [Les étapes de compilation](#les-étapes-de-compilation)
8. [Les normes du C++](#les-normes-du-c)
9. [Résumé des concepts clés](#résumé-des-concepts-clés)

---

## Histoire du C++

### Les origines

Le C++ est né dans les laboratoires Bell au début des années 1980. **Bjarne Stroustrup**, informaticien danois, cherchait un langage qui combine la puissance du C avec les mécanismes de la programmation orientée objet (POO) qu'il avait découverts dans le langage **Simula 67**.

En 1979, Stroustrup commence à travailler sur ce qui s'appelait alors **"C with Classes"** (C avec des classes). Ce projet avait pour ambition de :

- Conserver la performance et la proximité avec le matériel propres au C
- Ajouter des mécanismes d'abstraction puissants (classes, héritage)
- Permettre une meilleure organisation du code dans les grands projets

### Chronologie

| Année | Événement |
|-------|-----------|
| 1979  | Début du projet "C with Classes" par Bjarne Stroustrup |
| 1983  | Renommage en "C++" (l'opérateur ++ signifiant "version améliorée") |
| 1985  | Première édition du livre "The C++ Programming Language" |
| 1989  | C++ 2.0 — héritage multiple, classes abstraites |
| 1998  | Première norme ISO : **C++98** |
| 2003  | C++03 — corrections de bogues mineurs de C++98 |
| 2011  | Révolution : **C++11** — sémantique de déplacement, lambdas, auto... |
| 2014  | **C++14** — améliorations de C++11 |
| 2017  | **C++17** — structured bindings, if constexpr, std::optional... |
| 2020  | **C++20** — concepts, ranges, coroutines, modules |
| 2023  | **C++23** — std::print, std::expected, améliorations ranges |

> **Anecdote** : Le nom "C++" est lui-même un clin d'œil à la syntaxe C. En C, `i++` signifie "incrémenter i après usage". Ainsi, C++ est "le C, amélioré après coup" — une façon humble de dire que C++ est une évolution de C.

### L'évolution du langage

Pendant les années 1990 et 2000, C++ a acquis une réputation de langage complexe et difficile à maîtriser. La norme C++98 était déjà volumineuse, et certaines fonctionnalités (comme les templates) étaient puissantes mais ardues.

La véritable renaissance arrive avec **C++11**, qui modernise profondément le langage. Les versions suivantes (C++14, C++17, C++20, C++23) ont continué sur cette lancée, rendant le C++ moderne beaucoup plus expressif et sûr que ses versions précédentes.

---

## C++ vs C

### Similitudes

C et C++ partagent une syntaxe de base identique. La grande majorité du code C valide est aussi du C++ valide (avec quelques exceptions). Les deux langages sont :

- **Compilés** : le code source est traduit en code machine par un compilateur
- **Proches du matériel** : accès direct à la mémoire, gestion fine des ressources
- **Performants** : pas de machine virtuelle, pas de garbage collector automatique
- **Omniprésents** : systèmes d'exploitation, drivers, jeux vidéo, systèmes embarqués

### Différences fondamentales

| Fonctionnalité | C | C++ |
|---------------|---|-----|
| Programmation orientée objet | Non | Oui (classes, héritage, polymorphisme) |
| Références | Non | Oui |
| Surcharge de fonctions | Non | Oui |
| Templates (généricité) | Non | Oui |
| Exceptions | Non (setjmp/longjmp) | Oui (try/catch/throw) |
| Espaces de noms | Non | Oui (namespace) |
| `bool` natif | Non (C99 via stdbool.h) | Oui |
| `nullptr` | Non | Oui |
| Gestion automatique (RAII) | Non | Oui |
| Bibliothèque standard | Modeste (libc) | Très riche (STL) |

### Quand choisir C vs C++ ?

**Choisir C quand :**
- Développement de kernels ou de pilotes très bas niveau
- Systèmes embarqués avec contraintes mémoire extrêmes
- Portabilité maximale vers des architectures exotiques
- Interfaçage simple avec l'assembleur

**Choisir C++ quand :**
- Applications de grande taille nécessitant une bonne architecture
- Systèmes temps réel avec besoin de performance ET d'abstraction
- Jeux vidéo (Unreal Engine est en C++)
- Applications scientifiques et calcul haute performance
- Tout projet où la maintenabilité compte

> **Important** : C++ n'est pas "du C avec des classes". Le C++ moderne encourage un style de programmation très différent du C : utilisation de la STL, RAII, smart pointers, lambda, etc. Écrire du "C-style" en C++ est considéré comme une mauvaise pratique.

---

## Les compilateurs

Un compilateur est un programme qui traduit votre code source C++ en code machine exécutable par le processeur.

### g++ (GNU Compiler Collection)

`g++` est le compilateur C++ du projet GNU. Il est disponible sur Linux, macOS (via Homebrew) et Windows (via MinGW ou WSL).

```bash
# Installation sur Ubuntu/Debian
sudo apt install g++

# Vérifier la version
g++ --version
# g++ (Ubuntu 13.2.0-23ubuntu4) 13.2.0

# Compilation simple
g++ -o mon_programme mon_fichier.cpp

# Compilation avec la norme C++17
g++ -std=c++17 -o mon_programme mon_fichier.cpp

# Compilation avec avertissements (recommandé)
g++ -std=c++17 -Wall -Wextra -o mon_programme mon_fichier.cpp
```

### clang++ (LLVM)

`clang++` est le compilateur C++ du projet LLVM. Il est réputé pour ses messages d'erreur plus clairs et plus lisibles que g++.

```bash
# Installation sur Ubuntu/Debian
sudo apt install clang

# Compilation avec clang++
clang++ -std=c++17 -Wall -Wextra -o mon_programme mon_fichier.cpp

# clang++ est le compilateur par défaut sur macOS (via Xcode Command Line Tools)
```

### MSVC (Microsoft Visual C++)

MSVC est le compilateur de Microsoft, intégré à Visual Studio. C'est le compilateur standard sur Windows dans les environnements professionnels.

```bash
# En ligne de commande (depuis le Developer Command Prompt)
cl /EHsc /std:c++17 mon_fichier.cpp
```

### Comparaison des compilateurs

| Critère | g++ | clang++ | MSVC |
|---------|-----|---------|------|
| Plateforme principale | Linux | macOS / Linux | Windows |
| Messages d'erreur | Bons | Excellents | Bons |
| Optimisations | Excellentes | Excellentes | Bonnes |
| Conformité aux normes | Très bonne | Très bonne | Bonne |
| Licence | GPL | Apache/MIT | Propriétaire |

### Options de compilation importantes

```bash
# -std=c++XX : choisir la norme (c++11, c++14, c++17, c++20, c++23)
g++ -std=c++20 fichier.cpp

# -Wall : activer les avertissements courants
# -Wextra : avertissements supplémentaires
# -Wpedantic : avertissements de non-conformité stricte
g++ -Wall -Wextra -Wpedantic fichier.cpp

# -O0, -O1, -O2, -O3 : niveaux d'optimisation (0 = aucune, 3 = maximale)
g++ -O2 fichier.cpp

# -g : inclure les informations de débogage
g++ -g fichier.cpp

# -o nom : spécifier le nom de l'exécutable de sortie
g++ -o mon_app fichier.cpp

# -D : définir une macro de préprocesseur
g++ -DDEBUG -DVERSION=2 fichier.cpp
```

> **Conseil** : Pendant le développement, utilisez toujours `-Wall -Wextra`. Les avertissements du compilateur signalent souvent des bogues potentiels. Ne jamais les ignorer !

---

## Environnements de développement (IDE)

### Visual Studio Code

VS Code est un éditeur léger mais puissant, très populaire pour le C++.

**Extensions recommandées :**
- **C/C++** (Microsoft) : IntelliSense, débogage, navigation
- **C/C++ Extension Pack** : bundle d'extensions utiles
- **CMake Tools** : intégration CMake

**Configuration minimale (`.vscode/tasks.json`) :**
```json
{
    "tasks": [
        {
            "type": "cppbuild",
            "label": "Compiler C++",
            "command": "/usr/bin/g++",
            "args": [
                "-std=c++17",
                "-Wall",
                "-Wextra",
                "-g",
                "${file}",
                "-o",
                "${fileDirname}/${fileBasenameNoExtension}"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```

### Visual Studio (Windows)

L'IDE complet de Microsoft. Idéal pour les grands projets Windows. La version Community est gratuite.

- Intègre MSVC, le débogueur, le profileur
- Support natif de CMake depuis VS 2017
- IntelliSense très performant

### CLion (JetBrains)

IDE professionnel dédié au C et C++. Excellent support de CMake, refactoring puissant. Payant (avec licence gratuite pour étudiants).

### Qt Creator

IDE du framework Qt. Excellent pour le développement d'interfaces graphiques en C++. Gratuit avec la version Open Source de Qt.

### Code::Blocks

IDE léger et multi-plateforme, souvent utilisé dans les cursus universitaires. Gratuit et open source.

> **Recommandation pour débutants** : Commencez avec VS Code ou Code::Blocks. Ils sont gratuits, légers, et vous forcent à comprendre les étapes de compilation. Évitez les IDE trop automatisés au début pour bien comprendre ce qui se passe.

---

## Structure d'un programme C++

### Anatomie d'un programme minimal

```cpp
// Ceci est un commentaire sur une ligne

/*
   Ceci est un commentaire
   sur plusieurs lignes
*/

#include <iostream>   // Directive de préprocesseur : inclure la bibliothèque iostream

int main()            // Fonction principale : point d'entrée du programme
{
    // Corps de la fonction main
    std::cout << "Bonjour, monde !" << std::endl;

    return 0;         // Valeur de retour : 0 signifie "succès"
}
```

### Les directives `#include`

Les directives `#include` sont traitées par le **préprocesseur** avant la compilation. Elles incluent le contenu d'un autre fichier dans le fichier courant.

```cpp
// Inclusion d'en-têtes de la bibliothèque standard (avec <>)
#include <iostream>   // Entrées/sorties : cout, cin, cerr
#include <string>     // La classe std::string
#include <vector>     // Le conteneur std::vector
#include <algorithm>  // Algorithmes : sort, find, etc.
#include <cmath>      // Fonctions mathématiques : sqrt, pow, etc.

// Inclusion d'en-têtes locaux (avec "")
#include "mon_fichier.h"
#include "sous_dossier/autre_fichier.h"
```

### La fonction `main`

La fonction `main` est le **point d'entrée** de tout programme C++. Le système d'exploitation appelle cette fonction au démarrage du programme.

```cpp
// Forme simple (sans arguments)
int main()
{
    return 0;
}

// Forme avec arguments de ligne de commande
int main(int argc, char* argv[])
{
    // argc : nombre d'arguments (au moins 1 : le nom du programme)
    // argv : tableau de chaînes de caractères (les arguments)
    
    for (int i = 0; i < argc; ++i) {
        std::cout << "Argument " << i << " : " << argv[i] << std::endl;
    }
    
    return 0;
}
```

**Valeurs de retour de `main` :**

```cpp
return 0;   // Succès (convention universelle)
return 1;   // Erreur générique
return EXIT_SUCCESS;  // Défini dans <cstdlib>, vaut 0
return EXIT_FAILURE;  // Défini dans <cstdlib>, vaut 1 (ou autre valeur non nulle)
```

> **Note** : Depuis C++11, si vous omettez le `return` dans `main`, le compilateur ajoute implicitement `return 0`. C'est la seule fonction pour laquelle cela est vrai.

### L'espace de noms `std`

La bibliothèque standard C++ place tous ses éléments dans l'espace de noms `std` (pour "standard").

```cpp
// Option 1 : qualification complète (recommandé)
std::cout << "Bonjour" << std::endl;

// Option 2 : directive using pour un élément spécifique
using std::cout;
using std::endl;
cout << "Bonjour" << endl;

// Option 3 : importer tout l'espace de noms (à éviter en production)
using namespace std;
cout << "Bonjour" << endl;
```

> **Attention** : `using namespace std;` est pratique pour les petits exemples, mais **déconseillé** dans du code professionnel. Il peut provoquer des conflits de noms difficiles à déboguer.

---

## Le programme Hello World expliqué

Voici le programme "Hello World" complet, expliqué ligne par ligne :

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
```

### Analyse ligne par ligne

**Ligne 1 : `#include <iostream>`**

- `#include` est une **directive de préprocesseur** (commence par `#`)
- `iostream` est l'en-tête qui définit les flux d'entrée/sortie standard
- `iostream` = "input/output stream" (flux d'entrée/sortie)
- Sans cette ligne, `std::cout` et `std::endl` seraient inconnus du compilateur
- Les `< >` indiquent qu'il s'agit d'un en-tête de la bibliothèque standard

**Ligne 3 : `int main()`**

- `int` : la fonction retourne un entier (le code de retour du programme)
- `main` : nom obligatoire du point d'entrée
- `()` : la fonction ne prend pas d'arguments
- L'accolade ouvrante `{` commence le corps de la fonction

**Ligne 5 : `std::cout << "Hello, World!" << std::endl;`**

- `std::cout` : l'objet "Console OUTput" — représente la sortie standard (terminal)
- `<<` : l'opérateur d'insertion de flux — envoie des données vers le flux
- `"Hello, World!"` : une chaîne de caractères littérale (string literal)
- `std::endl` : manipulateur qui insère un saut de ligne ET vide le tampon (flush)
- `;` : le point-virgule termine l'instruction (obligatoire en C++)

**Ligne 6 : `return 0;`**

- Indique au système d'exploitation que le programme s'est terminé avec succès
- `0` signifie "pas d'erreur" (convention Unix/Linux)
- Tout autre valeur signale une erreur

### Variantes équivalentes

```cpp
// Utiliser '\n' au lieu de std::endl (plus rapide : pas de flush)
std::cout << "Hello, World!\n";

// Plusieurs insertions chaînées
std::cout << "Hello" << ", " << "World" << "!" << '\n';

// Avec printf (style C, fonctionne aussi en C++)
#include <cstdio>
printf("Hello, World!\n");
```

> **Performance** : `std::endl` effectue un `flush` du tampon de sortie à chaque appel, ce qui est lent. Préférez `'\n'` sauf si vous avez besoin de vider explicitement le tampon.

---

## Les étapes de compilation

La transformation de votre code source en programme exécutable se fait en plusieurs étapes distinctes.

### Vue d'ensemble

```
Fichier source (.cpp)
        |
        v
[1. Préprocesseur]
        |
        v
Code source étendu (temporaire)
        |
        v
[2. Compilation]
        |
        v
Code assembleur (.s) — optionnel
        |
        v
[3. Assemblage]
        |
        v
Fichier objet (.o ou .obj)
        |
        v
[4. Édition des liens (Linking)]
        |
        v
Exécutable (.exe sur Windows, sans extension sur Linux/macOS)
```

### Étape 1 : Le préprocesseur (Preprocessing)

Le préprocesseur traite les directives commençant par `#` avant toute compilation :

```cpp
// Votre code
#include <iostream>
#define PI 3.14159

int main() {
    double r = 5.0;
    double aire = PI * r * r;
    return 0;
}
```

Après préprocessage :
```cpp
// Le contenu entier de iostream est inséré ici (des milliers de lignes)
// ...

int main() {
    double r = 5.0;
    double aire = 3.14159 * r * r;  // PI remplacé par sa valeur
    return 0;
}
```

```bash
# Voir le résultat du préprocessage
g++ -E mon_fichier.cpp -o mon_fichier.i
```

### Étape 2 : La compilation

Le compilateur traduit le code C++ en **code assembleur** (instructions spécifiques au processeur) :

```bash
# Compiler en code assembleur
g++ -S mon_fichier.cpp -o mon_fichier.s

# Voir le résultat (assembleur x86-64)
cat mon_fichier.s
```

C'est à cette étape que la vérification syntaxique et sémantique est effectuée. Les erreurs de compilation apparaissent ici.

### Étape 3 : L'assemblage

L'assembleur traduit le code assembleur en **code machine binaire** dans un fichier objet :

```bash
# Créer un fichier objet (sans lier)
g++ -c mon_fichier.cpp -o mon_fichier.o

# Voir le contenu (hexadécimal)
objdump -d mon_fichier.o
```

### Étape 4 : L'édition des liens (Linking)

Le linker combine plusieurs fichiers objets et des bibliothèques pour créer l'exécutable final :

```bash
# Lier plusieurs fichiers objets
g++ fichier1.o fichier2.o fichier3.o -o mon_programme

# Lier avec une bibliothèque externe (ex: libmath)
g++ mon_fichier.o -lm -o mon_programme
```

Les erreurs de liaison ("undefined reference to...") surviennent à cette étape quand une fonction déclarée n'a pas de définition trouvée.

### Compilation en une seule commande

En pratique, on utilise souvent une seule commande qui fait tout :

```bash
# g++ appelle automatiquement toutes les étapes
g++ -std=c++17 -Wall -o mon_programme mon_fichier.cpp

# Compiler plusieurs fichiers
g++ -std=c++17 -Wall -o mon_programme fichier1.cpp fichier2.cpp fichier3.cpp
```

---

## Les normes du C++

### C++98 / C++03 (Le C++ "classique")

La première norme officielle. Introduit :
- Les templates
- La STL (Standard Template Library)
- Les exceptions
- Les espaces de noms (namespace)
- Les références

### C++11 (La révolution)

La plus grande mise à jour de l'histoire du C++. Apports majeurs :

```cpp
// auto : déduction automatique du type
auto x = 42;         // int
auto pi = 3.14;      // double
auto s = "bonjour";  // const char*

// nullptr : pointeur nul typé
int* p = nullptr;    // remplace int* p = NULL;

// Range-based for loop
std::vector<int> v = {1, 2, 3, 4, 5};
for (auto& elem : v) {
    std::cout << elem << " ";
}

// Lambda expressions
auto carre = [](int x) { return x * x; };
std::cout << carre(5) << std::endl;  // 25

// Smart pointers
#include <memory>
auto ptr = std::make_unique<int>(42);  // unique_ptr

// Move semantics (sémantique de déplacement)
std::string s1 = "Hello";
std::string s2 = std::move(s1);  // s1 est "vidé", s2 prend ses ressources

// initializer_list
std::vector<int> v2 = {1, 2, 3, 4, 5};
```

### C++14 (Les corrections)

```cpp
// Lambdas génériques
auto f = [](auto x, auto y) { return x + y; };

// Déduction du type de retour
auto carre(int x) { return x * x; }  // Le type de retour est déduit

// Littéraux binaires et séparateurs de chiffres
int n = 0b1010'1010;
long big = 1'000'000;
```

### C++17 (L'expressivité)

```cpp
// Structured bindings
auto [x, y] = std::make_pair(1, 2);
auto [cle, valeur] = *map.begin();

// if avec initialiseur
if (auto it = map.find(key); it != map.end()) {
    // it est visible ici seulement
}

// std::optional
#include <optional>
std::optional<int> diviser(int a, int b) {
    if (b == 0) return std::nullopt;
    return a / b;
}

// if constexpr
template<typename T>
void afficher(T val) {
    if constexpr (std::is_integral_v<T>) {
        std::cout << "Entier : " << val;
    } else {
        std::cout << "Autre : " << val;
    }
}

// std::filesystem
#include <filesystem>
namespace fs = std::filesystem;
fs::create_directory("mon_dossier");
```

### C++20 (La modernité)

```cpp
// Concepts : contraintes sur les templates
template<typename T>
requires std::integral<T>
T double_valeur(T x) { return x * 2; }

// Ranges
#include <ranges>
auto pairs = std::views::iota(1, 10)
           | std::views::filter([](int n) { return n % 2 == 0; });

// Coroutines (co_await, co_yield, co_return)

// Modules (remplacement des #include)
import std.core;  // Expérimental

// std::span
#include <span>
void traiter(std::span<int> donnees) { /* ... */ }
```

### C++23 (Le raffinement)

```cpp
// std::print (enfin !)
#include <print>
std::print("Bonjour {} !\n", "monde");

// std::expected (gestion d'erreurs sans exceptions)
#include <expected>
std::expected<int, std::string> diviser(int a, int b) {
    if (b == 0) return std::unexpected("Division par zéro");
    return a / b;
}

// Améliorations des ranges et des vues
```

### Spécifier la norme à la compilation

```bash
g++ -std=c++11 fichier.cpp   # C++11
g++ -std=c++14 fichier.cpp   # C++14
g++ -std=c++17 fichier.cpp   # C++17
g++ -std=c++20 fichier.cpp   # C++20
g++ -std=c++23 fichier.cpp   # C++23 (support partiel selon le compilateur)

# Utiliser la norme "GNU" (avec extensions GNU)
g++ -std=gnu++17 fichier.cpp
```

> **Recommandation** : En 2024, utilisez **C++17** comme minimum. Il est largement supporté et apporte des améliorations considérables. Pour les nouveaux projets, **C++20** est une excellente base si votre compilateur le supporte complètement.

---

## Résumé des concepts clés

### Ce qu'il faut retenir

| Concept | Points essentiels |
|---------|------------------|
| **Histoire** | Créé par Bjarne Stroustrup, basé sur C, première norme en 1998 |
| **C vs C++** | C++ ajoute POO, génériques, bibliothèque standard riche |
| **Compilateurs** | g++ (Linux), clang++ (macOS/Linux), MSVC (Windows) |
| **Structure** | `#include`, `int main()`, instructions terminées par `;` |
| **`std::`** | Préfixe de la bibliothèque standard (ou `using namespace std;`) |
| **`std::cout`** | Objet de sortie standard, opérateur `<<` pour écrire |
| **`return 0`** | Succès du programme (convention) |
| **Compilation** | Préprocesseur → Compilation → Assemblage → Liaison |
| **Normes** | C++11 (révolution), C++17 (recommandé), C++20 (moderne) |

### Checklist avant de passer au chapitre 2

- [ ] J'ai installé un compilateur (g++ ou clang++)
- [ ] Je sais compiler depuis la ligne de commande avec `-std=c++17 -Wall`
- [ ] Je comprends ce que fait chaque ligne du Hello World
- [ ] Je sais utiliser `std::cout` pour afficher du texte
- [ ] Je comprends la différence entre `\n` et `std::endl`

### Exemple de programme récapitulatif

```cpp
#include <iostream>   // Pour std::cout et std::endl
#include <string>     // Pour std::string

int main()
{
    // Affichage de base
    std::cout << "=== Mon premier programme C++ ===" << std::endl;
    
    // Afficher plusieurs éléments sur une ligne
    std::string nom = "C++";
    int annee = 1983;
    std::cout << "Le langage " << nom 
              << " a été créé en " << annee << ".\n";
    
    // Les caractères spéciaux dans les chaînes
    std::cout << "Tabulation :\tValeur" << std::endl;
    std::cout << "Guillemets : \"entre guillemets\"" << std::endl;
    std::cout << "Antislash : \\" << std::endl;
    
    return 0;  // Programme terminé avec succès
}
```

**Résultat attendu :**
```
=== Mon premier programme C++ ===
Le langage C++ a été créé en 1983.
Tabulation :    Valeur
Guillemets : "entre guillemets"
Antislash : \
```

---

*Chapitre suivant : [02 - Variables et types de données](02-variables.md)*
