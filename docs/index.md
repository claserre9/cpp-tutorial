# Tutoriel C++ Complet

Bienvenue dans le **Tutoriel C++ Complet** — un parcours pédagogique en français couvrant le langage C++ du niveau débutant au niveau expert, structuré en **24 chapitres** répartis sur **3 niveaux**.

---

## Description

Ce tutoriel vous guide pas à pas à travers les fondements du C++ moderne (C++20), depuis vos premiers programmes jusqu'aux techniques avancées de métaprogrammation, concurrence et gestion des modules. Chaque chapitre comprend :

- Un **cours** illustré d'exemples concrets
- Des **exercices** progressifs (5 par chapitre, du plus simple au plus complexe)
- Des **solutions commentées** expliquant les bonnes pratiques

Le contenu est entièrement rédigé en **français** et les exemples de code suivent les conventions modernes du C++20.

---

## Les 3 Niveaux

### [Niveau 1 — Débutant](#niveau-1--débutant-chapitres-1-à-8)

Chapitres 1 à 8 · Fondamentaux du langage

### [Niveau 2 — Intermédiaire](#niveau-2--intermédiaire-chapitres-9-à-16)

Chapitres 9 à 16 · Orienté objet, templates et bibliothèque standard

### [Niveau 3 — Avancé](#niveau-3--avancé-chapitres-17-à-24)

Chapitres 17 à 24 · Gestion des ressources, concurrence et packaging

---

## Niveau 1 — Débutant (Chapitres 1 à 8)

| #  | Chapitre                         | Exercices                                      | Solutions                                      |
|----|----------------------------------|------------------------------------------------|------------------------------------------------|
| 01 | Introduction au C++              | [Exercices](exercices/01-introduction.md)      | [Solutions](solutions/01-introduction.md)      |
| 02 | Variables et types               | [Exercices](exercices/02-variables.md)         | [Solutions](solutions/02-variables.md)         |
| 03 | Opérateurs et expressions        | [Exercices](exercices/03-operateurs.md)        | [Solutions](solutions/03-operateurs.md)        |
| 04 | Entrées et sorties               | [Exercices](exercices/04-entrees-sorties.md)   | [Solutions](solutions/04-entrees-sorties.md)   |
| 05 | Structures de contrôle           | [Exercices](exercices/05-controle.md)          | [Solutions](solutions/05-controle.md)          |
| 06 | Boucles                          | [Exercices](exercices/06-boucles.md)           | [Solutions](solutions/06-boucles.md)           |
| 07 | Fonctions                        | [Exercices](exercices/07-fonctions.md)         | [Solutions](solutions/07-fonctions.md)         |
| 08 | Tableaux et chaînes              | [Exercices](exercices/08-tableaux.md)          | [Solutions](solutions/08-tableaux.md)          |

---

## Niveau 2 — Intermédiaire (Chapitres 9 à 16)

| #  | Chapitre                         | Exercices                                      | Solutions                                      |
|----|----------------------------------|------------------------------------------------|------------------------------------------------|
| 09 | Pointeurs et références          | [Exercices](exercices/09-pointeurs.md)         | [Solutions](solutions/09-pointeurs.md)         |
| 10 | Classes et objets                | [Exercices](exercices/10-classes.md)           | [Solutions](solutions/10-classes.md)           |
| 11 | Constructeurs et destructeurs    | [Exercices](exercices/11-constructeurs.md)     | [Solutions](solutions/11-constructeurs.md)     |
| 12 | Héritage                         | [Exercices](exercices/12-heritage.md)          | [Solutions](solutions/12-heritage.md)          |
| 13 | Polymorphisme                    | [Exercices](exercices/13-polymorphisme.md)     | [Solutions](solutions/13-polymorphisme.md)     |
| 14 | Templates                        | [Exercices](exercices/14-templates.md)         | [Solutions](solutions/14-templates.md)         |
| 15 | Bibliothèque standard (STL)      | [Exercices](exercices/15-stl.md)               | [Solutions](solutions/15-stl.md)               |
| 16 | Algorithmes et ranges            | [Exercices](exercices/16-algorithmes.md)       | [Solutions](solutions/16-algorithmes.md)       |

---

## Niveau 3 — Avancé (Chapitres 17 à 24)

| #  | Chapitre                         | Exercices                                      | Solutions                                      |
|----|----------------------------------|------------------------------------------------|------------------------------------------------|
| 17 | Exceptions                       | [Exercices](exercices/17-exceptions.md)        | [Solutions](solutions/17-exceptions.md)        |
| 18 | RAII et gestion des ressources   | [Exercices](exercices/18-raii.md)              | [Solutions](solutions/18-raii.md)              |
| 19 | Pointeurs intelligents           | [Exercices](exercices/19-smart-pointers.md)    | [Solutions](solutions/19-smart-pointers.md)    |
| 20 | Lambdas et fonctionnel           | [Exercices](exercices/20-lambdas.md)           | [Solutions](solutions/20-lambdas.md)           |
| 21 | Programmation fonctionnelle      | [Exercices](exercices/21-fonctionnel.md)       | [Solutions](solutions/21-fonctionnel.md)       |
| 22 | Sémantique de déplacement        | [Exercices](exercices/22-move.md)              | [Solutions](solutions/22-move.md)              |
| 23 | Concurrence et threads           | [Exercices](exercices/23-concurrence.md)       | [Solutions](solutions/23-concurrence.md)       |
| 24 | Modules et packaging             | [Exercices](exercices/24-modules.md)           | [Solutions](solutions/24-modules.md)           |

---

## Démarrage rapide

### Prérequis

- Un compilateur C++ compatible C++20 : **GCC 10+**, **Clang 12+** ou **MSVC 2019+**
- Un éditeur de texte ou IDE (VS Code, CLion, Vim, etc.)

### Compiler votre premier programme

1. Créez un fichier `hello.cpp` :

```cpp
#include <iostream>

int main() {
    std::cout << "Bonjour, monde !" << std::endl;
    return 0;
}
```

2. Compilez avec g++ en mode C++20 :

```bash
g++ -std=c++20 hello.cpp -o hello
```

3. Exécutez le programme :

```bash
./hello
```

Vous devriez voir :

```
Bonjour, monde !
```

### Options de compilation recommandées

Pour activer tous les avertissements et faciliter le débogage :

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g hello.cpp -o hello
```

Pour une compilation optimisée (production) :

```bash
g++ -std=c++20 -O2 hello.cpp -o hello
```

### Structure du projet

```
cpp-tutorial/
├── docs/
│   ├── index.md          ← Vous êtes ici
│   ├── cours/            ← Chapitres de cours
│   ├── exercices/        ← Énoncés des exercices
│   └── solutions/        ← Solutions commentées
```

---

## Conseils pédagogiques

- **Lisez le cours** avant de tenter les exercices du chapitre.
- **Codez vous-même** chaque exercice avant de consulter la solution.
- Les exercices 1–2 de chaque chapitre sont accessibles après la lecture du cours.
- Les exercices 4–5 demandent souvent de combiner plusieurs notions.
- N'hésitez pas à **expérimenter** et à modifier les exemples.

---

*Bonne programmation !*
