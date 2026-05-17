# Exercices — Chapitre 3 : Opérateurs et expressions

Ces exercices portent sur les opérateurs arithmétiques, relationnels, logiques, bit à bit et d'affectation composée. Vous apprendrez à maîtriser la priorité des opérateurs et à manipuler les bits directement.

---

## Exercice 1 — Priorité des opérateurs ⭐

**Objectif :** Comprendre l'ordre d'évaluation des expressions.

Sans exécuter le code, prédisez le résultat de chaque expression, puis vérifiez en compilant.

```cpp
int a = 10, b = 3, c = 2;

int r1 = a + b * c;          // ?
int r2 = (a + b) * c;        // ?
int r3 = a / b + c;          // ?
int r4 = a % b + b % c;      // ?
bool r5 = a > b && b > c;    // ?
bool r6 = a > b || b > c * 5; // ?
```

**À faire :**
1. Notez vos prédictions dans des commentaires.
2. Écrivez le programme qui affiche chaque résultat.
3. Expliquez dans un commentaire pourquoi `r3` ne vaut pas `3.33`.

**Sortie attendue :**
```
r1 = 16
r2 = 26
r3 = 5
r4 = 2
r5 = 1
r6 = 1
```

**Starter code :**

```cpp
#include <iostream>

int main() {
    int a = 10, b = 3, c = 2;

    int r1 = a + b * c;           // prédit : ?
    int r2 = (a + b) * c;         // prédit : ?
    int r3 = a / b + c;           // prédit : ?
    int r4 = a % b + b % c;       // prédit : ?
    bool r5 = a > b && b > c;     // prédit : ?
    bool r6 = a > b || b > c * 5; // prédit : ?

    // Affichez les résultats
    return 0;
}
```

---

## Exercice 2 — Manipulation de bits avec des drapeaux ⭐⭐

**Objectif :** Utiliser les opérateurs bit à bit pour gérer des options (flags).

Vous gérez les permissions d'un fichier avec des bits :

```cpp
const uint8_t LECTURE    = 0b00000001; // bit 0
const uint8_t ECRITURE   = 0b00000010; // bit 1
const uint8_t EXECUTION  = 0b00000100; // bit 2
const uint8_t MASQUE_RWX = 0b00000111;
```

**À faire :**
1. Créez une variable `permissions` initialisée à `0`.
2. Activez les droits de lecture et d'écriture (utilisez `|=`).
3. Vérifiez si le droit d'exécution est activé (utilisez `&`).
4. Supprimez le droit d'écriture (utilisez `&=` et `~`).
5. Affichez les permissions sous forme binaire et leur signification.

**Sortie attendue :**
```
Permissions initiales  : 00000000
Après lecture+écriture : 00000011
Exécution activée ?    : Non
Après retrait écriture : 00000001
Lecture   : Oui
Écriture  : Non
Exécution : Non
```

**Indice :** Pour afficher en binaire, utilisez `std::bitset<8>` de `<bitset>`.

---

## Exercice 3 — Chaîne d'affectations composées ⭐⭐

**Objectif :** Maîtriser les opérateurs `+=`, `-=`, `*=`, `/=`, `%=`, `<<=`, `>>=`.

Partez de `x = 100` et appliquez les transformations suivantes dans l'ordre, en affichant `x` après chacune :

| Opération    | Description                    |
|--------------|--------------------------------|
| `x += 50`    | Ajoutez 50                     |
| `x -= 30`    | Soustrayez 30                  |
| `x *= 2`     | Multipliez par 2               |
| `x /= 5`     | Divisez par 5                  |
| `x %= 7`     | Modulo 7                       |
| `x <<= 3`    | Décalage gauche de 3 bits      |
| `x >>= 1`    | Décalage droit de 1 bit        |

**Sortie attendue :**
```
Départ     : x = 100
+= 50      : x = 150
-= 30      : x = 120
*= 2       : x = 240
/= 5       : x = 48
%= 7       : x = 6
<<= 3      : x = 48
>>= 1      : x = 24
```

---

## Exercice 4 — Évaluateur d'expressions ⭐⭐⭐

**Objectif :** Combiner lecture d'entrée, opérateurs et affichage formaté.

Écrivez un programme qui lit deux entiers et un opérateur (`+`, `-`, `*`, `/`, `%`), puis affiche le résultat.

**Exemple d'exécution :**
```
Entrez : 17 % 5
Résultat : 17 % 5 = 2
```

**Exigences :**
- Lisez l'expression sous la forme `a op b` avec `std::cin`.
- Gérez la division par zéro : affichez `Erreur : division par zéro`.
- Pour `/` entre entiers, affichez aussi le résultat réel (double) :
  ```
  Entrez : 7 / 2
  Résultat entier : 7 / 2 = 3
  Résultat réel   : 7 / 2 = 3.50
  ```
- Pour un opérateur inconnu, affichez `Opérateur inconnu`.

**Starter code :**

```cpp
#include <iostream>
#include <iomanip>

int main() {
    int a, b;
    char op;

    std::cout << "Entrez : ";
    std::cin >> a >> op >> b;

    // Évaluez selon op
    // ...

    return 0;
}
```

---

## Exercice 5 — Manipulation avancée de bits ⭐⭐⭐⭐⭐

**Objectif :** Comprendre les techniques classiques de manipulation de bits.

Implémentez les fonctions suivantes **sans utiliser de boucle ni de condition** (sauf là où c'est indiqué) et testez-les :

**Partie A — Bit isolé :**
```cpp
// Retourne 1 si le bit n du nombre x est à 1, 0 sinon
int get_bit(uint32_t x, int n);

// Met le bit n de x à 1
uint32_t set_bit(uint32_t x, int n);

// Met le bit n de x à 0
uint32_t clear_bit(uint32_t x, int n);

// Inverse le bit n de x
uint32_t toggle_bit(uint32_t x, int n);
```

**Partie B — Propriétés numériques :**
```cpp
// Retourne true si x est une puissance de 2
bool is_power_of_two(uint32_t x);

// Compte le nombre de bits à 1 (population count) sans std::popcount
int count_bits(uint32_t x);

// Retourne x avec ses bits miroirs (ex: 0b1010 -> 0b0101 sur 8 bits)
uint8_t reverse_bits(uint8_t x);
```

**Tests attendus :**
```
get_bit(0b1010, 1)   = 1
get_bit(0b1010, 0)   = 0
set_bit(0b1010, 0)   = 11 (0b1011)
clear_bit(0b1011, 1) = 9  (0b1001)
toggle_bit(0b1010,2) = 14 (0b1110)
is_power_of_two(16)  = true
is_power_of_two(15)  = false
count_bits(0b1011011)= 5
reverse_bits(0b10110000) = 0b00001101
```
