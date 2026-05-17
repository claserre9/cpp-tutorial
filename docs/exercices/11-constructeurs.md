# Exercices — Chapitre 11 : Constructeurs et destructeurs

Ces exercices approfondissent la règle des cinq (constructeur, destructeur, copie, déplacement, affectation), les délégations de constructeurs, les listes d'initialisation et les patrons de conception liés à la construction d'objets.

---

## Exercice 1 — Classe String from scratch ⭐⭐

**Objectif :** Implémenter une chaîne de caractères avec la règle des cinq.

Créez une classe `MaChaine` qui gère son propre buffer de caractères :

```cpp
class MaChaine {
public:
    MaChaine();                          // Chaîne vide
    MaChaine(const char* str);           // Depuis un C-string
    MaChaine(const MaChaine& autre);     // Constructeur de copie
    MaChaine(MaChaine&& autre) noexcept; // Constructeur de déplacement
    ~MaChaine();

    MaChaine& operator=(const MaChaine& autre);     // Affectation copie
    MaChaine& operator=(MaChaine&& autre) noexcept; // Affectation déplacement

    int  taille() const;
    bool est_vide() const;
    const char* c_str() const;
    char operator[](int i) const;
    char& operator[](int i);

    MaChaine operator+(const MaChaine& autre) const;
    bool operator==(const MaChaine& autre) const;
    bool operator<(const MaChaine& autre) const;

    friend std::ostream& operator<<(std::ostream& os, const MaChaine& s);

private:
    char* donnees_;
    int   taille_;
};
```

**Tests :** Créez des instances et vérifiez avec un compteur de copies/déplacements que les opérations de copie/déplacement se comportent correctement.

---

## Exercice 2 — TableauDynamique (règle des 5) ⭐⭐

**Objectif :** Appliquer la règle des cinq à une classe gérant des ressources.

Implémentez `TableauDynamique<int>` avec trace des opérations :

```cpp
class TableauDynamique {
public:
    explicit TableauDynamique(int capacite = 0);
    TableauDynamique(std::initializer_list<int> liste); // {1,2,3}
    TableauDynamique(const TableauDynamique& autre);    // Copie profonde
    TableauDynamique(TableauDynamique&& autre) noexcept;
    ~TableauDynamique();

    TableauDynamique& operator=(const TableauDynamique& autre);
    TableauDynamique& operator=(TableauDynamique&& autre) noexcept;

    void push_back(int val);
    int operator[](int i) const;
    int taille() const;

    friend std::ostream& operator<<(std::ostream& os, const TableauDynamique& t);
};
```

Ajoutez des traces `std::cout` dans chaque constructeur/destructeur pour visualiser :
```
TableauDynamique a = {1, 2, 3};  // Constructeur initializer_list
TableauDynamique b = a;           // Constructeur copie
TableauDynamique c = std::move(a);// Constructeur déplacement
// a est maintenant "vidé"
```

---

## Exercice 3 — Patron Singleton ⭐⭐⭐

**Objectif :** Implémenter le patron de conception Singleton thread-safe.

Créez une classe `ConfigManager` singleton qui stocke des paramètres clé-valeur :

```cpp
class ConfigManager {
public:
    static ConfigManager& instance();  // Retourne l'unique instance

    void definir(const std::string& cle, const std::string& valeur);
    std::string obtenir(const std::string& cle,
                        const std::string& defaut = "") const;
    bool contient(const std::string& cle) const;
    void supprimer(const std::string& cle);
    void afficher_tout() const;

    // Interdire copie et déplacement
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

private:
    ConfigManager() = default;
    std::map<std::string, std::string> parametres_;
};
```

**Démonstration :**
```cpp
auto& config = ConfigManager::instance();
config.definir("langue", "fr");
config.definir("theme", "sombre");
config.definir("taille_police", "14");

// Depuis n'importe où dans le programme :
std::cout << ConfigManager::instance().obtenir("langue"); // fr
```

**Discussion :** Quelles sont les limites du Singleton ? Quand l'utiliser ?

---

## Exercice 4 — Patron Builder ⭐⭐⭐⭐

**Objectif :** Construire des objets complexes étape par étape.

Implémentez le patron Builder pour créer des requêtes SQL :

```cpp
class RequeteSQL {
public:
    std::string generer() const;
    friend class BuilderRequete;
private:
    std::string table_;
    std::vector<std::string> colonnes_;
    std::string condition_where_;
    std::string ordre_;
    int limite_ = -1;
};

class BuilderRequete {
public:
    BuilderRequete& select(std::initializer_list<std::string> colonnes);
    BuilderRequete& from(const std::string& table);
    BuilderRequete& where(const std::string& condition);
    BuilderRequete& order_by(const std::string& colonne, bool asc = true);
    BuilderRequete& limit(int n);
    RequeteSQL build();
};
```

**Utilisation :**
```cpp
auto requete = BuilderRequete{}
    .select({"nom", "prenom", "email"})
    .from("utilisateurs")
    .where("age > 18")
    .order_by("nom")
    .limit(10)
    .build();

std::cout << requete.generer();
// SELECT nom, prenom, email FROM utilisateurs WHERE age > 18
// ORDER BY nom ASC LIMIT 10
```

---

## Exercice 5 — Patron de clonage (Prototype) ⭐⭐⭐⭐⭐

**Objectif :** Implémenter le patron Prototype avec une hiérarchie de classes.

Créez une hiérarchie de formes graphiques clonables :

```cpp
class Forme {
public:
    virtual ~Forme() = default;
    virtual std::unique_ptr<Forme> cloner() const = 0;
    virtual void dessiner() const = 0;
    virtual std::string type() const = 0;

    void deplacer(double dx, double dy);
    double x() const;
    double y() const;

protected:
    Forme(double x = 0, double y = 0);
    double x_, y_;
};

class Cercle : public Forme {
public:
    Cercle(double x, double y, double rayon);
    std::unique_ptr<Forme> cloner() const override;
    void dessiner() const override;
    // ...
};

class Rectangle : public Forme { /* ... */ };
class Triangle  : public Forme { /* ... */ };
```

**Registre de prototypes :**
```cpp
class RegistreFormes {
public:
    void enregistrer(const std::string& nom, std::unique_ptr<Forme> prototype);
    std::unique_ptr<Forme> creer(const std::string& nom) const;
};
```

**Application :** Créez un éditeur graphique simplifié qui peut dupliquer des formes depuis le registre, les déplacer et les afficher.

```cpp
RegistreFormes registre;
registre.enregistrer("cercle_rouge", std::make_unique<Cercle>(0,0,5));

auto c1 = registre.creer("cercle_rouge");
auto c2 = registre.creer("cercle_rouge");
c2->deplacer(10, 20);
// c1 et c2 sont des copies indépendantes
```
