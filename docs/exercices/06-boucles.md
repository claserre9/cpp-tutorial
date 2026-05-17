# Exercices — Chapitre 6 : Boucles

Ces exercices couvrent `for`, `while`, `do/while`, les boucles imbriquées et les instructions `break`/`continue`. Vous apprendrez à itérer efficacement sur des séquences et à construire des algorithmes classiques.

---

## Exercice 1 — Table de multiplication ⭐

**Objectif :** Utiliser des boucles imbriquées pour produire un tableau.

Demandez un entier N (1 à 12) et affichez la table de multiplication de N de 1 à 12, puis affichez le tableau complet des tables de 1 à N.

**Table de 7 :**
```
Table de multiplication de 7 :
 7 ×  1 =   7
 7 ×  2 =  14
 7 ×  3 =  21
 ...
 7 × 12 =  84
```

**Tableau N×N (pour N=5) :**
```
    │  1   2   3   4   5
 ───┼────────────────────
  1 │  1   2   3   4   5
  2 │  2   4   6   8  10
  3 │  3   6   9  12  15
  4 │  4   8  12  16  20
  5 │  5  10  15  20  25
```

**Exigences :**
- Chaque nombre occupe 3 caractères (utilisez `std::setw(3)`).
- La ligne d'en-tête et la séparation sont générées par la boucle.

---

## Exercice 2 — Crible d'Ératosthène ⭐⭐

**Objectif :** Implémenter un algorithme classique avec un tableau booléen.

Lisez un entier N et affichez tous les nombres premiers jusqu'à N en utilisant le crible d'Ératosthène.

**Algorithme :**
1. Créez un tableau `bool estPremier[N+1]` initialisé à `true`.
2. `estPremier[0] = estPremier[1] = false`.
3. Pour chaque `i` de 2 à √N : si `estPremier[i]`, marquez tous ses multiples comme `false`.
4. Affichez tous les indices où `estPremier[i]` est `true`.

**Exemple pour N = 50 :**
```
Nombres premiers jusqu'à 50 :
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
Nombre de premiers trouvés : 15
```

**Bonus :** Affichez les premiers en groupes de 10 par ligne, bien alignés.

**Starter code :**

```cpp
#include <iostream>
#include <vector>
#include <cmath>

int main() {
    int n;
    std::cout << "Chercher les premiers jusqu'à N = ";
    std::cin >> n;

    std::vector<bool> est_premier(n + 1, true);
    est_premier[0] = est_premier[1] = false;

    for (int i = 2; i <= static_cast<int>(std::sqrt(n)); ++i) {
        if (est_premier[i]) {
            // Marquez les multiples
        }
    }

    // Affichez les résultats
    return 0;
}
```

---

## Exercice 3 — Triangle de Pascal ⭐⭐⭐

**Objectif :** Construire un tableau 2D avec des boucles imbriquées.

Générez et affichez le triangle de Pascal jusqu'à la ligne N.

**Pour N = 7 :**
```
         1
        1 1
       1 2 1
      1 3 3 1
     1 4 6 4 1
    1 5 10 10 5 1
   1 6 15 20 15 6 1
```

**Règle :** Chaque valeur est la somme des deux valeurs au-dessus d'elle.

**Exigences :**
- Centrez le triangle horizontalement.
- Chaque nombre occupe assez d'espace pour les grandes valeurs.
- Pour N ≤ 15, les valeurs peuvent atteindre 3003 (4 chiffres).

**Starter code :**

```cpp
#include <iostream>
#include <vector>
#include <iomanip>

int main() {
    int n;
    std::cout << "Nombre de lignes : ";
    std::cin >> n;

    // triangle[i][j] = C(i, j)
    std::vector<std::vector<long long>> triangle(n, std::vector<long long>(n, 0));

    // Construisez le triangle
    triangle[0][0] = 1;
    for (int i = 1; i < n; ++i) {
        // ...
    }

    // Affichez avec centrage
    return 0;
}
```

---

## Exercice 4 — Suite de Fibonacci itérative ⭐⭐⭐

**Objectif :** Calculer des suites numériques avec une boucle et détecter des motifs.

**Partie A :** Affichez les N premiers termes de la suite de Fibonacci :
```
F(0)  = 0
F(1)  = 1
F(2)  = 1
F(3)  = 2
...
F(20) = 6765
```

**Partie B :** Calculez et affichez le rapport F(n)/F(n-1) pour n ≥ 2 jusqu'à n = 20. Observez la convergence vers le nombre d'or φ ≈ 1.6180339887.

```
F(20)/F(19) = 6765/4181 ≈ 1.61803398...
```

**Partie C :** Trouvez le premier terme de Fibonacci qui dépasse 1 000 000. Utilisez une boucle `while`.

**Partie D :** Déterminez si un nombre donné par l'utilisateur est un nombre de Fibonacci.

---

## Exercice 5 — Impression de motifs ⭐⭐⭐⭐⭐

**Objectif :** Maîtriser les boucles imbriquées complexes pour générer des motifs géométriques.

Écrivez un programme qui affiche les 5 motifs suivants selon le choix de l'utilisateur (paramètre N = taille) :

**Motif 1 — Diamant (N=5) :**
```
    *
   ***
  *****
 *******
*********
 *******
  *****
   ***
    *
```

**Motif 2 — Damier (N=5) :**
```
# # # # #
 # # # # 
# # # # #
 # # # # 
# # # # #
```

**Motif 3 — Spirale carrée (N=5) :**
```
1 1 1 1 1
4 0 0 0 2
4 0 0 0 2
4 0 0 0 2
3 3 3 3 2
```
*(Bords : 1=haut, 2=droite, 3=bas, 4=gauche, 0=intérieur)*

**Motif 4 — Triangle de chiffres (N=5) :**
```
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

**Motif 5 — Losange creux (N=5) :**
```
    *
   * *
  *   *
 *     *
*       *
 *     *
  *   *
   * *
    *
```

**Exigences :**
- Lisez le numéro du motif (1–5) et la taille N (3–15).
- Gérez les entrées invalides.
- Chaque motif est généré par des boucles imbriquées (pas de chaînes codées en dur).
