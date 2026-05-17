cmake_minimum_required(VERSION 3.20)
project(cpp_tutorial LANGUAGES CXX)

# Standard C++20 obligatoire
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options de compilation
add_compile_options(-Wall -Wextra -Wpedantic)

# Répertoire de sortie des exécutables
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# ──────────────────────────────────────────────
# Niveau 1 — Débutant
# ──────────────────────────────────────────────
add_subdirectory(ch01_introduction)                  # Introduction
add_subdirectory(ch02_variables)                     # Variables, types et constantes
add_subdirectory(ch03_operateurs)                    # Opérateurs
add_subdirectory(ch04_entrees_sorties)               # Entrées-Sorties (cin/cout)
add_subdirectory(ch05_conditions)                    # Conditions
add_subdirectory(ch06_boucles)                       # Boucles
add_subdirectory(ch07_fonctions)                     # Fonctions
add_subdirectory(ch08_tableaux_chaines)              # Tableaux et chaînes

# ──────────────────────────────────────────────
# Niveau 2 — Intermédiaire
# ──────────────────────────────────────────────
add_subdirectory(ch09_pointeurs_references)          # Pointeurs et références
add_subdirectory(ch10_classes_poo)                   # Classes et POO
add_subdirectory(ch11_constructeurs_destructeurs)    # Constructeurs et destructeurs
add_subdirectory(ch12_heritage)                      # Héritage
add_subdirectory(ch13_polymorphisme)                 # Polymorphisme
add_subdirectory(ch14_templates)                     # Templates
add_subdirectory(ch15_stl_conteneurs)                # STL — Conteneurs
add_subdirectory(ch16_stl_algorithmes)               # STL — Algorithmes

# ──────────────────────────────────────────────
# Niveau 3 — Avancé
# ──────────────────────────────────────────────
add_subdirectory(ch17_exceptions)                    # Exceptions
add_subdirectory(ch18_gestion_memoire_raii)          # Gestion mémoire et RAII
add_subdirectory(ch19_smart_pointers)                # Smart pointers
add_subdirectory(ch20_lambdas_foncteurs)             # Lambdas et foncteurs
add_subdirectory(ch21_programmation_fonctionnelle)   # Programmation fonctionnelle
add_subdirectory(ch22_move_semantics)                # Move semantics
add_subdirectory(ch23_concurrence)                   # Concurrence
add_subdirectory(ch24_modules_compilation)           # Modules et compilation
