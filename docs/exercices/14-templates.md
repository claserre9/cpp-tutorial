# Exercices — Chapitre 14 : Templates

Ces exercices couvrent les templates de fonctions, de classes, la spécialisation, les templates variadiques, les concepts C++20 et la métaprogrammation template de base.

---

## Exercice 1 — Tri générique avec template de fonction ⭐⭐

**Objectif :** Écrire des fonctions génériques fonctionnant sur n'importe quel type comparable.

Implémentez ces fonctions templates :

```cpp
template<typename T>
void echanger(T& a, T& b);

template<typename T>
T valeur_min(const T& a, const T& b);

template<typename T>
T valeur_max(const T& a, const T& b);

template<typename T>
T clamp(const T& val, const T& min_val, const T& max_val);

// Tri à bulles générique
template<typename T>
void trier(std::vector<T>& v);

// Trier avec comparateur personnalisé
template<typename T, typename Compare>
void trier(std::vector<T>& v, Compare comp);
```

**Testez** avec `int`, `double`, `std::string`, et une structure `Point2D {double x, y; double distance_origine() const;}`.

**Sortie attendue :**
```
Entiers  : [1, 2, 3, 5, 8, 13]
Doubles  : [0.1, 1.4, 2.7, 3.14, 9.8]
Chaînes  : ["apple", "banana", "cherry", "date"]
Points   : [(0,0), (1,1), (2,3), (3,4)]  // triés par distance
```

---

## Exercice 2 — Élément maximum template ⭐⭐

**Objectif :** Écrire un template avec itérateurs et concepts C++20.

```cpp
// Version basique
template<typename T>
const T& max_element(const std::vector<T>& v);

// Version avec itérateurs (comme std::max_element)
template<typename Iterator>
Iterator max_element(Iterator debut, Iterator fin);

// Version avec concept C++20
template<std::totally_ordered T>
const T& max_safe(const std::vector<T>& v); // Lance si vide

// Version avec prédicat
template<typename Iterator, typename Compare>
Iterator max_element(Iterator debut, Iterator fin, Compare comp);
```

**Testez** avec des conteneurs variés : `std::vector`, `std::array`, `std::list`.

**Bonus :** Implémentez `min_max_element` qui retourne une paire `{iterateur_min, iterateur_max}` en un seul parcours.

---

## Exercice 3 — TypeList (métaprogrammation) ⭐⭐⭐

**Objectif :** Manipuler des listes de types à la compilation.

```cpp
// Liste de types
template<typename... Types>
struct TypeList {};

// Taille d'une TypeList
template<typename List>
struct Taille;

// Premier élément
template<typename List>
struct Premier;

// Reste de la liste (sans le premier)
template<typename List>
struct Reste;

// Concaténation
template<typename List1, typename List2>
struct Concatener;

// Contient un type ?
template<typename List, typename T>
struct Contient;

// Index d'un type dans la liste
template<typename List, typename T>
struct IndexDe;
```

**Utilisation :**
```cpp
using MesTypes = TypeList<int, double, std::string, char>;

static_assert(Taille<MesTypes>::valeur == 4);
static_assert(std::is_same_v<Premier<MesTypes>::type, int>);
static_assert(Contient<MesTypes, double>::valeur == true);
static_assert(IndexDe<MesTypes, std::string>::valeur == 2);
```

---

## Exercice 4 — StaticArray<T,N> ⭐⭐⭐

**Objectif :** Créer un tableau à taille fixe générique similaire à `std::array`.

```cpp
template<typename T, std::size_t N>
class StaticArray {
public:
    StaticArray() = default;
    StaticArray(std::initializer_list<T> init);

    T& operator[](std::size_t i);
    const T& operator[](std::size_t i) const;
    T& at(std::size_t i);  // Avec vérification des bornes

    constexpr std::size_t size() const noexcept;
    bool empty() const noexcept;

    T* begin() noexcept;
    T* end() noexcept;
    const T* begin() const noexcept;
    const T* end() const noexcept;

    void fill(const T& valeur);

    // Algorithmes intégrés
    T& min_element();
    T& max_element();
    T somme() const requires std::is_arithmetic_v<T>;

    template<typename U, std::size_t M>
    friend std::ostream& operator<<(std::ostream& os, const StaticArray<U,M>& a);

private:
    T donnees_[N];
};
```

**Tests :**
```cpp
StaticArray<int, 5> arr = {3, 1, 4, 1, 5};
arr.fill(0);
StaticArray<double, 3> vect = {1.0, 2.0, 3.0};
std::cout << vect.somme(); // 6.0
```

---

## Exercice 5 — Implémentation de type traits ⭐⭐⭐⭐⭐

**Objectif :** Comprendre et recréer des type traits de la bibliothèque standard.

Implémentez sans utiliser `<type_traits>` :

```cpp
// Valeur booléenne constante
template<bool B>
struct bool_constant { static constexpr bool value = B; };

using true_type  = bool_constant<true>;
using false_type = bool_constant<false>;

// is_same : deux types identiques ?
template<typename T, typename U>
struct is_same : false_type {};
template<typename T>
struct is_same<T, T> : true_type {};

// is_pointer : est-ce un pointeur ?
template<typename T> struct is_pointer : false_type {};
template<typename T> struct is_pointer<T*> : true_type {};

// remove_const : supprime le const
template<typename T> struct remove_const { using type = T; };
template<typename T> struct remove_const<const T> { using type = T; };

// is_integral : int, char, long, etc.
// conditional<B, T, F> : T si B, F sinon
// enable_if<B, T> : T si B, sinon pas de type (SFINAE)
```

Puis implémentez une fonction `imprimer_type` qui, à la compilation, choisit le bon format d'affichage selon le type :
```cpp
template<typename T>
void imprimer_type(const T& val);
// Entier  → "int: 42"
// Flottant → "float: 3.14000"
// Pointeur → "ptr: 0x..."
// Autre    → "objet: ..."
```

**Tests :**
```cpp
static_assert(is_same<int, int>::value);
static_assert(!is_same<int, double>::value);
static_assert(is_pointer<int*>::value);
static_assert(!is_pointer<int>::value);
static_assert(std::is_same_v<remove_const<const int>::type, int>);
```
