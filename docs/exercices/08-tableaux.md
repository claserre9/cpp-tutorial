# Exercices — Chapitre 8 : Tableaux et chaînes

Ces exercices portent sur les tableaux C classiques, `std::vector`, `std::string`, `std::array` et les algorithmes de base sur ces structures. Vous consoliderez votre maîtrise des données séquentielles.

---

## Exercice 1 — Statistiques sur un tableau ⭐

**Objectif :** Calculer les statistiques descriptives de base sur un `std::vector`.

Lisez N valeurs réelles et calculez : minimum, maximum, somme, moyenne, variance et écart-type.

**Formules :**
- Variance : `σ² = (1/N) × Σ(xᵢ - x̄)²`
- Écart-type : `σ = √σ²`

**Exemple pour {4.0, 8.0, 15.0, 16.0, 23.0, 42.0} :**
```
Saisir N valeurs (fin avec Ctrl+D ou 0 valeurs) :
Entrée : 4 8 15 16 23 42

=== Statistiques ===
N           : 6
Minimum     : 4.00
Maximum     : 42.00
Somme       : 108.00
Moyenne     : 18.00
Variance    : 158.00
Écart-type  : 12.57
Médiane     : 15.50
```

**Exigences :**
- Calculez la médiane (valeur du milieu si N impair, moyenne des deux valeurs médianes si N pair).
- Triez le vecteur pour la médiane (vous pouvez utiliser `std::sort`).
- Affichez 2 décimales.

---

## Exercice 2 — Pile (Stack) avec un vecteur ⭐⭐

**Objectif :** Simuler une structure de données pile avec `std::vector`.

Implémentez une pile d'entiers avec les opérations suivantes :

```cpp
void push(std::vector<int>& pile, int valeur);
int  pop(std::vector<int>& pile);    // retire et retourne le sommet
int  top(const std::vector<int>& pile); // consulte le sommet
bool est_vide(const std::vector<int>& pile);
void afficher(const std::vector<int>& pile);
```

**Application :** Utilisez votre pile pour vérifier si une expression est **bien parenthésée** :
- `((a + b) * (c - d))` → Bien parenthésée
- `((a + b) * c - d))` → Mal parenthésée (parenthèse fermante en trop)
- `((a + b) * (c - d)` → Mal parenthésée (parenthèse ouvrante non fermée)
- Gérez aussi `[]` et `{}` : `{[a + b] * (c)}` → Bien

**Exemple :**
```
Expression : {[a + b] * (c - d)}
Analyse caractère par caractère :
  '{' → push, pile = ['{']
  '[' → push, pile = ['{', '[']
  ']' → pop '{' ? Non, pop '[' → OK, pile = ['{']
  '(' → push, pile = ['{', '(']
  ')' → pop '(' → OK, pile = ['{']
  '}' → pop '{' → OK, pile = []
Résultat : Expression bien parenthésée ✓
```

---

## Exercice 3 — Détection de palindrome ⭐⭐

**Objectif :** Manipuler les chaînes avec diverses méthodes.

Écrivez les fonctions :

```cpp
// Nettoie une phrase (garde seulement les lettres, met en minuscules)
std::string nettoyer(const std::string& s);

// Vérifie si s est un palindrome
bool est_palindrome(const std::string& s);

// Trouve le plus long sous-palindrome dans s
std::string plus_long_palindrome(const std::string& s);
```

**Tests :**
```
"Kayak"                              → palindrome
"Un vélo foncé"                      → pas palindrome
"A man a plan a canal Panama"        → palindrome (après nettoyage)
"Able was I ere I saw Elba"          → palindrome
"racecar"                            → palindrome
"abacaba"                            → plus long palindrome : "abacaba" (lui-même)
"abcbabcbabcba"                      → plus long palindrome : ?
```

---

## Exercice 4 — Comptage de mots ⭐⭐⭐

**Objectif :** Utiliser `std::map` (anticipation) ou un vecteur de paires pour compter des occurrences.

Lisez un texte (plusieurs lignes jusqu'à une ligne vide) et affichez :
1. Le nombre total de mots.
2. Le nombre de mots uniques.
3. Les 10 mots les plus fréquents avec leur nombre d'occurrences.
4. La longueur moyenne des mots.

**Exemple :**
```
Entrez votre texte (ligne vide pour terminer) :
le chat et le chien jouent le chat mange le chien court

=== Analyse du texte ===
Total de mots        : 12
Mots uniques         : 7
Longueur moyenne     : 4.08 caractères

Top 10 mots :
  1. le         (4 fois)
  2. chat       (2 fois)
  3. chien      (2 fois)
  4. et         (1 fois)
  5. jouent     (1 fois)
  6. mange      (1 fois)
  7. court      (1 fois)
```

**Note :** Si vous n'avez pas encore vu `std::map`, utilisez un `std::vector<std::pair<std::string, int>>` et cherchez manuellement.

---

## Exercice 5 — Chiffrement de César ⭐⭐⭐⭐⭐

**Objectif :** Manipuler les caractères, créer un système chiffrement/déchiffrement complet.

Le chiffre de César décale chaque lettre de l'alphabet de N positions.

**Partie A — Implémentation de base :**
```cpp
std::string chiffrer_cesar(const std::string& texte, int decalage);
std::string dechiffrer_cesar(const std::string& chiffre, int decalage);
```

**Partie B — Analyse de fréquences :**

Pour casser un chiffre de César sans connaître la clé :
1. Comptez la fréquence de chaque lettre dans le texte chiffré.
2. La lettre la plus fréquente correspond probablement à 'e' (en français) ou 'e'/'t' (en anglais).
3. Déduisez le décalage et déchiffrez.

Implémentez `int deviner_decalage(const std::string& texte_chiffre)`.

**Partie C — Chiffre de Vigenère :**

Le chiffre de Vigenère utilise un mot-clé (ex: "CLE") et applique un décalage différent pour chaque position :
```cpp
std::string chiffrer_vigenere(const std::string& texte, const std::string& cle);
std::string dechiffrer_vigenere(const std::string& chiffre, const std::string& cle);
```

**Tests :**
```
chiffrer_cesar("Bonjour le monde", 3) → "Erqmrxu oh prqgh"
dechiffrer_cesar("Erqmrxu oh prqgh", 3) → "Bonjour le monde"
chiffrer_vigenere("ATTAQUE", "CLE") → "CVVCSWG"
```

**Exigences :**
- Gérez les majuscules et minuscules séparément.
- Préservez les espaces et ponctuation (ne les chiffrez pas).
- Le décalage peut être négatif ou > 26 (utilisez le modulo).
