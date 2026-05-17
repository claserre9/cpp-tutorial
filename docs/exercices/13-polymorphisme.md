# Exercices — Chapitre 13 : Polymorphisme

Ces exercices couvrent le polymorphisme dynamique (fonctions virtuelles), les classes abstraites (méthodes virtuelles pures), les interfaces et les patrons de conception basés sur le polymorphisme.

---

## Exercice 1 — Logger abstrait ⭐⭐

**Objectif :** Concevoir une interface et plusieurs implémentations interchangeables.

```cpp
class Logger {
public:
    enum class Niveau { DEBUG, INFO, ATTENTION, ERREUR, FATAL };

    virtual ~Logger() = default;
    virtual void log(Niveau niveau, const std::string& message) = 0;

    // Méthodes de commodité non virtuelles
    void debug(const std::string& msg)    { log(Niveau::DEBUG, msg); }
    void info(const std::string& msg)     { log(Niveau::INFO, msg); }
    void attention(const std::string& msg){ log(Niveau::ATTENTION, msg); }
    void erreur(const std::string& msg)   { log(Niveau::ERREUR, msg); }

    static std::string niveau_vers_chaine(Niveau n);
};
```

Implémentez :
- `LoggerConsole` : affiche sur `std::cout` avec couleurs ANSI.
- `LoggerFichier` : écrit dans un fichier avec horodatage.
- `LoggerMulti`   : relaie vers plusieurs loggers à la fois.

**Utilisation :**
```cpp
auto logger = std::make_unique<LoggerMulti>();
logger->ajouter(std::make_unique<LoggerConsole>());
logger->ajouter(std::make_unique<LoggerFichier>("app.log"));

logger->info("Démarrage de l'application");
logger->erreur("Connexion échouée");
```

---

## Exercice 2 — Système de plugins ⭐⭐

**Objectif :** Créer un système extensible basé sur des interfaces.

Définissez une interface de plugin pour un système de traitement de texte :

```cpp
class PluginTexte {
public:
    virtual ~PluginTexte() = default;
    virtual std::string traiter(const std::string& texte) const = 0;
    virtual std::string nom() const = 0;
    virtual std::string description() const = 0;
};
```

Implémentez les plugins suivants :
- `PluginMajuscules` : convertit en majuscules
- `PluginMinuscules` : convertit en minuscules
- `PluginInverser`   : inverse la chaîne
- `PluginCompter`    : affiche les statistiques (mots, lettres, espaces)
- `PluginRemplacer`  : remplace un motif par un autre (constructeur prend motif+remplacement)

```cpp
class PipelineTraitement {
public:
    void ajouter_plugin(std::unique_ptr<PluginTexte> plugin);
    std::string traiter(const std::string& texte) const;
    void lister_plugins() const;
};
```

---

## Exercice 3 — Fabrique de formes (Factory Pattern) ⭐⭐⭐

**Objectif :** Implémenter le patron de conception Factory Method.

```cpp
class Forme {
public:
    virtual ~Forme() = default;
    virtual double aire() const = 0;
    virtual double perimetre() const = 0;
    virtual void dessiner() const = 0;
    virtual std::string type() const = 0;
    virtual std::unique_ptr<Forme> cloner() const = 0;
};

class FabriqueFormes {
public:
    // Crée une forme depuis une description textuelle
    static std::unique_ptr<Forme> creer(const std::string& type,
                                        const std::vector<double>& params);

    // Enregistrement dynamique de nouveaux types
    using Constructeur = std::function<std::unique_ptr<Forme>(const std::vector<double>&)>;
    static void enregistrer(const std::string& type, Constructeur ctor);
    static std::vector<std::string> types_disponibles();
};
```

**Utilisation :**
```
cercle 5.0      → Cercle(r=5)
rectangle 3 4   → Rectangle(3×4)
triangle 3 4 5  → Triangle(côtés 3,4,5)
carre 6         → Carré(côté=6)
```

---

## Exercice 4 — Patron Visiteur ⭐⭐⭐⭐

**Objectif :** Ajouter des opérations à une hiérarchie sans modifier les classes.

Implémentez le patron Visiteur pour une hiérarchie d'expressions mathématiques :

```cpp
// Expressions
class Nombre;
class Addition;
class Multiplication;
class Variable;

// Interface visiteur
class VisiteurExpression {
public:
    virtual double visiter(const Nombre& n) = 0;
    virtual double visiter(const Addition& a) = 0;
    virtual double visiter(const Multiplication& m) = 0;
    virtual double visiter(const Variable& v) = 0;
};

class Expression {
public:
    virtual double accepter(VisiteurExpression& v) = 0;
    virtual std::string afficher() const = 0;
};
```

Implémentez ces visiteurs :
- `Evaluateur` : calcule la valeur numérique (avec table de symboles pour les variables).
- `Imprimeur`  : génère une représentation lisible.
- `Simplificateur` : réduit `0 + x → x`, `1 * x → x`, `x + x → 2*x`.

**Expression test :**
```
(x + 3) * (x - 1) où x = 5
Affichage : ((x + 3) * (x - 1))
Évaluation : 32
```

---

## Exercice 5 — Patron Stratégie ⭐⭐⭐⭐⭐

**Objectif :** Rendre interchangeable des algorithmes complexes via une interface commune.

Implémentez un système de tri avec différentes stratégies :

```cpp
class StrategieTri {
public:
    virtual ~StrategieTri() = default;
    virtual void trier(std::vector<int>& v) = 0;
    virtual std::string nom() const = 0;
    virtual std::string complexite() const = 0;
};
```

Implémentez les stratégies :
- `TriBulles`     : O(n²), stable
- `TriInsertion`  : O(n²), stable, efficace sur petits tableaux
- `TriFusion`     : O(n log n), stable
- `TriRapide`     : O(n log n) moyen, en place
- `TriTas`        : O(n log n), en place, non stable
- `TriComptage`   : O(n+k), pour petits entiers

```cpp
class Trieur {
public:
    explicit Trieur(std::unique_ptr<StrategieTri> strategie);
    void changer_strategie(std::unique_ptr<StrategieTri> strategie);
    void trier(std::vector<int>& v);
    void benchmark(int taille, int nb_essais = 5);
};
```

**Démonstration :** Affichez un tableau comparatif des performances pour N = 1000, 10000, 100000.
