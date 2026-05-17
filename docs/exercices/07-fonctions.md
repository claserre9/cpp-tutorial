# Exercices — Chapitre 7 : Fonctions

Ces exercices couvrent la définition et l'appel de fonctions, les paramètres par valeur et par référence, la récursivité, la surcharge et les fonctions `inline`. Vous apprendrez à décomposer un problème en sous-programmes réutilisables.

---

## Exercice 1 — Factorielle récursive ⭐

**Objectif :** Écrire une première fonction récursive simple.

Implémentez la fonction `factorielle` de deux façons :
1. **Version itérative** : avec une boucle `for`.
2. **Version récursive** : la fonction s'appelle elle-même.

```cpp
long long factorielle_iterative(int n);
long long factorielle_recursive(int n);
```

**Testez** pour n = 0 à 20. Affichez les deux résultats côte à côte et vérifiez qu'ils sont identiques.

**Sortie attendue :**
```
n  │ Itératif        │ Récursif
---|-----------------|----------------
0  │               1 │               1
1  │               1 │               1
2  │               2 │               2
3  │               6 │               6
...
20 │ 2432902008176640000 │ 2432902008176640000
```

**Exigences :**
- Gérez le cas n < 0 : retournez -1 ou lancez une exception (au choix).
- Notez pourquoi n > 20 déborde pour `long long`.

---

## Exercice 2 — Puissance avec exponentiation rapide ⭐⭐

**Objectif :** Implémenter un algorithme efficace récursivement.

La fonction puissance naïve fait N multiplications. L'exponentiation rapide n'en fait que log₂(N) :

```
power(x, 0)   = 1
power(x, n)   = power(x, n/2)² si n est pair
power(x, n)   = x × power(x, n-1) si n est impair
```

Implémentez :
```cpp
double power_naive(double base, int exp);
double power_fast(double base, int exp);
```

Comparez leurs résultats et affichez le nombre d'opérations de chacune.

**Tests :**
```
power_fast(2, 10)  = 1024  (4 multiplications)
power_fast(3, 15)  = 14348907  (6 multiplications)
power_fast(2, -5)  = 0.03125  (gérez les exposants négatifs)
```

**Bonus :** Implémentez une version pour entiers avec modulo : `long long power_mod(long long base, long long exp, long long mod)`.

---

## Exercice 3 — Inversion de chaîne ⭐⭐

**Objectif :** Manipuler des chaînes avec des fonctions et des références.

Implémentez les fonctions suivantes :

```cpp
// Inverse une chaîne (modifie en place via référence)
void inverser(std::string& s);

// Retourne une nouvelle chaîne inversée (sans modifier l'original)
std::string inverse(const std::string& s);

// Vérifie si une chaîne est un palindrome (insensible à la casse)
bool est_palindrome(const std::string& s);

// Compte les occurrences d'un caractère dans une chaîne
int compter(const std::string& s, char c);
```

**Tests :**
```
inverser("Bonjour") → "ruojnoB"
inverse("Bonjour")  → "ruojnoB" (original inchangé)
est_palindrome("Kayak")    → true
est_palindrome("Radar")    → true
est_palindrome("Bonjour")  → false
est_palindrome("A man a plan a canal Panama") → ?
compter("Mississippi", 's') → 4
```

---

## Exercice 4 — Recherche binaire ⭐⭐⭐

**Objectif :** Implémenter un algorithme de recherche efficace et comprendre la récursivité.

La recherche binaire trouve un élément dans un tableau **trié** en O(log n) :

```cpp
// Version itérative : retourne l'indice ou -1
int recherche_binaire(const std::vector<int>& tableau, int cible);

// Version récursive
int recherche_binaire_rec(const std::vector<int>& tableau,
                           int cible, int gauche, int droit);
```

**Testez avec :**
- Tableau : `{2, 5, 8, 12, 16, 23, 38, 56, 72, 91}`
- Recherches : 23 (trouvé à l'indice 5), 50 (non trouvé), 2 (premier), 91 (dernier)

Affichez l'indice trouvé et le nombre de comparaisons effectuées.

**Bonus :** Implémentez `recherche_binaire_generalisee` qui retourne l'indice d'insertion si l'élément est absent (comme `std::lower_bound`).

---

## Exercice 5 — Tri rapide (Quicksort) ⭐⭐⭐⭐⭐

**Objectif :** Implémenter le tri rapide récursif et le comparer à d'autres algorithmes.

**Partie A :** Implémentez les trois algorithmes de tri :

```cpp
void tri_bulles(std::vector<int>& v);
void tri_insertion(std::vector<int>& v);
void tri_rapide(std::vector<int>& v, int gauche, int droit);
```

Le tri rapide utilise une stratégie de partition autour d'un pivot :
1. Choisissez `v[droit]` comme pivot.
2. Réarrangez le tableau : tous les éléments < pivot à gauche, > pivot à droite.
3. Placez le pivot à sa position finale.
4. Récursez sur les deux sous-tableaux.

**Partie B :** Benchmark comparatif sur des tableaux de taille 100, 1000, 10000 :
- Tableau aléatoire
- Tableau déjà trié
- Tableau trié en ordre inverse

```
Algorithme    │ N=100  │ N=1000   │ N=10000
--------------|--------|----------|----------
Tri bulles    │  45 µs │  4521 µs │ 452100 µs
Tri insertion │  12 µs │   890 µs │  89000 µs
Tri rapide    │   3 µs │    42 µs │    520 µs
```

**Partie C :** Implémentez une version générique avec un comparateur :
```cpp
template<typename T, typename Compare>
void tri_rapide(std::vector<T>& v, Compare comp);
```

Utilisez-la pour trier des chaînes par longueur, puis alphabétiquement.
