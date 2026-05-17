# Exercices — Chapitre 17 : Exceptions

Ces exercices couvrent le mécanisme `try/catch/throw`, les exceptions standard, la création d'exceptions personnalisées, la garantie d'exception (forte, de base, noexcept) et les bonnes pratiques de gestion d'erreurs.

---

## Exercice 1 — Division sécurisée ⭐

**Objectif :** Lancer et attraper une exception simple.

Écrivez une fonction `diviser_securise` qui lance une exception si le diviseur est nul.

```cpp
double diviser_securise(double a, double b);
// Lance std::invalid_argument("Division par zéro") si b == 0
```

**Programme de test :**
```
Entrez deux nombres : 10 3
10 / 3 = 3.3333

Entrez deux nombres : 7 0
Erreur : Division par zéro
```

**Ensuite**, écrivez une version qui attrape **toutes** les exceptions STL avec `catch(const std::exception& e)` et une autre qui attrape tout avec `catch(...)`.

**Expliquez** dans un commentaire pourquoi `catch(...)` est à utiliser avec précaution.

---

## Exercice 2 — Lecteur de fichier avec exceptions ⭐⭐

**Objectif :** Gérer les erreurs d'E/S via des exceptions.

Écrivez une classe `LecteurFichier` qui ouvre, lit et parse un fichier de configuration :

```
# Fichier config.txt
host=localhost
port=8080
timeout=30
debug=true
```

```cpp
class LecteurFichier {
public:
    explicit LecteurFichier(const std::string& chemin);
    // Lance std::runtime_error si le fichier n'existe pas

    std::string obtenir(const std::string& cle) const;
    // Lance std::out_of_range si la clé n'existe pas

    int obtenir_int(const std::string& cle) const;
    // Lance std::invalid_argument si la valeur n'est pas un entier

    bool obtenir_bool(const std::string& cle) const;
    // Lance std::invalid_argument si la valeur n'est pas "true"/"false"
};
```

**Démonstration :** Lisez le fichier, affichez les valeurs, et testez chaque type d'exception.

---

## Exercice 3 — Hiérarchie d'exceptions personnalisées ⭐⭐⭐

**Objectif :** Créer une hiérarchie d'exceptions métier.

Définissez la hiérarchie suivante pour une application bancaire :

```
std::exception
└── ErreurBancaire (message + code_erreur)
    ├── ErreurCompte
    │   ├── CompteInexistant (numero_compte)
    │   └── CompteInactif   (numero_compte, date_blocage)
    ├── ErreurTransaction
    │   ├── SoldeInsuffisant (solde_actuel, montant_demande)
    │   ├── MontantInvalide  (montant)
    │   └── LimiteDepassee   (limite, montant_demande)
    └── ErreurReseau
        └── TimeoutConnexion (duree_ms)
```

Chaque classe d'exception doit :
- Fournir un message d'erreur détaillé via `what()`.
- Stocker les données contextuelles.
- Avoir un code d'erreur numérique unique.

**Test :**
```cpp
try {
    traiter_virement("FR001", "FR999", 500.0);
} catch (const CompteInexistant& e) {
    std::cerr << "Compte inconnu : " << e.numero_compte() << "\n";
} catch (const SoldeInsuffisant& e) {
    std::cerr << "Solde : " << e.solde_actuel()
              << ", demandé : " << e.montant_demande() << "\n";
} catch (const ErreurBancaire& e) {
    std::cerr << "Erreur [" << e.code() << "] : " << e.what() << "\n";
}
```

---

## Exercice 4 — RAII exception-safe ⭐⭐⭐⭐

**Objectif :** Garantir la libération des ressources même en présence d'exceptions.

**Contexte :** Une classe `TransactionDB` qui simule des opérations sur une base de données.

```cpp
class TransactionDB {
public:
    TransactionDB(Database& db);
    ~TransactionDB(); // Rollback automatique si pas commitée

    void executer(const std::string& requete);
    void commit();
    void rollback();

private:
    Database& db_;
    bool commitee_ = false;
};
```

**Comparez** ces deux approches :

```cpp
// Version non-safe (risque de fuite si execute() lance)
void transfert_non_safe(Database& db, int de, int vers, double montant) {
    db.commencer_transaction();
    db.executer("UPDATE comptes SET solde = solde - " + ...);
    db.executer("UPDATE comptes SET solde = solde + " + ...);
    db.commiter(); // Jamais atteint si l'une des lignes précédentes lance
}

// Version RAII-safe
void transfert_safe(Database& db, int de, int vers, double montant) {
    TransactionDB txn(db); // RAII : rollback automatique si exception
    txn.executer(...);
    txn.executer(...);
    txn.commit(); // Valide la transaction
}
```

**Simulez** une base de données avec des pannes aléatoires et vérifiez que l'état reste cohérent.

---

## Exercice 5 — Logique de réessai (retry) ⭐⭐⭐⭐⭐

**Objectif :** Implémenter un mécanisme de réessai robuste avec politique de backoff.

```cpp
// Politique de réessai
struct PolitiqueReessai {
    int nb_tentatives_max;
    std::chrono::milliseconds delai_initial;
    double facteur_backoff;     // Ex: 2.0 pour backoff exponentiel
    std::chrono::milliseconds delai_max;
    bool log_tentatives;
};

// Exécute fn avec réessais selon la politique
// Ne réessaie que les exceptions dans les types à réessayer
template<typename Fn, typename... ExceptionsAReessayer>
auto avec_reessai(Fn fn, const PolitiqueReessai& politique)
    -> decltype(fn());
```

**Application :** Simulez un service web qui échoue aléatoirement et implémentez un client robuste :

```cpp
class ServiceWeb {
public:
    std::string appeler_api(const std::string& endpoint);
    // Lance ConnectionError (réessayable) ou AuthError (non réessayable)
};
```

**Comportement attendu :**
```
Tentative 1/5 échouée (ConnectionError). Attente 100ms...
Tentative 2/5 échouée (ConnectionError). Attente 200ms...
Tentative 3/5 réussie.
Résultat : {"status": "ok", ...}
```

**Bonus :** Ajoutez un disjoncteur (Circuit Breaker) qui arrête les tentatives si le taux d'échec dépasse un seuil.
