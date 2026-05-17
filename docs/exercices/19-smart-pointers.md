# Exercices — Chapitre 19 : Smart Pointers

## Exercice 1 ⭐ — Conversion de raw pointer

Convertissez ce code avec raw pointer en utilisant `unique_ptr` :

```cpp
struct Nœud {
    int val;
    Nœud(int v) : val(v) {}
};

int main() {
    Nœud* p = new Nœud(42);
    std::cout << p->val << "\n";
    delete p;
}
```

## Exercice 2 ⭐⭐ — Pile (stack) avec unique_ptr

Implémentez une pile générique `Pile<T>` utilisant `std::unique_ptr` pour les nœuds d'une liste chaînée :

```cpp
template<typename T>
struct Nœud {
    T val;
    std::unique_ptr<Nœud<T>> suivant;
    Nœud(T v) : val(std::move(v)), suivant(nullptr) {}
};

template<typename T>
class Pile {
    std::unique_ptr<Nœud<T>> sommet;
    std::size_t taille_ = 0;
public:
    void push(T val);
    T pop();
    T& top();
    bool vide() const { return !sommet; }
    std::size_t taille() const { return taille_; }
};
```

## Exercice 3 ⭐⭐⭐ — Graphe sans cycles avec weak_ptr

Implémentez un graphe non orienté où chaque nœud stocke ses voisins. Utilisez `shared_ptr` pour les nœuds et `weak_ptr` pour les arêtes afin d'éviter les cycles de références.

```cpp
struct Nœud {
    int id;
    std::vector<std::weak_ptr<Nœud>> voisins;
    
    Nœud(int id) : id(id) {}
    void ajouterVoisin(std::shared_ptr<Nœud> v) {
        voisins.push_back(v);
    }
    void afficherVoisins() const {
        for (const auto& wp : voisins) {
            if (auto p = wp.lock())
                std::cout << p->id << " ";
        }
        std::cout << "\n";
    }
};
```

Créez un graphe avec 4 nœuds et des arêtes, puis affichez les voisins de chaque nœud.

## Exercice 4 ⭐⭐⭐⭐ — Observateur avec shared_ptr/weak_ptr

Implémentez le pattern Observer avec gestion de la durée de vie via smart pointers :

```cpp
class Evenement {
    std::vector<std::weak_ptr<std::function<void(int)>>> observateurs;
public:
    void abonner(std::shared_ptr<std::function<void(int)>> obs) {
        observateurs.push_back(obs);
    }
    void notifier(int val) {
        // Notifier les observateurs encore vivants, supprimer les expirés
    }
};
```

Les observateurs expirés doivent être automatiquement retirés lors de la notification.

## Exercice 5 ⭐⭐⭐⭐⭐ — Arbre binaire avec unique_ptr

Implémentez un arbre binaire de recherche avec `unique_ptr` :

```cpp
template<typename T>
class ArbreBST {
    struct Nœud {
        T val;
        std::unique_ptr<Nœud> gauche, droite;
        Nœud(T v) : val(std::move(v)) {}
    };
    std::unique_ptr<Nœud> racine;
    
    // Méthodes privées récursives
    void inserer(std::unique_ptr<Nœud>& nœud, T val);
    bool contient(const std::unique_ptr<Nœud>& nœud, const T& val) const;
    void inordre(const std::unique_ptr<Nœud>& nœud) const;
    
public:
    void inserer(T val);
    bool contient(const T& val) const;
    void afficher() const; // parcours inordre
};
```

Testez avec 10 insertions et une recherche.
