# Exercices — Chapitre 9 : Pointeurs et références

Ces exercices couvrent les pointeurs bruts, l'arithmétique de pointeurs, les références, la mémoire dynamique (`new`/`delete`) et les pointeurs de fonctions. Vous comprendrez la gestion manuelle de la mémoire avant d'aborder les pointeurs intelligents.

---

## Exercice 1 — Échange via pointeurs ⭐

**Objectif :** Comprendre le passage par pointeur vs par valeur.

Comparez trois versions de la fonction `echanger` :

```cpp
void echanger_valeur(int a, int b);          // Ne fonctionne pas !
void echanger_pointeur(int* a, int* b);      // Fonctionne
void echanger_reference(int& a, int& b);    // Fonctionne
```

**Programme de test :**
```
=== Test d'échange ===
Avant : a = 10, b = 20

echanger_valeur(a, b) :
  Dans la fonction : a = 20, b = 10
  Après : a = 10, b = 20   ← inchangé !

echanger_pointeur(&a, &b) :
  Adresse de a : 0x7fff...
  Adresse de b : 0x7fff...
  Après : a = 20, b = 10   ← échangé !

echanger_reference(a, b) (reset a=10,b=20) :
  Après : a = 20, b = 10   ← échangé !
```

**Bonus :** Expliquez dans un commentaire pourquoi `echanger_valeur` ne modifie pas les originaux.

---

## Exercice 2 — Tableau dynamique ⭐⭐

**Objectif :** Allouer et libérer de la mémoire dynamiquement.

Implémentez un tableau d'entiers alloué dynamiquement :

```cpp
int* creer_tableau(int taille);           // Alloue avec new[]
void remplir_aleatoire(int* tab, int n, int min, int max);
void afficher(const int* tab, int n);
int  trouver_max(const int* tab, int n);
void trier(int* tab, int n);              // Tri à bulles
void detruire_tableau(int* tab);          // Libère avec delete[]
```

**Démonstration :**
```
Taille du tableau : 8
Tableau initial    : 42 17 93 5 68 31 77 22
Maximum            : 93
Tableau trié       : 5 17 22 31 42 68 77 93
```

**Exigences :**
- Utilisez `new[]` et `delete[]` correctement.
- Vérifiez que `new` n'a pas retourné `nullptr` (cas d'allocation échouée).
- Utilisez Valgrind ou AddressSanitizer pour confirmer l'absence de fuite mémoire.

---

## Exercice 3 — Nœud de liste chaînée ⭐⭐⭐

**Objectif :** Manipuler des structures avec des pointeurs pour créer une liste chaînée simple.

Définissez un nœud et implémentez les opérations de base :

```cpp
struct Noeud {
    int valeur;
    Noeud* suivant;
};

Noeud* creer_noeud(int valeur);
void inserer_debut(Noeud*& tete, int valeur);
void inserer_fin(Noeud*& tete, int valeur);
void supprimer_valeur(Noeud*& tete, int valeur);
void afficher_liste(const Noeud* tete);
int  longueur(const Noeud* tete);
void liberer_liste(Noeud*& tete);
Noeud* inverser_liste(Noeud* tete);
```

**Démonstration :**
```
Insérer en tête : 3, 2, 1 → Liste : 1 → 2 → 3 → NULL
Insérer en fin  : 4, 5    → Liste : 1 → 2 → 3 → 4 → 5 → NULL
Supprimer 3              → Liste : 1 → 2 → 4 → 5 → NULL
Inverser                 → Liste : 5 → 4 → 2 → 1 → NULL
Longueur : 4
```

**Exigences :** Libérez correctement tous les nœuds dans `liberer_liste`.

---

## Exercice 4 — Table de fonctions (dispatch table) ⭐⭐⭐

**Objectif :** Utiliser les pointeurs de fonctions pour créer un mécanisme de dispatch.

Créez une calculatrice utilisant un tableau de pointeurs de fonctions :

```cpp
using OperationFn = double(*)(double, double);
```

**À implémenter :**
1. Définissez les fonctions `add`, `sub`, `mul`, `div_safe`, `pow_custom`, `mod_custom`.
2. Stockez-les dans un `std::map<char, OperationFn>` ou un tableau indexé.
3. Lisez des expressions depuis stdin et évaluez-les.

**Exemple :**
```
Opérations disponibles : + - * / ^ %
Entrez une expression (ex: 5 + 3) : 5 ^ 3
5.00 ^ 3.00 = 125.00

Entrez une expression : 17 % 5
17.00 % 5.00 = 2.00
```

**Bonus :** Implémentez un tableau de pointeurs de fonctions indexé par un `enum` de type d'opération.

---

## Exercice 5 — Classe tableau intelligent (SmartArray) ⭐⭐⭐⭐⭐

**Objectif :** Encapsuler la gestion de mémoire dans une classe.

Implémentez une classe `SmartArray<int>` qui gère dynamiquement un tableau d'entiers avec redimensionnement automatique :

```cpp
class SmartArray {
public:
    SmartArray(int capacite_initiale = 4);
    ~SmartArray();

    void push_back(int valeur);    // Ajoute en fin, redimensionne si nécessaire
    void pop_back();               // Supprime le dernier élément
    int& operator[](int index);    // Accès par indice (vérification des bornes)
    const int& operator[](int index) const;
    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();

    // Itérateurs simplifiés
    int* begin();
    int* end();

private:
    int* donnees_;
    int taille_;
    int capacite_;

    void redimensionner(int nouvelle_capacite);
};
```

**Comportement :**
- Quand `taille_ == capacite_`, doublez la capacité.
- `operator[]` lève `std::out_of_range` si l'indice est invalide.
- Le destructeur libère la mémoire.

**Tests :**
```
SmartArray arr;
arr.push_back(10);
arr.push_back(20);
arr.push_back(30);
// taille=3, capacite=4
arr[1] = 99;
// Contenu : 10 99 30
for (int x : arr) std::cout << x << " "; // Utilise begin()/end()
arr.pop_back();
// taille=2, capacite=4
```

**Bonus :** Ajoutez `insert(int index, int valeur)` et `erase(int index)`.
