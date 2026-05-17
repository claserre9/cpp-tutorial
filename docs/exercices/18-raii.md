# Exercices — Chapitre 18 : RAII et gestion des ressources

Ces exercices couvrent le patron RAII (Resource Acquisition Is Initialization), la gestion déterministe des ressources, les garde-ressources et la comparaison entre copie et déplacement.

---

## Exercice 1 — Classe Buffer RAII ⭐⭐

**Objectif :** Encapsuler l'allocation d'un buffer mémoire dans RAII.

```cpp
class Buffer {
public:
    explicit Buffer(std::size_t taille);
    ~Buffer();

    // Interdit la copie
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    // Autorise le déplacement
    Buffer(Buffer&& autre) noexcept;
    Buffer& operator=(Buffer&& autre) noexcept;

    std::byte* donnees() noexcept;
    const std::byte* donnees() const noexcept;
    std::size_t taille() const noexcept;
    bool valide() const noexcept;

    void remplir(std::byte valeur);
    void copier_depuis(const void* source, std::size_t n);

private:
    std::byte* donnees_ = nullptr;
    std::size_t taille_ = 0;
};
```

**Tests :**
```cpp
{
    Buffer b1(1024);
    b1.remplir(std::byte{0xFF});
    Buffer b2 = std::move(b1); // b1 invalide, b2 possède la mémoire
    // b1.valide() == false
} // b2 libéré automatiquement
```

**Ajout :** Implémentez un compteur statique de buffers actifs pour vérifier les fuites.

---

## Exercice 2 — Wrapper de fichier RAII ⭐⭐

**Objectif :** Envelopper `FILE*` dans une classe RAII.

```cpp
class FichierRAII {
public:
    FichierRAII(const std::string& chemin, const std::string& mode);
    // Lance std::runtime_error si l'ouverture échoue

    ~FichierRAII(); // Ferme automatiquement

    FichierRAII(const FichierRAII&) = delete;
    FichierRAII& operator=(const FichierRAII&) = delete;
    FichierRAII(FichierRAII&&) noexcept;
    FichierRAII& operator=(FichierRAII&&) noexcept;

    void ecrire(const std::string& texte);
    std::string lire_ligne();
    std::string lire_tout();
    bool fin_de_fichier() const;
    FILE* handle() const;   // Accès bas niveau si nécessaire

    explicit operator bool() const; // true si ouvert
};
```

**Démonstration :**
```cpp
{
    FichierRAII f("test.txt", "w");
    f.ecrire("Ligne 1\n");
    f.ecrire("Ligne 2\n");
} // Fermeture automatique ici

{
    FichierRAII f("test.txt", "r");
    while (!f.fin_de_fichier()) {
        std::cout << f.lire_ligne();
    }
} // Fermeture automatique
```

---

## Exercice 3 — ScopeGuard ⭐⭐⭐

**Objectif :** Implémenter un garde de portée générique pour nettoyer des ressources arbitraires.

```cpp
class ScopeGuard {
public:
    using Action = std::function<void()>;

    explicit ScopeGuard(Action action);
    ~ScopeGuard();

    // Annule l'exécution de l'action (si tout s'est bien passé)
    void desactiver();

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

private:
    Action action_;
    bool actif_ = true;
};

// Macro de commodité
#define SCOPE_GUARD(action) \
    ScopeGuard _guard_##__LINE__([&](){ action; })
```

**Utilisations :**
```cpp
// Nettoyage de ressource C
void charger_texture(const char* chemin) {
    SDL_Surface* surf = SDL_LoadBMP(chemin);
    if (!surf) throw std::runtime_error("Chargement échoué");

    ScopeGuard guard([surf]{ SDL_FreeSurface(surf); });
    // ... Traitement (peut lancer une exception)
    // surf sera libéré dans tous les cas
}

// Transaction avec rollback
void modifier_base(Database& db) {
    db.debut_transaction();
    ScopeGuard rollback([&db]{ db.rollback(); });
    // ... Opérations
    db.commit();
    rollback.desactiver(); // Ne pas rollback si succès
}
```

---

## Exercice 4 — UniqueResource ⭐⭐⭐⭐

**Objectif :** Créer un wrapper générique de ressource à propriété unique.

```cpp
template<typename Resource, typename Deleter>
class UniqueResource {
public:
    UniqueResource(Resource res, Deleter del);
    ~UniqueResource();

    UniqueResource(const UniqueResource&) = delete;
    UniqueResource& operator=(const UniqueResource&) = delete;
    UniqueResource(UniqueResource&&) noexcept;
    UniqueResource& operator=(UniqueResource&&) noexcept;

    const Resource& get() const noexcept;
    Resource release() noexcept;  // Abandonne la propriété
    void reset(Resource nouveau_res);
    explicit operator bool() const noexcept;

private:
    Resource ressource_;
    Deleter  deleter_;
    bool     possede_ = true;
};

// Fonction de création (déduction de types)
template<typename Resource, typename Deleter>
auto make_unique_resource(Resource res, Deleter del);
```

**Utilisations variées :**
```cpp
// Descripteur de fichier POSIX
auto fd = make_unique_resource(open("test.txt", O_RDONLY), ::close);

// Handle Windows
auto handle = make_unique_resource(CreateFile(...), CloseHandle);

// Connexion réseau simulée
auto conn = make_unique_resource(connecter_serveur("localhost", 8080),
                                  deconnecter);
```

---

## Exercice 5 — Benchmark copie vs déplacement ⭐⭐⭐⭐⭐

**Objectif :** Mesurer et comprendre l'impact de la sémantique de déplacement.

Créez une classe `GrandObjet` contenant un buffer de 1 Mo et instrumentez-la :

```cpp
class GrandObjet {
    static int nb_copies_;
    static int nb_deplacements_;
    static int nb_destructions_;

    std::vector<double> donnees_; // 125 000 doubles = 1 Mo
    std::string nom_;

public:
    explicit GrandObjet(std::string nom, int taille = 125000);
    GrandObjet(const GrandObjet& autre);         // Incrémente nb_copies_
    GrandObjet(GrandObjet&& autre) noexcept;    // Incrémente nb_deplacements_
    ~GrandObjet();                               // Incrémente nb_destructions_

    GrandObjet& operator=(const GrandObjet&);
    GrandObjet& operator=(GrandObjet&&) noexcept;

    static void afficher_stats();
    static void reinitialiser_stats();
};
```

**Benchmark :**
1. Remplir un `std::vector<GrandObjet>` avec `push_back` (copie) vs `emplace_back`.
2. Trier avec `std::sort` (déplacements).
3. Passer par valeur vs par référence vs par déplacement dans des fonctions.
4. Retour de valeur (RVO/NRVO).

```
=== Benchmark insertion 100 objets ===
push_back (copie)    : 100 copies, 0 déplacements, temps: 1234 ms
push_back (move)     : 0 copies, 100 déplacements, temps: 12 ms
emplace_back         : 0 copies, 0 déplacements (construction directe), temps: 8 ms
```

**Concluez** sur quand utiliser `std::move`, quand laisser le compilateur optimiser (RVO).
