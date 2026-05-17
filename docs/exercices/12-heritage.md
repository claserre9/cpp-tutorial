# Exercices — Chapitre 12 : Héritage

Ces exercices portent sur l'héritage simple et multiple, la redéfinition de méthodes, les classes de base virtuelles, les constructeurs de base et la conception de hiérarchies de classes robustes.

---

## Exercice 1 — Hiérarchie de formes géométriques ⭐⭐

**Objectif :** Créer une hiérarchie d'héritage avec méthodes redéfinies.

Concevez la hiérarchie suivante :

```
Forme (classe de base)
├── FormeCirculaire
│   └── Cercle
├── FormePolygonale
│   ├── Triangle
│   ├── Rectangle
│   │   └── Carre
│   └── Pentagone
```

Chaque classe implémente :
```cpp
double aire() const;
double perimetre() const;
std::string nom() const;
void afficher() const; // Appelle les méthodes ci-dessus
```

**Démonstration :**
```
Cercle(r=5)         : aire=78.54, périmètre=31.42
Rectangle(4×6)      : aire=24.00, périmètre=20.00
Carré(côté=5)       : aire=25.00, périmètre=20.00
Triangle(3,4,5)     : aire=6.00, périmètre=12.00
```

**Exigences :**
- Utilisez `const double PI = std::numbers::pi`.
- Le constructeur de `Carre` doit appeler celui de `Rectangle` avec la même valeur deux fois.

---

## Exercice 2 — Hiérarchie d'employés ⭐⭐

**Objectif :** Modéliser une organisation avec différents types d'employés.

```
Employe (nom, prenom, id, salaire_base)
├── EmployeTemps (taux_horaire, heures_travaillees)
├── EmployeSalarie (salaire_mensuel, bonus_annuel)
└── Manager (extends EmployeSalarie)
    └── DirecteurGeneral (extends Manager)
```

Chaque classe définit :
```cpp
double calculer_salaire_mensuel() const;
std::string type_employe() const;
void afficher_fiche() const;
```

**Règles de paie :**
- `EmployeTemps` : `heures × taux`
- `EmployeSalarie` : salaire mensuel fixe
- `Manager` : `EmployeSalarie + 10% du salaire si nb_rapports > 5`
- `DirecteurGeneral` : `Manager + prime de direction de 5000 €`

**Bonus :** Créez un département avec une liste de pointeurs `Employe*` et calculez la masse salariale totale.

---

## Exercice 3 — Hiérarchie de véhicules ⭐⭐⭐

**Objectif :** Combiner héritage et composition avec des hiérarchies plus profondes.

```
Vehicule (marque, modele, annee, vitesse_max)
├── VehiculeTerrestre (nb_roues)
│   ├── Voiture (nb_portes, carburant)
│   │   ├── VoitureElectrique (autonomie_km, temps_charge_h)
│   │   └── VoitureHybride (autonomie_electrique, reservoir_L)
│   ├── Moto (cylindree_cc)
│   └── Camion (charge_utile_t, nb_essieux)
├── VehiculeAquatique (deplacement_t)
│   ├── Bateau (longueur_m)
│   └── SousMarins (profondeur_max_m)
└── VehiculeAerien (altitude_max_m)
    ├── Avion (nb_moteurs, portee_km)
    └── Helicoptere (nb_pales)
```

Implémentez `decrire()` pour chaque classe qui affiche toutes les caractéristiques en remontant la hiérarchie.

**Exigence :** Utilisez `protected` pour les membres accessibles aux sous-classes et `private` pour ceux uniquement de la classe de base.

---

## Exercice 4 — Mixins avec héritage multiple ⭐⭐⭐⭐

**Objectif :** Utiliser l'héritage multiple pour ajouter des comportements transversaux.

Définissez des mixins (classes sans état propre) :

```cpp
class Serialisable {
public:
    virtual std::string serialiser() const = 0;
    virtual void deserialiser(const std::string& data) = 0;
};

class Comparable {
public:
    virtual bool est_egal(const Comparable& autre) const = 0;
    virtual int comparer(const Comparable& autre) const = 0;
    bool operator<(const Comparable& autre) const { return comparer(autre) < 0; }
    bool operator==(const Comparable& autre) const { return est_egal(autre); }
};

class Affichable {
public:
    virtual void afficher(std::ostream& os = std::cout) const = 0;
    friend std::ostream& operator<<(std::ostream& os, const Affichable& a) {
        a.afficher(os); return os;
    }
};
```

Créez une classe `Produit` qui hérite des trois mixins :
```cpp
class Produit : public Serialisable, public Comparable, public Affichable {
    // nom, prix, quantite_stock
};
```

**Implémentez** la sérialisation JSON simple : `{"nom":"Café","prix":8.5,"stock":42}`.

---

## Exercice 5 — Chaîne de redéfinitions ⭐⭐⭐⭐⭐

**Objectif :** Comprendre l'ordre d'appel des constructeurs, destructeurs et méthodes virtuelles.

Créez une hiérarchie à 4 niveaux et observez l'ordre d'exécution :

```cpp
class A {
public:
    A()  { std::cout << "Ctor A\n"; }
    ~A() { std::cout << "Dtor A\n"; }
    virtual void action() { std::cout << "Action A\n"; }
    void appeler_action() { action(); } // Appelle la version polymorphique
};

class B : public A { /* Ctor, Dtor, override action() */ };
class C : public B { /* Ctor, Dtor, override action() */ };
class D : public C { /* Ctor, Dtor, override action() */ };
```

**Questions à répondre avec du code :**
1. Quel est l'ordre exact des constructeurs/destructeurs quand on crée `D d`?
2. Si on appelle `b_ptr->action()` où `b_ptr` est `B*` pointant sur un objet `D`, quelle méthode s'exécute ?
3. Si `B::action()` appelle `A::action()` explicitement, quel est le résultat ?
4. Implémentez `final` sur `C::action()` et montrez l'erreur de compilation si `D` tente de le redéfinir.
5. Utilisez `override` correctement sur toutes les redéfinitions et montrez ce qui se passe si la signature ne correspond pas.

**Attendu :** Un programme complet qui illustre et explique (via des commentaires) chacun des 5 points.
