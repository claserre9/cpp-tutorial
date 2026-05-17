# Projet final — Gestionnaire de bibliothèque

Appliquez les concepts des 24 chapitres dans ce projet complet.

## Objectif

Implémenter un système de gestion de bibliothèque en C++ moderne (C++20).

## Fonctionnalités requises

- **Catalogue** : ajouter, rechercher, supprimer des livres
- **Emprunts** : emprunter et retourner des livres
- **Utilisateurs** : gestion des adhérents
- **Persistance** : sauvegarde/chargement JSON (fichiers texte)
- **Interface** : menu console interactif

## Architecture suggérée

```
project/
├── CMakeLists.txt
├── include/
│   ├── Livre.h
│   ├── Utilisateur.h
│   ├── Bibliotheque.h
│   └── Persistance.h
├── src/
│   ├── Livre.cpp
│   ├── Utilisateur.cpp
│   ├── Bibliotheque.cpp
│   ├── Persistance.cpp
│   └── main.cpp
└── tests/
    └── test_bibliotheque.cpp
```

## Concepts utilisés

| Concept | Application |
|---------|-------------|
| Classes et POO | Livre, Utilisateur, Bibliotheque |
| Héritage | DocumentNumerique : Livre |
| Polymorphisme | afficher() virtuelle |
| Templates | Catalogue<T> générique |
| STL | vector, map, set, algorithm |
| Smart pointers | unique_ptr pour les documents |
| Exceptions | LivreIntrouvable, EmpruntsMax |
| RAII | GestionnaireFichier |
| Lambdas | Recherches et filtres |
| Concurrence | Sauvegarde asynchrone (optionnel) |

## Critères d'évaluation

- Compilation sans warning (-Wall -Wextra)
- Pas de fuites mémoire (valgrind propre)
- Tests unitaires pour les fonctions principales
- Code conforme aux Core Guidelines
