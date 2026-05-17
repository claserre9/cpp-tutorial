# Annexe B — Compilation

## Options g++/clang++ essentielles

### Standard

```bash
g++ -std=c++17 fichier.cpp  # C++17
g++ -std=c++20 fichier.cpp  # C++20
g++ -std=c++23 fichier.cpp  # C++23
```

### Avertissements

```bash
-Wall           # Avertissements courants
-Wextra         # Avertissements supplémentaires
-Wpedantic      # Conformité stricte
-Wshadow        # Variables masquées
-Wconversion    # Conversions implicites dangereuses
-Wnull-dereference
-Wdouble-promotion
```

### Optimisation

```bash
-O0   # Pas d'optimisation (debug)
-O1   # Légère optimisation
-O2   # Optimisation recommandée (production)
-O3   # Optimisation agressive
-Os   # Optimiser pour la taille
-Og   # Optimisation compatible debug
```

### Debug

```bash
-g            # Infos de debug DWARF
-g3           # Infos de debug maximales
-ggdb         # Infos spécifiques GDB
-fno-omit-frame-pointer  # Stack traces correctes
```

### Sanitizers

```bash
-fsanitize=address        # AddressSanitizer (fuites, out-of-bounds)
-fsanitize=undefined      # UBSanitizer (UB)
-fsanitize=thread         # ThreadSanitizer (data races)
-fsanitize=memory         # MemorySanitizer (mémoire non initialisée)
```

Utilisation :
```bash
g++ -std=c++20 -g -fsanitize=address,undefined prog.cpp -o prog
./prog  # rapport automatique si erreur
```

### Linkage

```bash
-l<nom>           # Lier avec libnom.so ou libnom.a
-L<chemin>        # Ajouter chemin de recherche de bibliothèques
-I<chemin>        # Ajouter chemin d'inclusion
-rpath <chemin>   # Chemin runtime pour .so

# Exemples
g++ prog.cpp -lm -lpthread -o prog
g++ prog.cpp -L./lib -lmon_lib -I./include -o prog
```

### Compilation séparée

```bash
g++ -c math.cpp -o math.o   # compiler sans lier
g++ -c main.cpp -o main.o
g++ math.o main.o -o prog   # lier
```

## CMake

### Structure minimale

```cmake
cmake_minimum_required(VERSION 3.20)
project(MonProjet VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # -std=c++20 pas -std=gnu++20

add_executable(prog main.cpp math.cpp)
```

### Bibliothèque

```cmake
# Statique
add_library(malib STATIC src1.cpp src2.cpp)
target_include_directories(malib PUBLIC include/)

# Dynamique
add_library(malib SHARED src1.cpp src2.cpp)

# Header-only
add_library(malib INTERFACE)
target_include_directories(malib INTERFACE include/)

# Lier
target_link_libraries(prog PRIVATE malib)
```

### Options de compilation

```cmake
target_compile_options(prog PRIVATE -Wall -Wextra -Wpedantic)

# Par type de build
target_compile_options(prog PRIVATE
    $<$<CONFIG:Debug>:-g -O0 -fsanitize=address>
    $<$<CONFIG:Release>:-O2 -DNDEBUG>
)
```

### FetchContent (dépendances externes)

```cmake
include(FetchContent)
FetchContent_Declare(
    fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG        10.2.1
)
FetchContent_MakeAvailable(fmt)
target_link_libraries(prog PRIVATE fmt::fmt)
```

### find_package (bibliothèques système)

```cmake
find_package(Threads REQUIRED)
target_link_libraries(prog PRIVATE Threads::Threads)

find_package(Boost REQUIRED COMPONENTS filesystem)
target_link_libraries(prog PRIVATE Boost::filesystem)
```

### Commandes CMake

```bash
# Configurer
cmake -B build                           # Release par défaut
cmake -B build -DCMAKE_BUILD_TYPE=Debug  # Debug
cmake -B build -GNinja                   # Utiliser Ninja

# Compiler
cmake --build build
cmake --build build --parallel $(nproc)  # Parallèle
cmake --build build --target prog        # Cible spécifique

# Tests
ctest --test-dir build
ctest --test-dir build -V                # Verbose

# Installer
cmake --install build --prefix /usr/local

# Nettoyer
cmake --build build --target clean
rm -rf build
```

## Format ELF

Structure d'un exécutable Linux :

```
.text    — code machine
.data    — données initialisées (globals, statics avec valeur)
.bss     — données non initialisées (zéros)
.rodata  — données en lecture seule (littéraux de chaînes, const)
.plt/.got— tables pour résolution dynamique
.debug   — informations de débogage (si -g)
```

```bash
# Inspecter un exécutable
readelf -h prog          # header ELF
readelf -S prog          # sections
objdump -d prog          # désassembler
nm prog                  # symboles
ldd prog                 # dépendances dynamiques
size prog                # taille des segments
strings prog             # chaînes lisibles
```

## Makefile

```makefile
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

SRC = main.cpp math.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = prog

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: clean
```
