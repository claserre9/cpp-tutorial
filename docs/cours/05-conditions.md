# Chapitre 5 : Structures Conditionnelles

## Table des matières

1. [if / else](#if--else)
2. [L'opérateur ternaire](#lopérateur-ternaire)
3. [switch / case / default](#switch--case--default)
4. [[[fallthrough]] et contrôle du flux](#fallthrough-et-contrôle-du-flux)
5. [if avec initialiseur (C++17)](#if-avec-initialiseur-c17)
6. [if constexpr (C++17)](#if-constexpr-c17)
7. [Introduction aux structured bindings (C++17)](#introduction-aux-structured-bindings-c17)
8. [Ordre d'évaluation garanti (C++17)](#ordre-dévaluation-garanti-c17)
9. [Résumé des concepts clés](#résumé-des-concepts-clés)

---

## if / else

### Syntaxe de base

```cpp
// if simple
if (condition) {
    // exécuté si condition est vraie
}

// if / else
if (condition) {
    // exécuté si vraie
} else {
    // exécuté si fausse
}

// if / else if / else
if (condition1) {
    // cas 1
} else if (condition2) {
    // cas 2
} else if (condition3) {
    // cas 3
} else {
    // cas par défaut
}
```

### Exemples pratiques

```cpp
#include <iostream>

int main() {
    int temperature;
    std::cout << "Température en °C : ";
    std::cin >> temperature;
    
    if (temperature < 0) {
        std::cout << "Il gèle !\n";
    } else if (temperature < 10) {
        std::cout << "Il fait froid.\n";
    } else if (temperature < 20) {
        std::cout << "Temps frais.\n";
    } else if (temperature < 30) {
        std::cout << "Beau temps !\n";
    } else {
        std::cout << "Grosse chaleur !\n";
    }
    
    return 0;
}
```

### Accolades : style et précautions

```cpp
// Style compact (accolades omises pour 1 instruction) : DÉCONSEILLÉ
if (x > 0)
    std::cout << "positif";

// Risque classique (dangling else)
if (x > 0)
    if (y > 0)
        std::cout << "tous deux positifs";
else
    std::cout << "x négatif ?";  // NON : s'attache au if (y > 0) !

// TOUJOURS utiliser des accolades
if (x > 0) {
    if (y > 0) {
        std::cout << "tous deux positifs";
    }
} else {
    std::cout << "x négatif";
}
```

> **Bonne pratique** : Utilisez toujours les accolades `{}` même pour une seule instruction. Cela évite des bogues subtils lors de modifications du code.

### Conditions fréquentes

```cpp
// Test de nullité
int* ptr = obtenir_pointeur();
if (ptr != nullptr) {
    // utiliser ptr
}
if (ptr) {           // Équivalent (ptr != nullptr)
    // utiliser ptr
}

// Test de chaîne vide
std::string s = lire_chaine();
if (s.empty()) {     // Préférable à s == ""
    std::cout << "Chaîne vide\n";
}
if (!s.empty()) {
    std::cout << "Longueur : " << s.length() << "\n";
}

// Test de plage
int age = 25;
if (age >= 18 && age <= 65) {
    std::cout << "Âge actif\n";
}

// Test d'appartenance à un ensemble discret
char c = 'a';
if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
    std::cout << "Voyelle\n";
}
// Mieux avec un set ou find :
#include <string>
if (std::string("aeiou").find(c) != std::string::npos) {
    std::cout << "Voyelle\n";
}
```

### Initialisation dans la condition

Avant C++17, on pouvait déjà faire :

```cpp
// Déclarer une variable dans la condition d'un if
if (int n = obtenir_valeur(); n > 0) {  // C++17
    std::cout << n;
}

// Ou avec une valeur de retour booléenne :
FILE* f;
if ((f = fopen("fichier.txt", "r")) != nullptr) {
    // utiliser f
    fclose(f);
}
```

---

## L'opérateur ternaire

Rappel depuis le chapitre 3 — application dans les conditions :

```cpp
int x = 42;

// Remplace un if/else simple en une ligne
std::string signe = (x > 0) ? "positif" : (x < 0 ? "négatif" : "nul");

// Dans une initialisation constante
const int TAILLE = (CONDITION) ? 100 : 200;

// Imbrication (lisibilité limitée, utiliser avec parcimonie)
int classement = (score >= 90) ? 1 :
                 (score >= 70) ? 2 :
                 (score >= 50) ? 3 : 4;

// Comme argument de fonction
afficher((erreur) ? "ERREUR" : "OK", couleur(erreur));

// Ne pas abuser : ce code est illisible
int r = a > b ? a < c ? a : c : b < c ? b : c;  // Minimum de 3 valeurs... 

// Version lisible
int min3 = std::min({a, b, c});
```

---

## switch / case / default

### Syntaxe complète

```cpp
switch (expression) {
    case valeur1:
        // instructions
        break;
    case valeur2:
        // instructions
        break;
    case valeur3:
    case valeur4:  // Plusieurs cas → même code (fallthrough intentionnel)
        // instructions pour valeur3 et valeur4
        break;
    default:
        // cas par défaut (optionnel)
        break;
}
```

### Exemple : menu

```cpp
#include <iostream>

int main() {
    int choix;
    std::cout << "1. Nouveau\n2. Ouvrir\n3. Sauvegarder\n4. Quitter\n";
    std::cout << "Votre choix : ";
    std::cin >> choix;
    
    switch (choix) {
        case 1:
            std::cout << "Nouveau fichier créé\n";
            break;
        case 2:
            std::cout << "Ouverture d'un fichier\n";
            break;
        case 3:
            std::cout << "Sauvegarde effectuée\n";
            break;
        case 4:
            std::cout << "Au revoir !\n";
            break;
        default:
            std::cout << "Choix invalide\n";
            break;
    }
    
    return 0;
}
```

### switch avec des caractères

```cpp
char grade = 'B';

switch (grade) {
    case 'A':
        std::cout << "Excellent (>= 90)\n";
        break;
    case 'B':
        std::cout << "Bien (>= 80)\n";
        break;
    case 'C':
        std::cout << "Passable (>= 70)\n";
        break;
    case 'D':
        std::cout << "Insuffisant (>= 60)\n";
        break;
    case 'F':
        std::cout << "Échec (< 60)\n";
        break;
    default:
        std::cout << "Grade invalide\n";
        break;
}
```

### switch avec enum class (C++11)

```cpp
enum class Saison { Printemps, Ete, Automne, Hiver };

Saison s = Saison::Ete;

switch (s) {
    case Saison::Printemps:
        std::cout << "Fleurs et pluie\n";
        break;
    case Saison::Ete:
        std::cout << "Soleil et chaleur\n";
        break;
    case Saison::Automne:
        std::cout << "Feuilles et vent\n";
        break;
    case Saison::Hiver:
        std::cout << "Neige et froid\n";
        break;
    // Pas de default : si on couvre tous les cas enum, certains compilateurs
    // avertissent si un cas est manqué → sécurité de maintenance
}
```

> **Conseil** : Pour les `enum class`, éviter `default` quand vous couvrez tous les cas. Le compilateur pourra alors vous avertir si vous ajoutez une nouvelle valeur à l'enum sans mettre à jour le switch.

### Contraintes du switch

```cpp
// switch ne fonctionne qu'avec des types intégraux ou enum
// Les flottants et les chaînes NE SONT PAS acceptés :

double d = 3.14;
// switch (d) { ... }  // ERREUR : double non autorisé

std::string s = "bonjour";
// switch (s) { ... }  // ERREUR : string non autorisé

// Pour les chaînes, utiliser if/else ou une map
#include <map>
#include <functional>
std::map<std::string, std::function<void()>> commandes = {
    {"aide",   []{ std::cout << "Aide\n"; }},
    {"quitter",[]{ std::cout << "Au revoir\n"; }},
};
if (auto it = commandes.find(s); it != commandes.end()) {
    it->second();
}
```

---

## [[fallthrough]] et contrôle du flux

### Le fallthrough involontaire

Sans `break`, l'exécution "tombe" dans le cas suivant (fallthrough) :

```cpp
int x = 2;

switch (x) {
    case 1:
        std::cout << "Un\n";
        // Pas de break ! → continue au case 2
    case 2:
        std::cout << "Deux\n";
        // Pas de break ! → continue au case 3
    case 3:
        std::cout << "Trois\n";
        break;
}
// Affiche : "Deux\nTrois\n"  (car x == 2, puis fallthrough vers 3)
```

### L'attribut `[[fallthrough]]` (C++17)

Pour signaler qu'un fallthrough est **intentionnel** et éviter les avertissements du compilateur :

```cpp
#include <iostream>

void traiter_priorite(int niveau) {
    switch (niveau) {
        case 3:
            std::cout << "Critique : ";
            [[fallthrough]];  // Intentionnel : afficher aussi le message "haut"
        case 2:
            std::cout << "Haute priorité : ";
            [[fallthrough]];  // Intentionnel
        case 1:
            std::cout << "Traitement en cours\n";
            break;
        case 0:
            std::cout << "Basse priorité : en attente\n";
            break;
        default:
            std::cout << "Niveau inconnu\n";
            break;
    }
}

// traiter_priorite(3) affiche :
// "Critique : Haute priorité : Traitement en cours"
```

### Exemple classique d'utilisation du fallthrough

```cpp
// Groupement de cases
bool est_weekend(int jour) {
    switch (jour) {
        case 6:  // Samedi
        case 7:  // Dimanche
            return true;
        default:
            return false;
    }
}

// Note : pas de [[fallthrough]] ici car il n'y a pas d'instructions avant le break implicite
// (les deux cases partagent juste la même cible)
```

> **Règle** : Ajoutez toujours `break` à la fin de chaque case. Si vous omettez volontairement un `break`, commentez pourquoi ET utilisez `[[fallthrough]]` (C++17) pour clarifier votre intention et éviter les avertissements du compilateur.

---

## if avec initialiseur (C++17)

C++17 introduit la possibilité de déclarer une variable dans la condition du `if`, limitant sa portée au bloc `if/else` :

### Syntaxe

```cpp
if (initialisation; condition) {
    // La variable déclarée dans l'initialisation est visible ici
} else {
    // Et ici aussi
}
// La variable N'EST PLUS visible ici
```

### Exemples d'utilisation

```cpp
#include <map>
#include <string>
#include <iostream>

std::map<std::string, int> ages = {
    {"Alice", 30}, {"Bob", 25}, {"Charlie", 35}
};

// Sans C++17 (variable polluant la portée extérieure)
auto it = ages.find("Bob");
if (it != ages.end()) {
    std::cout << "Bob a " << it->second << " ans\n";
}
// it est toujours visible ici (mais inutile)

// Avec C++17 (portée limitée)
if (auto it = ages.find("Bob"); it != ages.end()) {
    std::cout << "Bob a " << it->second << " ans\n";
} else {
    std::cout << "Bob non trouvé\n";
}
// it n'est plus visible ici → code plus propre
```

### Avec les fonctions retournant un statut

```cpp
#include <fstream>

// Ouvrir un fichier et le traiter seulement si ouverture réussie
if (std::ifstream fichier{"donnees.txt"}; fichier.is_open()) {
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        std::cout << ligne << "\n";
    }
}
// fichier est fermé automatiquement ici (RAII)

// Avec les mutex (thread safety)
#include <mutex>
std::mutex mtx;
if (std::unique_lock lock{mtx}; condition_remplie()) {
    // section critique protégée
}
// lock libéré ici automatiquement
```

### Utilisation avec des conversions

```cpp
// Parser et valider en une seule expression
#include <string>
#include <stdexcept>

std::string input = "42";

if (int val = std::stoi(input); val > 0 && val < 100) {
    std::cout << "Valeur valide : " << val << "\n";
} else {
    std::cout << "Valeur hors plage : " << val << "\n";
}
```

> **Avantage** : Le `if` avec initialiseur réduit la portée des variables temporaires, rendant le code plus lisible et évitant les utilisations accidentelles de variables après leur utilité.

---

## if constexpr (C++17)

`if constexpr` permet des branches conditionnelles évaluées **à la compilation**, pas à l'exécution. Le code des branches non prises n'est pas compilé.

### Motivation : les templates

Sans `if constexpr`, on ne peut pas écrire :

```cpp
template<typename T>
void afficher(T val) {
    if (std::is_integral<T>::value) {
        std::cout << "Entier : " << val << "\n";
        // Pour les entiers, afficher le binaire
        // std::cout << std::bitset<sizeof(T)*8>(val);  // Compilation error si T = double !
    } else {
        std::cout << "Flottant : " << val << "\n";
    }
}
```

### if constexpr à la rescousse

```cpp
#include <type_traits>
#include <bitset>
#include <iostream>

template<typename T>
void afficher_detail(T val) {
    if constexpr (std::is_integral_v<T>) {
        // Cette branche n'est compilée QUE pour les types entiers
        std::cout << "Entier : " << val << " (binaire: ";
        std::cout << std::bitset<sizeof(T)*8>(val) << ")\n";
    } else if constexpr (std::is_floating_point_v<T>) {
        // Cette branche n'est compilée QUE pour les flottants
        std::cout << "Flottant : " << val
                  << " (précision: " << std::numeric_limits<T>::digits10 << " chiffres)\n";
    } else {
        std::cout << "Type inconnu : " << val << "\n";
    }
}

int main() {
    afficher_detail(42);        // Instancie la branche entière
    afficher_detail(3.14);      // Instancie la branche flottante
    afficher_detail('A');       // Instancie la branche entière (char est un entier)
    return 0;
}
```

### Applications de if constexpr

```cpp
// 1. Sérialisation générique
template<typename T>
std::string serialiser(T val) {
    if constexpr (std::is_same_v<T, std::string>) {
        return "\"" + val + "\"";  // Entourer les chaînes de guillemets
    } else if constexpr (std::is_arithmetic_v<T>) {
        return std::to_string(val);
    } else {
        return val.to_string();  // Supposer une méthode to_string() sur l'objet
    }
}

// 2. Optimisations selon la taille du type
template<typename T>
void copier(T* dest, const T* src, std::size_t n) {
    if constexpr (std::is_trivially_copyable_v<T>) {
        // Copie mémoire brute (memcpy) si le type est trivial
        std::memcpy(dest, src, n * sizeof(T));
    } else {
        // Sinon, copie élément par élément avec le constructeur de copie
        for (std::size_t i = 0; i < n; ++i) {
            dest[i] = src[i];
        }
    }
}

// 3. Récursion à la compilation (C++17)
template<typename T, typename... Args>
void print_all(T first, Args... rest) {
    std::cout << first;
    if constexpr (sizeof...(rest) > 0) {
        std::cout << ", ";
        print_all(rest...);
    }
}

// Appel : print_all(1, 2.5, "hello", 'x');
// Affiche : 1, 2.5, hello, x
```

> **Note** : `if constexpr` diffère du préprocesseur `#if`. `if constexpr` est évalué par le compilateur C++ et respecte les règles du langage. Le code non sélectionné doit rester syntaxiquement valide (mais pas nécessairement compilable pour les types spécifiques).

---

## Introduction aux structured bindings (C++17)

Les structured bindings permettent de décomposer des structures, paires et tuples en variables nommées. Ils sont particulièrement utiles dans les conditions.

### Syntaxe de base

```cpp
#include <utility>
#include <map>
#include <tuple>

// Décomposer une paire
auto paire = std::make_pair(42, "bonjour");
auto [nombre, texte] = paire;
std::cout << nombre << " " << texte << "\n";

// Décomposer un tuple
auto tuple = std::make_tuple(1, 2.5, "trois");
auto [a, b, c] = tuple;

// Décomposer une structure
struct Point { int x; int y; };
Point p{3, 4};
auto [x, y] = p;
```

### Dans les conditions avec if et range-based for

```cpp
#include <map>
#include <string>

std::map<std::string, int> scores = {
    {"Alice", 95}, {"Bob", 87}, {"Charlie", 72}
};

// Itérer avec structured bindings
for (const auto& [nom, score] : scores) {
    std::cout << nom << " : " << score << "\n";
}

// Avec if initialiseur (C++17)
if (auto [it, inserted] = scores.insert({"David", 88}); inserted) {
    std::cout << "David ajouté avec score " << it->second << "\n";
} else {
    std::cout << "David existe déjà\n";
}
```

> **Note** : Les structured bindings seront couverts en détail dans les chapitres sur les conteneurs et la STL.

---

## Ordre d'évaluation garanti (C++17)

### Problème avant C++17

Avant C++17, l'ordre d'évaluation des sous-expressions dans certains contextes était non spécifié, pouvant mener à des bogues subtils :

```cpp
// Avant C++17 : ordre non spécifié !
int i = 0;
v[i] = i++;  // Comportement non spécifié : v[0] = 0 ou v[1] = 0 ?

// Avec des fonctions
int j = 0;
f(++j, ++j);  // Les deux incréments peuvent s'exécuter dans n'importe quel ordre
```

### Garanties introduites par C++17

C++17 définit un ordre strict pour plusieurs expressions :

```cpp
// 1. L'opérateur de sélection de membre (. et ->) :
//    L'objet est évalué avant l'argument de droite
obj.methode(argument);   // obj est évalué en premier

// 2. L'opérateur d'abonnement [] :
//    L'expression gauche est évaluée avant la droite
tableau[expr];   // tableau est évalué avant expr

// 3. Les opérateurs de flux << et >> :
//    De gauche à droite
std::cout << a() << b();  // a() est appelé avant b() (C++17)

// 4. L'appel de fonction :
//    La fonction elle-même est évaluée avant les arguments
//    (mais l'ordre des arguments reste non spécifié)
f(a(), b());  // f est évalué avant a() et b()
              // mais a() et b() peuvent être dans n'importe quel ordre
```

### Impact pratique sur les conditions

```cpp
// C++17 garantit que dans :
// a && b : a est évalué avant b (déjà garanti avant, mais maintenant formalisé)
// a || b : a est évalué avant b
// a ? b : c : a est évalué avant b et c (un seul des deux est évalué)

// Les flux sont évalués de gauche à droite (C++17)
int x = 0;
std::cout << ++x << " " << ++x << "\n";
// C++17 : "1 2" garanti (le premier ++ avant le second)
// Avant C++17 : comportement non spécifié

// Dans les conditions if :
if (p != nullptr && *p > 0) { }
// Toujours garanti : && est court-circuit ET gauche-droite
```

> **Note importante** : Bien que C++17 ait amélioré les garanties, écrire du code qui dépend de l'ordre d'évaluation reste une mauvaise pratique. Préférez des expressions claires sans effets de bord multiples.

---

## Résumé des concepts clés

### Quand utiliser quoi

| Structure | Usage approprié |
|-----------|----------------|
| `if/else` | Conditions générales, comparaisons de plages, chaînes |
| `switch` | Valeur entière/enum parmi plusieurs cas discrets |
| Ternaire `?:` | Expression simple à deux branches |
| `if` avec initialiseur | Quand la variable n'est utile que dans le bloc if |
| `if constexpr` | Branches de templates évaluées à la compilation |

### Points critiques

1. **Toujours utiliser des accolades** avec `if`, même pour une ligne
2. **Ne jamais oublier le `break`** dans les cases du switch
3. **Utiliser `[[fallthrough]]`** pour les fallthroughs intentionnels
4. **Ne pas comparer les flottants** avec `==`
5. **L'opérateur `&&`** n'évalue pas le second opérande si le premier est faux
6. **`if constexpr`** ne remplace pas `if` ordinaire — réservé aux templates

### Exemple complet récapitulatif

```cpp
#include <iostream>
#include <map>
#include <string>
#include <type_traits>

// if constexpr dans un template
template<typename T>
std::string type_describe(T val) {
    if constexpr (std::is_same_v<T, bool>) {
        return val ? "vrai" : "faux";
    } else if constexpr (std::is_integral_v<T>) {
        return "entier: " + std::to_string(val);
    } else if constexpr (std::is_floating_point_v<T>) {
        return "réel: " + std::to_string(val);
    } else {
        return "autre";
    }
}

int main() {
    // if classique avec condition complexe
    int score = 85;
    char grade;
    
    if (score >= 90)      grade = 'A';
    else if (score >= 80) grade = 'B';
    else if (score >= 70) grade = 'C';
    else if (score >= 60) grade = 'D';
    else                  grade = 'F';
    
    // switch avec fallthrough intentionnel
    switch (grade) {
        case 'A':
        case 'B':
            std::cout << "Bien joué !\n";
            [[fallthrough]];
        case 'C':
            std::cout << "Admis\n";
            break;
        default:
            std::cout << "À améliorer\n";
            break;
    }
    
    // if avec initialiseur (C++17)
    std::map<char, std::string> descriptions = {
        {'A', "Excellent"}, {'B', "Bien"}, {'C', "Passable"}
    };
    
    if (auto it = descriptions.find(grade); it != descriptions.end()) {
        std::cout << "Évaluation : " << it->second << "\n";
    }
    
    // if constexpr en action
    std::cout << type_describe(42) << "\n";
    std::cout << type_describe(3.14) << "\n";
    std::cout << type_describe(true) << "\n";
    
    return 0;
}
```

---

*Chapitre précédent : [04 - Entrées/Sorties](04-entrees_sorties.md)*  
*Chapitre suivant : [06 - Boucles](06-boucles.md)*
