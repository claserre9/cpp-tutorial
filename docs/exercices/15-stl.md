# Exercices — Chapitre 15 : Bibliothèque standard (STL)

Ces exercices couvrent les conteneurs STL (`map`, `set`, `unordered_map`, `list`, `deque`, `priority_queue`), leur sélection selon le contexte et les optimisations de performance.

---

## Exercice 1 — Benchmark de conteneurs ⭐⭐

**Objectif :** Comparer les performances des conteneurs selon les opérations.

Mesurez les temps d'exécution pour 100 000 opérations sur :
- `std::vector<int>`
- `std::list<int>`
- `std::deque<int>`
- `std::set<int>`
- `std::unordered_set<int>`

**Opérations à mesurer :**
1. Insertion de N éléments (en fin pour vector/deque/list, normale pour set)
2. Recherche de N éléments
3. Suppression de N éléments au milieu

**Sortie attendue :**
```
=== Benchmark (N=100000) ===
Conteneur        │ Insertion │ Recherche │ Suppression
-----------------|-----------|-----------|------------
vector           │   2.3 ms  │   1.1 ms  │  48.2 ms
list             │   5.8 ms  │  22.4 ms  │   6.1 ms
deque            │   2.7 ms  │   1.8 ms  │  38.5 ms
set              │  45.2 ms  │   8.3 ms  │  12.4 ms
unordered_set    │   9.1 ms  │   1.2 ms  │   2.8 ms
```

**Note :** Utilisez `std::chrono::high_resolution_clock` pour la mesure.

---

## Exercice 2 — Cache LRU (unordered_map + list) ⭐⭐⭐

**Objectif :** Implémenter une structure de données classique avec deux conteneurs STL.

Un cache LRU (Least Recently Used) stocke les N éléments les plus récemment accédés. Quand il est plein et qu'un nouvel élément arrive, il éjecte le moins récemment utilisé.

```cpp
template<typename K, typename V>
class CacheLRU {
public:
    explicit CacheLRU(int capacite);

    // Ajoute ou met à jour une entrée
    void inserer(const K& cle, const V& valeur);

    // Retourne la valeur (nullptr si absente)
    const V* obtenir(const K& cle);

    bool contient(const K& cle) const;
    int taille() const;
    void afficher() const; // Du plus récent au plus ancien

private:
    int capacite_;
    std::list<std::pair<K, V>> liste_;          // Ordre d'accès
    std::unordered_map<K, typename std::list<std::pair<K,V>>::iterator> carte_;
};
```

**Test :**
```
CacheLRU<int, std::string> cache(3);
cache.inserer(1, "un");
cache.inserer(2, "deux");
cache.inserer(3, "trois");
cache.obtenir(1);           // 1 devient le plus récent
cache.inserer(4, "quatre"); // Éjecte 2 (le moins récent)
cache.afficher();
// 4 → 1 → 3 (2 a été éjecté)
```

---

## Exercice 3 — Fréquence de mots (map) ⭐⭐

**Objectif :** Utiliser `std::map` et `std::multimap` pour analyser du texte.

Lisez un fichier texte (ou une entrée standard) et produisez :

1. Un histogramme des 20 mots les plus fréquents.
2. Un index alphabétique : pour chaque mot, la liste des numéros de lignes où il apparaît.
3. La liste des mots uniques triés par fréquence décroissante.

**Sortie pour un texte donné :**
```
=== Top 20 mots ===
le         : ████████████████ (16)
de         : ████████████ (12)
et         : █████████ (9)
...

=== Index alphabétique ===
bonjour    : lignes 1, 5, 12
chat       : lignes 3, 7
...
```

**Indice :** Utilisez `std::map<std::string, int>` pour compter et `std::multimap<int, std::string, std::greater<>>` pour trier par fréquence.

---

## Exercice 4 — Graphe avec map de sets ⭐⭐⭐⭐

**Objectif :** Représenter un graphe avec des conteneurs STL et implémenter des algorithmes de parcours.

```cpp
class Graphe {
    using ListeAdjacence = std::map<std::string, std::set<std::string>>;
public:
    void ajouter_sommet(const std::string& sommet);
    void ajouter_arete(const std::string& de, const std::string& vers);
    void supprimer_arete(const std::string& de, const std::string& vers);

    bool chemin_existe(const std::string& de, const std::string& vers) const;

    // BFS : retourne la liste de sommets dans l'ordre de visite
    std::vector<std::string> bfs(const std::string& depart) const;

    // DFS : retourne la liste de sommets dans l'ordre de visite
    std::vector<std::string> dfs(const std::string& depart) const;

    // Plus court chemin (en nombre d'arêtes)
    std::vector<std::string> chemin_court(const std::string& de,
                                           const std::string& vers) const;

    void afficher() const;
    int nb_sommets() const;
    int nb_aretes() const;
private:
    ListeAdjacence adjacence_;
};
```

**Test :** Modélisez le réseau de villes françaises et trouvez le chemin le plus court entre Paris et Marseille.

---

## Exercice 5 — Système d'inventaire ⭐⭐⭐⭐⭐

**Objectif :** Concevoir un système complet utilisant plusieurs conteneurs STL ensemble.

Créez un système de gestion d'inventaire pour un magasin :

```cpp
struct Article {
    std::string code;       // Ex: "CAFE-001"
    std::string nom;
    std::string categorie;
    double prix_achat;
    double prix_vente;
    int stock;
    std::chrono::system_clock::time_point date_expiration;
};

class Inventaire {
    // Indexation multiple : par code, par nom, par catégorie, par prix
    std::unordered_map<std::string, Article> par_code_;
    std::map<std::string, std::string> par_nom_;       // nom → code
    std::multimap<std::string, std::string> par_categorie_;  // categ → code
    std::multimap<double, std::string> par_prix_;      // prix → code

public:
    void ajouter(const Article& article);
    void mettre_a_jour_stock(const std::string& code, int delta);
    void supprimer(const std::string& code);

    const Article* trouver_par_code(const std::string& code) const;
    std::vector<Article> trouver_par_categorie(const std::string& cat) const;
    std::vector<Article> articles_sous_seuil(int seuil_stock) const;
    std::vector<Article> articles_expires() const;

    double valeur_totale_stock() const;  // Σ(prix_achat × stock)
    double marge_totale() const;         // Σ((prix_vente-prix_achat) × stock)

    void rapport_complet(std::ostream& os = std::cout) const;
};
```

**Test :** Chargez un fichier CSV d'articles, effectuez des opérations variées et affichez le rapport.
