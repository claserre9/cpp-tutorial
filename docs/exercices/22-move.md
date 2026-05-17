# Exercices — Chapitre 22 : Move Semantics

## Exercice 1 ⭐ — Identifier lvalue/rvalue

Annotez chaque expression : lvalue (L) ou rvalue (R) ?

```cpp
int x = 5;                    // x est ?
int y = x + 3;                // x+3 est ?
int& ref = x;                 // ref est ?
int* p = &x;                  // &x est ?
std::string s = "hello";      // "hello" est ?
std::string t = s + " world"; // s+" world" est ?
42;                           // est ?
std::move(x);                 // est ?
```

## Exercice 2 ⭐⭐ — Classe avec move semantics

Ajoutez move constructor et move assignment à cette classe de buffer :

```cpp
class Buffer {
    double* data;
    std::size_t n;
public:
    Buffer(std::size_t taille);
    Buffer(const Buffer& other);     // copie existante
    Buffer& operator=(const Buffer&); // copie existante
    ~Buffer();
    
    // À implémenter :
    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;
    
    std::size_t size() const { return n; }
    double& operator[](std::size_t i) { return data[i]; }
};
```

Vérifiez avec un compteur de constructions/destructions que le déplacement ne copie pas.

## Exercice 3 ⭐⭐⭐ — emplace vs push benchmark

Créez une classe `Grosse` qui logue ses constructions/copies/déplacements.
Comparez le nombre d'opérations entre :

- `v.push_back(Grosse(1, "test"))` — combien d'ops ?
- `v.emplace_back(1, "test")` — combien d'ops ?
- `v.push_back(std::move(g))` — combien d'ops ?

Expliquez les différences.

## Exercice 4 ⭐⭐⭐⭐ — Perfect forwarding

Implémentez `make_unique` avec perfect forwarding :

```cpp
template<typename T, typename... Args>
std::unique_ptr<T> mon_make_unique(Args&&... args) {
    // À implémenter avec std::forward
}

// Et un wrapper générique qui préserve la catégorie
template<typename F, typename... Args>
auto appeler(F&& f, Args&&... args) {
    // forwarde les args vers f
}
```

Testez que les lvalues restent des lvalues et les rvalues restent des rvalues.

## Exercice 5 ⭐⭐⭐⭐⭐ — String builder optimisé

Implémentez un `StringBuilder` qui utilise le move pour éviter les copies :

```cpp
class StringBuilder {
    std::vector<std::string> parts;
public:
    StringBuilder& ajouter(std::string s) {  // prend par valeur intentionnellement
        parts.push_back(std::move(s));
        return *this;
    }
    
    StringBuilder& ajouter(const char* s) {
        parts.emplace_back(s);
        return *this;
    }
    
    std::string construire() const;  // concaténation efficace avec reserve
    std::size_t tailleTotale() const;
};
```

Comparez les performances contre la concaténation naïve avec `+` sur 10 000 chaînes.
