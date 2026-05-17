# Chapitre 4 : Entrées et Sorties

## Table des matières

1. [Le modèle des flux](#le-modèle-des-flux)
2. [Les flux standards](#les-flux-standards)
3. [Opérateurs >> et <<](#opérateurs--et-)
4. [Manipulateurs de flux](#manipulateurs-de-flux)
5. [Lecture avec cin](#lecture-avec-cin)
6. [La fonction getline](#la-fonction-getline)
7. [cin.ignore et cin.clear](#cinignore-et-cinclear)
8. [Flux de chaînes : stringstream](#flux-de-chaînes--stringstream)
9. [Fichiers avec fstream](#fichiers-avec-fstream)
10. [Gestion d'erreurs de saisie](#gestion-derreurs-de-saisie)
11. [Résumé des concepts clés](#résumé-des-concepts-clés)

---

## Le modèle des flux

### Qu'est-ce qu'un flux ?

En C++, un **flux** (stream) est une abstraction représentant une séquence de données pouvant être lue ou écrite. Pensez-y comme un "tuyau" d'information :

```
Source → [Flux] → Destination

Exemples :
Clavier → [cin]  → Programme
Programme → [cout] → Écran
Programme → [fstream] → Fichier
```

### La hiérarchie des flux

```
ios_base
    └── basic_ios<charT>
            ├── basic_istream<charT>    (lecture)
            │       ├── istream  (char)
            │       └── wistream (wchar_t)
            ├── basic_ostream<charT>    (écriture)
            │       ├── ostream  (char)
            │       └── wostream (wchar_t)
            └── basic_iostream<charT>   (lecture + écriture)
                    ├── iostream
                    └── fstream, stringstream...
```

### En-têtes nécessaires

```cpp
#include <iostream>   // cout, cin, cerr, clog
#include <fstream>    // ifstream, ofstream, fstream
#include <sstream>    // istringstream, ostringstream, stringstream
#include <iomanip>    // Manipulateurs : setw, setprecision, etc.
```

---

## Les flux standards

### Les quatre flux standards

```cpp
#include <iostream>

// cout : sortie standard (terminal, stdout)
std::cout << "Bonjour le monde !" << std::endl;

// cerr : sortie d'erreur standard (stderr, non bufferisé)
std::cerr << "Erreur : fichier introuvable !" << std::endl;

// clog : sortie de journal (stderr, bufferisé)
std::clog << "Info : démarrage du programme..." << std::endl;

// cin : entrée standard (clavier, stdin)
int n;
std::cin >> n;
```

### Différences entre cout, cerr et clog

| Flux | Destination | Bufferisé | Usage |
|------|-------------|-----------|-------|
| `cout` | stdout | Oui | Sortie normale du programme |
| `cerr` | stderr | Non | Messages d'erreur (immédiat) |
| `clog` | stderr | Oui | Messages de journal |

```cpp
// cerr est non bufferisé : le message s'affiche immédiatement
// Utile pour déboguer les programmes qui plantent avant le flush
std::cerr << "Position atteinte dans le code\n";

// Redirection en shell Linux/macOS :
// ./programme > sortie.txt           # Redirige cout
// ./programme 2> erreurs.txt         # Redirige cerr
// ./programme > sortie.txt 2>&1      # Redirige les deux ensemble
```

### Synchronisation avec stdio

```cpp
// Par défaut, les flux C++ sont synchronisés avec les flux C (printf, scanf)
// Cela ajoute un surcoût. Pour les programmes C++ purs :
std::ios_base::sync_with_stdio(false);  // Désactive la synchronisation
std::cin.tie(nullptr);                   // Découple cin de cout

// ATTENTION : après ces lignes, ne mélangez plus printf/scanf et cout/cin
// Ces optimisations peuvent accélérer significativement les I/O
```

---

## Opérateurs >> et <<

### L'opérateur d'insertion `<<`

L'opérateur `<<` envoie des données vers un flux de sortie :

```cpp
int age = 25;
double pi = 3.14;
std::string nom = "Alice";

// Types fondamentaux
std::cout << "Âge : " << age << "\n";
std::cout << "Pi : " << pi << "\n";
std::cout << "Nom : " << nom << "\n";

// Chaînage (possible car << retourne le flux)
std::cout << "Nom : " << nom << ", Âge : " << age << "\n";

// Expressions dans les flux
std::cout << 2 + 3 << "\n";      // 5
std::cout << (2 > 1) << "\n";    // 1 (true)
std::cout << (2 > 1 ? "vrai" : "faux") << "\n";  // vrai
```

### L'opérateur d'extraction `>>`

L'opérateur `>>` lit des données depuis un flux d'entrée :

```cpp
int x;
double y;
std::string mot;

// Lecture séquentielle (séparée par des espaces/tabulations/sauts de ligne)
std::cin >> x >> y >> mot;

// Lecture avec vérification
if (std::cin >> x) {
    std::cout << "Lu : " << x << "\n";
} else {
    std::cout << "Erreur de lecture\n";
}
```

### Comportement de `>>`

```cpp
// >> ignore les espaces blancs en tête (espaces, tabs, \n)
// >> s'arrête au premier espace blanc ou fin de flux

std::string s;
std::cin >> s;  // Lit un "mot" (pas d'espaces inclus)

int a, b, c;
std::cin >> a >> b >> c;  // Peut lire sur plusieurs lignes
// "1 2 3" → a=1, b=2, c=3
// "1\n2\n3" → a=1, b=2, c=3 aussi
```

---

## Manipulateurs de flux

### `endl` vs `'\n'`

```cpp
// endl : insère '\n' ET vide le tampon (flush)
std::cout << "Ligne 1" << std::endl;  // '\n' + flush

// '\n' : insère seulement le saut de ligne (plus rapide)
std::cout << "Ligne 2" << '\n';  // Seulement '\n'
std::cout << "Ligne 3\n";        // Idem, dans la chaîne

// Quand utiliser endl ?
// - Quand vous DEVEZ voir la sortie immédiatement (débogage)
// - Avant une attente de saisie utilisateur
// Pour les performances, préférez '\n'

// flush explicite sans '\n' :
std::cout << "Chargement... " << std::flush;
// ... traitement long ...
std::cout << "terminé !\n";
```

### Largeur de champ : `setw`

```cpp
#include <iomanip>

int n = 42;
double pi = 3.14;

// setw : largeur minimale pour le prochain item seulement
std::cout << std::setw(10) << n << "\n";    // "        42"
std::cout << std::setw(10) << pi << "\n";   // "      3.14"

// Alignement à gauche avec left
std::cout << std::left << std::setw(10) << n << "|\n";    // "42        |"
std::cout << std::right << std::setw(10) << n << "|\n";   // "        42|"

// Exemple de tableau formaté
std::cout << std::left
          << std::setw(15) << "Prénom"
          << std::setw(15) << "Nom"
          << std::setw(5)  << "Âge" << "\n";
std::cout << std::string(35, '-') << "\n";
std::cout << std::setw(15) << "Alice"
          << std::setw(15) << "Dupont"
          << std::setw(5)  << 30 << "\n";
```

### Caractère de remplissage : `setfill`

```cpp
// setfill : caractère de remplissage (persistant jusqu'au prochain changement)
std::cout << std::setfill('0') << std::setw(6) << 42 << "\n";   // "000042"
std::cout << std::setfill('-') << std::setw(10) << "titre" << "\n"; // "-----titre"
std::cout << std::setfill(' ');  // Remettre l'espace par défaut

// Formatage d'heures
int h = 9, m = 5, s = 3;
std::cout << std::setfill('0')
          << std::setw(2) << h << ":"
          << std::setw(2) << m << ":"
          << std::setw(2) << s << "\n";  // "09:05:03"
```

### Précision : `setprecision`, `fixed`, `scientific`

```cpp
double val = 3.14159265358979;

// Précision par défaut (nombre de chiffres significatifs)
std::cout << val << "\n";  // "3.14159" (6 chiffres significatifs par défaut)

// Changer la précision (nombre de chiffres significatifs)
std::cout << std::setprecision(10) << val << "\n";  // "3.141592654"

// Mode fixed : chiffres après la virgule
std::cout << std::fixed << std::setprecision(2) << val << "\n";  // "3.14"
std::cout << std::fixed << std::setprecision(4) << val << "\n";  // "3.1416"

// Mode scientific : notation scientifique
std::cout << std::scientific << std::setprecision(3) << val << "\n";  // "3.142e+00"
std::cout << std::scientific << 0.00012345 << "\n";  // "1.234e-04"

// Revenir au mode par défaut
std::cout << std::defaultfloat;

// Afficher le point décimal même pour les entiers
std::cout << std::showpoint << 3.0 << "\n";  // "3.00000"
std::cout << std::noshowpoint;
```

### Bases numériques : `hex`, `oct`, `dec`

```cpp
int n = 255;

std::cout << std::dec << n << "\n";   // "255" (décimal, par défaut)
std::cout << std::hex << n << "\n";   // "ff"  (hexadécimal minuscule)
std::cout << std::uppercase;
std::cout << std::hex << n << "\n";   // "FF"  (hexadécimal majuscule)
std::cout << std::nouppercase;
std::cout << std::oct << n << "\n";   // "377" (octal)
std::cout << std::dec;                 // Revenir en décimal

// Afficher le préfixe (0x pour hex, 0 pour oct)
std::cout << std::showbase;
std::cout << std::hex << n << "\n";   // "0xff"
std::cout << std::oct << n << "\n";   // "0377"
std::cout << std::noshowbase;
std::cout << std::dec;

// Lire en hexadécimal
int valeur;
std::cin >> std::hex >> valeur;  // Lit "FF" ou "0xFF" comme 255
```

### Tableau des manipulateurs

| Manipulateur | Effet | Persistant |
|-------------|-------|-----------|
| `std::endl` | `'\n'` + flush | Non |
| `std::flush` | Vide le tampon | Non |
| `std::setw(n)` | Largeur minimale | Non (une utilisation) |
| `std::setfill(c)` | Caractère de remplissage | Oui |
| `std::setprecision(n)` | Précision | Oui |
| `std::fixed` | Notation fixe | Oui |
| `std::scientific` | Notation scientifique | Oui |
| `std::defaultfloat` | Notation par défaut | Oui |
| `std::left` / `std::right` | Alignement | Oui |
| `std::hex` / `std::oct` / `std::dec` | Base | Oui |
| `std::boolalpha` | Affiche true/false | Oui |
| `std::showbase` | Préfixe 0x/0 | Oui |
| `std::uppercase` | Majuscules hex | Oui |

---

## Lecture avec cin

### Lecture de types fondamentaux

```cpp
int n;
double x;
char c;
bool b;

std::cout << "Entrez un entier : ";
std::cin >> n;

std::cout << "Entrez un flottant : ";
std::cin >> x;

std::cout << "Entrez un caractère : ";
std::cin >> c;  // Ignore les espaces en tête

// Lire un booléen (0 ou 1)
std::cin >> std::boolalpha >> b;  // Accepte "true"/"false"
std::cin >> std::noboolalpha;
```

### Lecture de chaînes

```cpp
std::string mot;
std::cin >> mot;  // Lit un mot (s'arrête à l'espace)

// Pour lire une ligne entière : utiliser getline (voir section suivante)
```

---

## La fonction getline

### Lecture d'une ligne complète

```cpp
#include <string>

std::string ligne;

// Lit toute la ligne jusqu'au '\n' (inclus dans le tampon mais pas dans la chaîne)
std::getline(std::cin, ligne);

// Exemple complet
std::cout << "Entrez votre nom complet : ";
std::string nom_complet;
std::getline(std::cin, nom_complet);
std::cout << "Bonjour, " << nom_complet << " !\n";
```

### Piège classique : cin >> puis getline

```cpp
// PROBLÈME : après un cin >>, le '\n' reste dans le tampon !
int age;
std::string nom;

std::cout << "Entrez votre âge : ";
std::cin >> age;
// Le '\n' du Return reste dans le tampon

std::cout << "Entrez votre nom : ";
std::getline(std::cin, nom);  // Lit le '\n' restant → nom = "" !

// SOLUTION 1 : ignorer le reste de la ligne après cin >>
std::cin >> age;
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
std::getline(std::cin, nom);  // Fonctionne correctement

// SOLUTION 2 : tout lire avec getline et convertir
std::string ligne;
std::getline(std::cin, ligne);
age = std::stoi(ligne);
std::getline(std::cin, nom);
```

### getline avec délimiteur personnalisé

```cpp
// getline(flux, chaine, délimiteur)
std::string token;

// Lire jusqu'au ';'
std::getline(std::cin, token, ';');

// Parser une ligne CSV
std::string ligne = "Alice,25,Paris";
std::istringstream ss(ligne);
std::string champ;
while (std::getline(ss, champ, ',')) {
    std::cout << champ << "\n";
}
// Affiche : Alice / 25 / Paris
```

---

## cin.ignore et cin.clear

### cin.ignore : ignorer des caractères

```cpp
#include <limits>

// Ignorer n caractères ou jusqu'au délimiteur
std::cin.ignore();                    // Ignore 1 caractère
std::cin.ignore(5);                   // Ignore 5 caractères
std::cin.ignore(10, '\n');            // Ignore jusqu'à 10 char ou jusqu'à '\n'

// Formule recommandée pour ignorer tout jusqu'à la fin de ligne
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

// Vider tout le tampon
std::cin.sync();  // Alternative (comportement dépend de l'implémentation)
```

### cin.clear : réinitialiser l'état du flux

```cpp
// Après une erreur de saisie, cin est dans un état d'erreur
// et n'accepte plus de saisies. clear() réinitialise cet état.

int n;
std::cin >> n;  // Si l'utilisateur entre "abc", cin entre en état d'erreur

if (std::cin.fail()) {
    std::cin.clear();  // Réinitialise les flags d'erreur
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Vide le tampon
    std::cout << "Entrée invalide, réessayez.\n";
}
```

### Vérifier l'état du flux

```cpp
// Flags d'état
std::cin.good();   // Tout va bien
std::cin.fail();   // Erreur de lecture (mauvais format)
std::cin.eof();    // Fin de fichier atteinte
std::cin.bad();    // Erreur grave (matérielle, etc.)

// Conversion en bool
if (std::cin) {       // Équivalent à !cin.fail()
    // Lecture réussie
}
if (!std::cin) {      // Équivalent à cin.fail()
    // Erreur de lecture
}
```

---

## Flux de chaînes : stringstream

### istringstream : lire depuis une chaîne

```cpp
#include <sstream>
#include <string>

std::string donnees = "42 3.14 bonjour";
std::istringstream iss(donnees);

int n;
double d;
std::string s;
iss >> n >> d >> s;

std::cout << n << "\n";  // 42
std::cout << d << "\n";  // 3.14
std::cout << s << "\n";  // bonjour
```

### ostringstream : écrire dans une chaîne

```cpp
#include <sstream>

std::ostringstream oss;
oss << "Nom : " << "Alice" << ", Âge : " << 25;
std::string resultat = oss.str();  // Récupère la chaîne construite

std::cout << resultat << "\n";  // "Nom : Alice, Âge : 25"

// Formatage dans une chaîne
std::ostringstream msg;
msg << std::fixed << std::setprecision(2) << 3.14159;
std::string formatted = msg.str();  // "3.14"
```

### stringstream : lecture ET écriture

```cpp
#include <sstream>

std::stringstream ss;

// Écrire
ss << 42 << " " << "hello" << " " << 3.14;

// Lire
int n;
std::string s;
double d;
ss >> n >> s >> d;

// Réinitialiser le contenu
ss.str("");    // Vide le contenu
ss.clear();    // Réinitialise les flags
ss.str("nouveau contenu");  // Remplace le contenu
```

### Applications pratiques de stringstream

```cpp
// 1. Convertir des types en chaîne (alternative à std::to_string)
template<typename T>
std::string to_string(const T& val) {
    std::ostringstream oss;
    oss << val;
    return oss.str();
}

// 2. Parser des chaînes complexes
std::string csv = "Jean,Dupont,42,Paris";
std::istringstream ss(csv);
std::string prenom, nom, age_str, ville;
std::getline(ss, prenom, ',');
std::getline(ss, nom, ',');
std::getline(ss, age_str, ',');
std::getline(ss, ville, ',');

int age = std::stoi(age_str);

// 3. sprintf-like (avant C++20 std::format)
std::ostringstream oss;
oss << std::setfill('0') << std::setw(4) << 42;
std::string padded = oss.str();  // "0042"

// 4. Construire des messages d'erreur
std::ostringstream err;
err << "Erreur ligne " << 42 << " : valeur " << valeur << " hors limites";
throw std::runtime_error(err.str());
```

---

## Fichiers avec fstream

### En-tête et types de base

```cpp
#include <fstream>
#include <string>

// Trois types principaux :
// ifstream : lecture seule (input file stream)
// ofstream : écriture seule (output file stream)
// fstream  : lecture et écriture

// Modes d'ouverture
// std::ios::in      : lecture
// std::ios::out     : écriture
// std::ios::app     : écriture en ajout (append)
// std::ios::trunc   : tronquer (effacer le fichier existant)
// std::ios::binary  : mode binaire
// std::ios::ate     : se positionner à la fin à l'ouverture
```

### Écriture dans un fichier (ofstream)

```cpp
#include <fstream>
#include <iostream>

int main() {
    // Ouverture (crée ou écrase le fichier)
    std::ofstream fichier("donnees.txt");
    
    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier\n";
        return 1;
    }
    
    // Écriture (même syntaxe que cout)
    fichier << "Ligne 1\n";
    fichier << "Nombre : " << 42 << "\n";
    fichier << "Pi : " << std::fixed << std::setprecision(4) << 3.14159 << "\n";
    
    // Fermeture (automatique à la destruction, mais explicite c'est mieux)
    fichier.close();
    
    // Écriture en mode append (ajout)
    std::ofstream fichier2("donnees.txt", std::ios::app);
    fichier2 << "Ligne ajoutée\n";
    
    return 0;
}
```

### Lecture depuis un fichier (ifstream)

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream fichier("donnees.txt");
    
    if (!fichier) {  // Équivalent à !fichier.is_open() ou fichier.fail()
        std::cerr << "Erreur : fichier introuvable\n";
        return 1;
    }
    
    // Méthode 1 : ligne par ligne
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        std::cout << ligne << "\n";
    }
    
    return 0;
}

// Méthode 2 : mot par mot
{
    std::ifstream f("mots.txt");
    std::string mot;
    while (f >> mot) {
        std::cout << "[" << mot << "]\n";
    }
}

// Méthode 3 : lire le fichier entier d'un coup
{
    std::ifstream f("fichier.txt");
    std::string contenu(
        (std::istreambuf_iterator<char>(f)),
        std::istreambuf_iterator<char>()
    );
    std::cout << contenu;
}

// Méthode 4 : avec sstream
{
    std::ifstream f("fichier.txt");
    std::ostringstream oss;
    oss << f.rdbuf();
    std::string contenu = oss.str();
}
```

### Lecture et écriture (fstream)

```cpp
#include <fstream>

int main() {
    // Créer le fichier s'il n'existe pas, ou l'ouvrir s'il existe
    std::fstream fichier("donnees.bin",
                         std::ios::in | std::ios::out | std::ios::app);
    
    if (!fichier) { return 1; }
    
    // Écriture
    fichier << "données\n";
    
    // Repositionnement au début pour lecture
    fichier.seekg(0, std::ios::beg);
    
    // Lecture
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        std::cout << ligne << "\n";
    }
    
    return 0;
}
```

### Fichiers binaires

```cpp
#include <fstream>
#include <cstring>

struct Etudiant {
    char nom[50];
    int age;
    double moyenne;
};

int main() {
    // Écriture binaire
    {
        std::ofstream f("etudiants.bin", std::ios::binary);
        
        Etudiant e;
        std::strncpy(e.nom, "Alice", 49);
        e.age = 20;
        e.moyenne = 15.5;
        
        f.write(reinterpret_cast<const char*>(&e), sizeof(e));
    }
    
    // Lecture binaire
    {
        std::ifstream f("etudiants.bin", std::ios::binary);
        
        Etudiant e;
        f.read(reinterpret_cast<char*>(&e), sizeof(e));
        
        if (f) {
            std::cout << "Nom : " << e.nom << "\n";
            std::cout << "Âge : " << e.age << "\n";
            std::cout << "Moy : " << e.moyenne << "\n";
        }
    }
    
    return 0;
}
```

### Navigation dans un fichier

```cpp
std::fstream f("fichier.txt", std::ios::in | std::ios::out);

// Positions de référence
// std::ios::beg : début du fichier
// std::ios::cur : position courante
// std::ios::end : fin du fichier

// seekg : repositionner le curseur de lecture (get)
f.seekg(0, std::ios::beg);   // Aller au début
f.seekg(0, std::ios::end);   // Aller à la fin
f.seekg(10, std::ios::beg);  // Aller à l'offset 10 depuis le début
f.seekg(-5, std::ios::cur);  // Reculer de 5 depuis la position courante

// seekp : repositionner le curseur d'écriture (put)
f.seekp(0, std::ios::beg);

// tellg / tellp : obtenir la position courante
std::streampos pos = f.tellg();
long taille = static_cast<long>(f.seekg(0, std::ios::end).tellg());
```

---

## Gestion d'erreurs de saisie

### Stratégie complète de validation

```cpp
#include <iostream>
#include <limits>
#include <string>

// Fonction générique pour lire un entier avec validation
int lire_entier(const std::string& invite, int min, int max) {
    int valeur;
    
    while (true) {
        std::cout << invite;
        
        if (std::cin >> valeur) {
            // Lecture réussie : vérifier la plage
            if (valeur >= min && valeur <= max) {
                // Vider le reste de la ligne
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return valeur;
            } else {
                std::cout << "Valeur hors plage [" << min << ", " << max << "], réessayez.\n";
            }
        } else {
            // Erreur de format
            std::cout << "Entrée invalide (entier attendu), réessayez.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main() {
    int age = lire_entier("Entrez votre âge (1-150) : ", 1, 150);
    std::cout << "Âge enregistré : " << age << "\n";
    return 0;
}
```

### Validation de différents types

```cpp
// Lire un double
double lire_double(const std::string& invite) {
    double val;
    while (!(std::cin >> val)) {
        std::cout << "Nombre décimal attendu, réessayez : ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return val;
}

// Lire un caractère parmi une liste
char lire_choix(const std::string& invite, const std::string& valides) {
    char c;
    while (true) {
        std::cout << invite;
        std::cin >> c;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        if (valides.find(c) != std::string::npos) {
            return c;
        }
        std::cout << "Choix invalide. Options : " << valides << "\n";
    }
}

// Usage
char reponse = lire_choix("Continuer ? (o/n) : ", "on");
```

### Gestion d'erreurs de fichiers

```cpp
#include <fstream>
#include <stdexcept>

void traiter_fichier(const std::string& chemin) {
    std::ifstream f(chemin);
    
    if (!f.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }
    
    // Activer les exceptions pour les erreurs de flux
    f.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    
    try {
        std::string ligne;
        while (std::getline(f, ligne)) {
            // Traiter la ligne
        }
    } catch (const std::ifstream::failure& e) {
        if (!f.eof()) {  // EOF n'est pas une erreur
            throw std::runtime_error("Erreur de lecture : " + std::string(e.what()));
        }
    }
}

int main() {
    try {
        traiter_fichier("donnees.txt");
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
```

---

## Résumé des concepts clés

### Les objets flux essentiels

| Objet | Type | Usage |
|-------|------|-------|
| `std::cout` | `ostream` | Sortie standard |
| `std::cin` | `istream` | Entrée standard |
| `std::cerr` | `ostream` | Erreurs (non bufferisé) |
| `std::clog` | `ostream` | Journal (bufferisé) |
| `std::ifstream` | `ifstream` | Lecture de fichier |
| `std::ofstream` | `ofstream` | Écriture de fichier |
| `std::fstream` | `fstream` | Lecture+Écriture fichier |
| `std::istringstream` | `istringstream` | Lire depuis chaîne |
| `std::ostringstream` | `ostringstream` | Écrire dans chaîne |

### Recettes essentielles

```cpp
// 1. Lire une ligne entière
std::string ligne;
std::getline(std::cin, ligne);

// 2. Vider le tampon après cin >>
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

// 3. Réinitialiser après une erreur
std::cin.clear();
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

// 4. Lire un fichier ligne par ligne
std::ifstream f("fichier.txt");
std::string ligne;
while (std::getline(f, ligne)) { /* traiter */ }

// 5. Construire une chaîne formatée
std::ostringstream oss;
oss << std::fixed << std::setprecision(2) << valeur;
std::string s = oss.str();
```

### Exemple complet : menu interactif

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

struct Produit {
    std::string nom;
    double prix;
    int quantite;
};

void afficher_tableau(const std::vector<Produit>& produits) {
    std::cout << "\n"
              << std::left
              << std::setw(20) << "Produit"
              << std::right
              << std::setw(10) << "Prix"
              << std::setw(12) << "Quantité"
              << "\n";
    std::cout << std::string(42, '-') << "\n";
    
    for (const auto& p : produits) {
        std::cout << std::left << std::setw(20) << p.nom
                  << std::right
                  << std::setw(9) << std::fixed << std::setprecision(2) << p.prix << "€"
                  << std::setw(12) << p.quantite
                  << "\n";
    }
}

int main() {
    std::vector<Produit> stock = {
        {"Pommes", 1.99, 150},
        {"Oranges", 2.49, 80},
        {"Bananes", 0.99, 200}
    };
    
    afficher_tableau(stock);
    
    return 0;
}
```

---

*Chapitre précédent : [03 - Opérateurs](03-operateurs.md)*  
*Chapitre suivant : [05 - Conditions](05-conditions.md)*
