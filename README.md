# Tutoriel C++ Complet

Un tutoriel complet en français pour apprendre le C++ moderne (C++20), du niveau débutant au niveau avancé, organisé en 24 chapitres répartis sur 3 niveaux de progression.

---

## Table des chapitres

### Niveau 1 — Débutant (ch01–ch08)

| N° | Répertoire | Sujet |
|----|-----------|-------|
| 01 | `ch01_introduction/` | Introduction au C++ |
| 02 | `ch02_variables/` | Variables, types et constantes |
| 03 | `ch03_operateurs/` | Opérateurs |
| 04 | `ch04_entrees_sorties/` | Entrées-Sorties (cin/cout) |
| 05 | `ch05_conditions/` | Conditions |
| 06 | `ch06_boucles/` | Boucles |
| 07 | `ch07_fonctions/` | Fonctions |
| 08 | `ch08_tableaux_chaines/` | Tableaux et chaînes |

### Niveau 2 — Intermédiaire (ch09–ch16)

| N° | Répertoire | Sujet |
|----|-----------|-------|
| 09 | `ch09_pointeurs_references/` | Pointeurs et références |
| 10 | `ch10_classes_poo/` | Classes et POO |
| 11 | `ch11_constructeurs_destructeurs/` | Constructeurs et destructeurs |
| 12 | `ch12_heritage/` | Héritage |
| 13 | `ch13_polymorphisme/` | Polymorphisme |
| 14 | `ch14_templates/` | Templates |
| 15 | `ch15_stl_conteneurs/` | STL — Conteneurs |
| 16 | `ch16_stl_algorithmes/` | STL — Algorithmes |

### Niveau 3 — Avancé (ch17–ch24)

| N° | Répertoire | Sujet |
|----|-----------|-------|
| 17 | `ch17_exceptions/` | Exceptions |
| 18 | `ch18_gestion_memoire_raii/` | Gestion mémoire et RAII |
| 19 | `ch19_smart_pointers/` | Smart pointers |
| 20 | `ch20_lambdas_foncteurs/` | Lambdas et foncteurs |
| 21 | `ch21_programmation_fonctionnelle/` | Programmation fonctionnelle |
| 22 | `ch22_move_semantics/` | Move semantics |
| 23 | `ch23_concurrence/` | Concurrence |
| 24 | `ch24_modules_compilation/` | Modules et compilation |

---

## Prérequis

- **Compilateur** : `g++` avec support C++20 (GCC 10+ recommandé)
- **Système de build** : CMake 3.20 ou supérieur
- **Python** (optionnel, pour la documentation) : Python 3.10+

### Vérifier l'installation

```bash
g++ --version       # >= 10.0
cmake --version     # >= 3.20
```

---

## Structure du projet

```
cpp-tutorial/
├── README.md
├── CMakeLists.txt
├── requirements.txt
├── mkdocs.yml
├── .gitignore
├── .github/
│   └── workflows/
│       ├── cpp.yml       # CI : compilation et tests
│       └── docs.yml      # Déploiement de la documentation
├── bin/                  # Exécutables générés
├── docs/
│   ├── index.md
│   ├── cours/            # 24 fichiers Markdown (un par chapitre)
│   ├── exercices/
│   ├── solutions/
│   └── annexes/
├── ch01_introduction/                 # Introduction
├── ch02_variables/                    # Variables, types et constantes
│   ...
└── ch24_modules_compilation/          # Modules et compilation
```

---

## Compilation

### Avec CMake (recommandé)

```bash
# Créer le répertoire de build
mkdir build && cd build

# Configurer le projet
cmake ..

# Compiler tous les chapitres
cmake --build .

# Les exécutables se trouvent dans bin/
ls ../bin/
```

### Compiler un seul chapitre

```bash
# Depuis le répertoire build/
cmake --build . --target ch01
```

### Compilation manuelle (sans CMake)

```bash
g++ -std=c++20 -Wall -Wextra -o bin/ch01 ch01_introduction/main.cpp
```

---

## Documentation

La documentation est générée avec [MkDocs Material](https://squidfunk.github.io/mkdocs-material/).

### Installer les dépendances

```bash
pip install -r requirements.txt
```

### Lancer le serveur local

```bash
mkdocs serve
# Ouvrir http://127.0.0.1:8000
```

### Générer le site statique

```bash
mkdocs build
# Le site est dans site/
```

La documentation est automatiquement déployée sur GitHub Pages à chaque push sur `main`.

---

## Conventions de code

- Standard : **C++20**
- Indentation : **4 espaces**
- Encodage : **UTF-8**
- Commentaires : **en français**
- Chaque chapitre contient au minimum :
  - `main.cpp` — exemple principal
  - `CMakeLists.txt` — configuration de build locale

---

## Contribuer

Les contributions sont les bienvenues ! Merci de :

1. Forker le dépôt
2. Créer une branche (`git checkout -b amelioration/nom-du-changement`)
3. Commiter vos modifications (`git commit -m "Ajout : description"`)
4. Ouvrir une Pull Request

---

## Licence

Ce tutoriel est distribué sous licence MIT. Voir `LICENSE` pour plus de détails.
