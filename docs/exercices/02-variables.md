# Exercices — Chapitre 2 : Variables et types

Ces exercices couvrent la déclaration de variables, les types fondamentaux (`int`, `double`, `char`, `bool`, `std::string`), les conversions implicites/explicites et les limites des types. Vous apprendrez à choisir le bon type pour chaque situation.

---

## Exercice 1 — Échange de variables ⭐

**Objectif :** Comprendre l'affectation et la notion de variable temporaire.

Déclarez deux variables entières `a = 42` et `b = 17`. Échangez leurs valeurs **sans utiliser une troisième variable**, puis avec une variable temporaire. Affichez les valeurs avant et après chaque méthode.

**Sortie attendue :**

```
Avant échange : a = 42, b = 17
Méthode 1 (sans temp) : a = 17, b = 42
Réinitialisation : a = 42, b = 17
Méthode 2 (avec temp) : a = 17, b = 42
```

**Indice pour la méthode sans variable temporaire :**
```
a = a + b;
b = a - b;
a = a - b;
```

**Starter code :**

```cpp
#include <iostream>

int main() {
    int a = 42, b = 17;

    std::cout << "Avant échange : a = " << a << ", b = " << b << "\n";

    // Méthode 1 : sans variable temporaire
    // ...

    std::cout << "Méthode 1 (sans temp) : a = " << a << ", b = " << b << "\n";

    // Réinitialiser
    a = 42; b = 17;

    // Méthode 2 : avec variable temporaire
    // ...

    std::cout << "Méthode 2 (avec temp) : a = " << a << ", b = " << b << "\n";
    return 0;
}
```

---

## Exercice 2 — Convertisseur de températures ⭐⭐

**Objectif :** Utiliser des variables `double` et appliquer des formules mathématiques.

Écrivez un programme qui lit une température en degrés Celsius et l'affiche convertie en :
- Fahrenheit : `F = C × 9/5 + 32`
- Kelvin     : `K = C + 273.15`

**Exemple d'exécution :**

```
Entrez une température en Celsius : 100
100 °C = 212.00 °F
100 °C = 373.15 K
```

**Ensuite**, ajoutez la conversion inverse : lisez une valeur en Fahrenheit et convertissez-la en Celsius.

**Exigences :**
- Affichez toujours 2 décimales.
- Déclarez des constantes nommées pour `9.0/5.0` et `32` si possible (utilisez `const double`).

---

## Exercice 3 — Calculateur d'IMC ⭐⭐

**Objectif :** Manipuler des types numériques et interpréter un résultat.

Lisez le poids (en kg) et la taille (en mètres) d'une personne, puis calculez et affichez son Indice de Masse Corporelle (IMC).

**Formule :** `IMC = poids / (taille × taille)`

Affichez l'IMC avec 1 décimale et la catégorie correspondante :

| IMC           | Catégorie              |
|---------------|------------------------|
| < 18.5        | Sous-poids             |
| 18.5 à 24.99  | Poids normal           |
| 25.0 à 29.99  | Surpoids               |
| >= 30.0       | Obésité                |

**Exemple d'exécution :**

```
Poids (kg) : 70
Taille (m) : 1.75
IMC : 22.9 — Poids normal
```

**Note :** Pour l'instant, utilisez une condition `if/else` simple même si ce n'est pas encore le chapitre 5 — ou affichez seulement l'IMC numérique.

---

## Exercice 4 — Aire du cercle et du disque ⭐⭐⭐

**Objectif :** Utiliser `const`, `auto`, et la bibliothèque `<numbers>` (C++20).

Écrivez un programme qui lit le rayon d'un cercle (en cm) et affiche :
- La circonférence : `C = 2 × π × r`
- L'aire du disque : `A = π × r²`
- Le volume d'une sphère de même rayon : `V = (4/3) × π × r³`

Utilisez `std::numbers::pi` (C++20) pour la constante π.

**Exemple d'exécution :**

```
Rayon (cm) : 5
Circonférence : 31.416 cm
Aire du disque : 78.540 cm²
Volume de la sphère : 523.599 cm³
```

**Starter code :**

```cpp
#include <iostream>
#include <numbers>   // std::numbers::pi (C++20)
#include <iomanip>
#include <cmath>

int main() {
    double rayon;
    std::cout << "Rayon (cm) : ";
    std::cin >> rayon;

    const double pi = std::numbers::pi;

    // Calculez et affichez
    // ...

    return 0;
}
```

---

## Exercice 5 — Limites des types et débordement ⭐⭐⭐⭐⭐

**Objectif :** Comprendre les limites des types entiers et le comportement en cas de débordement.

**Partie A — Affichage des limites :**

Utilisez `<limits>` et `<cstdint>` pour afficher dans un tableau les limites de : `int8_t`, `uint8_t`, `int16_t`, `uint16_t`, `int32_t`, `uint32_t`, `int64_t`, `uint64_t`.

```
Type         | Min                  | Max
-------------|----------------------|---------------------
int8_t       |                 -128 |                  127
uint8_t      |                    0 |                  255
...
```

**Partie B — Démonstration du débordement :**

```cpp
uint8_t x = 255;
x++;
// Que vaut x ?
```

Affichez la valeur de `x` après l'incrémentation et expliquez pourquoi dans un commentaire.

**Partie C — Calcul sécurisé :**

Lisez deux entiers 32 bits `a` et `b`. Avant d'en calculer la somme, vérifiez qu'aucun débordement ne se produira en utilisant les limites de `int32_t`. Affichez soit le résultat, soit un message d'avertissement de débordement.

**Starter code :**

```cpp
#include <iostream>
#include <limits>
#include <cstdint>
#include <iomanip>

int main() {
    // Partie A
    std::cout << std::left
              << std::setw(13) << "Type"
              << "| " << std::setw(21) << "Min"
              << "| " << "Max\n";
    std::cout << std::string(55, '-') << "\n";

    // Affichez int8_t
    std::cout << std::setw(13) << "int8_t"
              << "| " << std::setw(21)
              << static_cast<int>(std::numeric_limits<int8_t>::min())
              << "| "
              << static_cast<int>(std::numeric_limits<int8_t>::max())
              << "\n";
    // Continuez pour les autres types...

    // Partie B
    uint8_t x = 255;
    x++;
    std::cout << "\nDébordement uint8_t : 255 + 1 = "
              << static_cast<int>(x) << "\n";

    // Partie C
    int32_t a, b;
    std::cout << "Entrez deux entiers 32 bits : ";
    std::cin >> a >> b;
    // Vérification et calcul...

    return 0;
}
```
