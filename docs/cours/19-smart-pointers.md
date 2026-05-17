# Chapitre 19 — Smart Pointers

## Table des matières
1. [Problèmes de la gestion manuelle](#problèmes-de-la-gestion-manuelle)
2. [unique_ptr](#unique_ptr)
3. [shared_ptr](#shared_ptr)
4. [weak_ptr](#weak_ptr)
5. [Patterns courants](#patterns-courants)

---

## Problèmes de la gestion manuelle

```cpp
// Double free
int* p = new int(5);
delete p;
delete p; // comportement indéfini !

// Use-after-free
int* q = new int(10);
delete q;
*q = 5; // comportement indéfini !

// Fuite mémoire
void f() {
    int* r = new int(7);
    if (condition) return; // fuite !
    delete r;
}
```

---

## unique_ptr

Propriétaire **exclusif** d'une ressource. Pas de copie, déplacement uniquement.

```cpp
#include <iostream>
#include <memory>

struct Ressource {
    int val;
    Ressource(int v) : val(v) { std::cout << "Créé " << v << "\n"; }
    ~Ressource() { std::cout << "Détruit " << val << "\n"; }
};

int main() {
    // Création (préférer make_unique)
    auto p = std::make_unique<Ressource>(42);
    std::cout << p->val << "\n";

    // Transfert de propriété
    auto p2 = std::move(p);
    // p est maintenant nullptr
    if (!p) std::cout << "p est vide\n";

    // Release : abandon de la propriété
    Ressource* raw = p2.release();
    delete raw; // maintenant vous êtes responsable

    // Reset
    auto p3 = std::make_unique<Ressource>(1);
    p3.reset(new Ressource(2)); // détruit 1, prend 2
    p3.reset();                  // détruit 2

    // Tableau
    auto arr = std::make_unique<int[]>(10);
    arr[0] = 99;
}
```

### Retourner unique_ptr d'une factory

```cpp
std::unique_ptr<Animal> creer(const std::string& type) {
    if (type == "chien") return std::make_unique<Chien>();
    if (type == "chat")  return std::make_unique<Chat>();
    return nullptr;
}
```

---

## shared_ptr

Propriété **partagée** — comptage de références. Détruit quand le dernier `shared_ptr` disparaît.

```cpp
#include <iostream>
#include <memory>

int main() {
    auto p1 = std::make_shared<int>(100);
    std::cout << "use_count=" << p1.use_count() << "\n"; // 1

    {
        auto p2 = p1;   // copie — incrément ref count
        auto p3 = p1;
        std::cout << "use_count=" << p1.use_count() << "\n"; // 3
    } // p2 et p3 détruits — ref count=1
    std::cout << "use_count=" << p1.use_count() << "\n"; // 1
} // p1 détruit — ref count=0 → delete

// Thread-safety : les opérations sur use_count sont atomiques
// MAIS l'accès à la ressource pointée ne l'est PAS
```

### Cycle de références — problème

```cpp
#include <memory>

struct Nœud {
    std::shared_ptr<Nœud> suivant; // cycle !
};

int main() {
    auto a = std::make_shared<Nœud>();
    auto b = std::make_shared<Nœud>();
    a->suivant = b;
    b->suivant = a; // cycle → ni a ni b ne sera jamais libéré !
}
```

---

## weak_ptr

Référence **non-propriétaire** vers un `shared_ptr`. Ne garde pas l'objet en vie.

```cpp
#include <iostream>
#include <memory>

struct Nœud {
    int val;
    std::shared_ptr<Nœud> suivant;
    std::weak_ptr<Nœud> precedent; // briser le cycle

    Nœud(int v) : val(v) {}
};

int main() {
    auto a = std::make_shared<Nœud>(1);
    auto b = std::make_shared<Nœud>(2);

    a->suivant = b;
    b->precedent = a; // weak_ptr — pas de cycle fort

    // Observer sans posséder
    if (auto prev = b->precedent.lock()) { // lock() → shared_ptr ou nullptr
        std::cout << "Précédent : " << prev->val << "\n";
    }

    // Détecter expiration
    std::weak_ptr<int> faible;
    {
        auto fort = std::make_shared<int>(42);
        faible = fort;
        std::cout << "Expiré ? " << faible.expired() << "\n"; // 0
    }
    std::cout << "Expiré ? " << faible.expired() << "\n"; // 1
}
```

---

## Patterns courants

### pImpl (Pointer to Implementation)

```cpp
// widget.h
#include <memory>

class Widget {
public:
    Widget();
    ~Widget();
    void dessiner();
private:
    struct Impl;
    std::unique_ptr<Impl> pImpl;
};

// widget.cpp
struct Widget::Impl {
    int x, y;
    // détails d'implémentation cachés
};

Widget::Widget() : pImpl(std::make_unique<Impl>()) {}
Widget::~Widget() = default;
void Widget::dessiner() { /* utilise pImpl->x, pImpl->y */ }
```

### enable_shared_from_this

```cpp
#include <memory>

class Tâche : public std::enable_shared_from_this<Tâche> {
public:
    std::shared_ptr<Tâche> getShared() {
        return shared_from_this(); // sûr — pas de double-free
        // NE PAS faire : return std::shared_ptr<Tâche>(this);
    }
};
```

### Choisir le bon smart pointer

| Scénario | Smart pointer |
|----------|--------------|
| Propriété unique | `unique_ptr` |
| Propriété partagée | `shared_ptr` |
| Observer sans posséder | `weak_ptr` |
| Performance critique, propriété claire | `unique_ptr` |
| Polymorphisme en conteneur | `unique_ptr<Base>` |
