# Exercices — Chapitre 21 : Programmation fonctionnelle

## Exercice 1 ⭐ — Map, filter, reduce

Implémentez ces trois fonctions en utilisant la STL :

```cpp
// Retourner un nouveau vecteur avec fn appliqué à chaque élément
template<typename T, typename F>
auto map(const std::vector<T>& v, F fn);

// Retourner les éléments satisfaisant pred
template<typename T, typename P>
std::vector<T> filter(const std::vector<T>& v, P pred);

// Accumuler
template<typename T, typename U, typename F>
U reduce(const std::vector<T>& v, U init, F fn);
```

Utilisez-les pour calculer la somme des carrés des nombres pairs de 1 à 20.

## Exercice 2 ⭐⭐ — Application partielle

Implémentez `partial` qui fixe le premier argument d'une fonction binaire :

```cpp
template<typename F, typename A>
auto partial(F f, A a);

// Utilisation :
auto add10 = partial(std::plus<int>{}, 10);
auto mul3  = partial(std::multiplies<int>{}, 3);
```

Testez avec au moins 5 fonctions partielles différentes sur un vecteur.

## Exercice 3 ⭐⭐⭐ — Composition de fonctions

Implémentez `compose` qui compose deux fonctions (f ∘ g)(x) = f(g(x)) :

```cpp
template<typename F, typename G>
auto compose(F f, G g);

// Et une version variadique pour n fonctions
template<typename F, typename... Fs>
auto compose_n(F f, Fs... fs);
```

Créez un pipeline : normaliser → mettre en majuscules → supprimer espaces → encoder base64 (simulé).

## Exercice 4 ⭐⭐⭐⭐ — Ranges C++20

Utilisez les ranges C++20 pour résoudre ces problèmes sans boucles explicites :

1. Trouver les 5 premiers nombres premiers > 100
2. Transformer une liste de mots en leurs longueurs triées décroissantes
3. Construire un histogramme de fréquences avec `views::group_by` (ou simulé)
4. Calculer la moyenne mobile sur une fenêtre de 3 éléments

## Exercice 5 ⭐⭐⭐⭐⭐ — Monade Maybe

Implémentez une monade `Maybe<T>` similaire à `std::optional` avec support de `map` et `bind` :

```cpp
template<typename T>
class Maybe {
    std::optional<T> val;
public:
    Maybe() = default;
    Maybe(T v) : val(v) {}
    static Maybe<T> rien() { return {}; }

    // map : Maybe<T> → (T→U) → Maybe<U>
    template<typename F>
    auto map(F fn) const -> Maybe<std::invoke_result_t<F,T>>;

    // bind (flatMap) : Maybe<T> → (T→Maybe<U>) → Maybe<U>
    template<typename F>
    auto bind(F fn) const -> std::invoke_result_t<F,T>;

    bool present() const { return val.has_value(); }
    T valeur() const { return *val; }
    T valeur_ou(T defaut) const { return val.value_or(defaut); }
};
```

Modélisez une chaîne de traitements pouvant échouer : lire → parser → valider → calculer.
