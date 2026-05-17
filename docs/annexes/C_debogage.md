# Annexe C — Débogage

## GDB — GNU Debugger

### Démarrage

```bash
g++ -std=c++20 -g -O0 prog.cpp -o prog  # compiler avec symboles
gdb ./prog                               # lancer GDB
gdb --args ./prog arg1 arg2             # avec arguments
```

### Commandes essentielles

```gdb
# Exécution
run                    # lancer le programme
run arg1 arg2         # avec arguments
quit / q              # quitter

# Breakpoints
break main            # point d'arrêt sur main
break fichier.cpp:42  # ligne 42
break MaClasse::methode
info breakpoints      # lister
delete 1              # supprimer breakpoint #1
disable 2             # désactiver
enable 2              # réactiver

# Navigation
next / n              # ligne suivante (pas dans les fonctions)
step / s              # entrer dans les fonctions
continue / c          # continuer jusqu'au prochain breakpoint
finish                # terminer la fonction courante
until 50              # continuer jusqu'à la ligne 50

# Inspection
print x               # afficher la valeur de x
print *ptr            # déréférencer
print v[0]            # tableau
print obj.membre      # membre
display x             # afficher à chaque pas
undisplay 1           # arrêter
info locals           # variables locales
info args             # arguments

# Stack
backtrace / bt        # pile d'appels
frame 2               # sélectionner frame
up / down             # naviguer dans la pile

# Watchpoints
watch variable        # s'arrêter quand variable change
rwatch variable       # s'arrêter quand lue

# Mémoire
x/10d &arr            # examiner 10 entiers à partir de arr
x/s string_ptr        # afficher chaîne
```

### Commandes GDB utiles (C++)

```gdb
# Afficher std::vector
print v._M_impl._M_start[0]  # GCC
print v.size()                # avec pretty-printers

# Pretty printers (activer dans .gdbinit)
# python import gdb.printing
# set print pretty on
# set print object on

# Threads
info threads          # lister les threads
thread 2              # passer au thread 2
thread apply all bt   # backtrace de tous les threads
```

### `.gdbinit` recommandé

```gdb
set print pretty on
set print object on
set print static-members on
set print vtbl on
set print demangle on
```

---

## Valgrind

### memcheck — fuites et erreurs mémoire

```bash
valgrind --tool=memcheck \
         --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         ./prog
```

Erreurs détectées :
- Fuites mémoire (malloc sans free / new sans delete)
- Double free
- Use-after-free
- Out-of-bounds sur heap
- Lecture de mémoire non initialisée

### helgrind — data races

```bash
valgrind --tool=helgrind ./prog
```

---

## Sanitizers (plus rapides que Valgrind)

```bash
# AddressSanitizer — erreurs mémoire
g++ -g -fsanitize=address -fno-omit-frame-pointer prog.cpp -o prog
./prog  # rapport automatique

# UBSanitizer — comportement indéfini
g++ -g -fsanitize=undefined prog.cpp -o prog

# ThreadSanitizer — data races
g++ -g -fsanitize=thread prog.cpp -o prog

# Combinaison (Address + UB)
g++ -g -fsanitize=address,undefined prog.cpp -o prog
```

---

## strace et ltrace

```bash
strace ./prog           # appels système
strace -e trace=file ./prog   # seulement les appels liés aux fichiers
ltrace ./prog           # appels de bibliothèques dynamiques
```

---

## objdump

```bash
objdump -d prog          # désassembler toutes les sections
objdump -d -M intel prog # syntaxe Intel
objdump -S prog          # avec source (si -g)
objdump -t prog          # table des symboles
```

---

## clang-tidy — analyse statique

```bash
clang-tidy fichier.cpp -- -std=c++20

# Checks courants
# -checks=modernize-*        # C++ moderne
# -checks=bugprone-*         # bugs potentiels
# -checks=performance-*      # performance
# -checks=readability-*      # lisibilité
# -checks=cppcoreguidelines-* # Core Guidelines
```

Exemple `.clang-tidy` :
```yaml
Checks: 'modernize-*,bugprone-*,performance-*,-modernize-use-trailing-return-type'
WarningsAsErrors: 'bugprone-*'
CheckOptions:
  - key: modernize-use-nullptr.NullMacros
    value: 'NULL'
```

---

## perf — profiling Linux

```bash
g++ -g -O2 prog.cpp -o prog
perf stat ./prog              # statistiques hardware
perf record ./prog            # enregistrer
perf report                   # analyser
perf annotate                 # annoter le code

# Flamegraph
perf record -g ./prog
perf script | stackcollapse-perf.pl | flamegraph.pl > flamegraph.svg
```

---

## Techniques de débogage rapide

### Printf debugging

```cpp
#include <iostream>

#define DBG(x) std::cerr << "[DBG] " #x " = " << (x) << "\n"
// DBG(ma_variable); → [DBG] ma_variable = 42
```

### Assertions

```cpp
#include <cassert>

assert(ptr != nullptr);              // désactivé avec -DNDEBUG
static_assert(sizeof(int) == 4, "int doit faire 4 octets");
```

### std::cerr pour le debug

```cpp
// Préférer cerr (non bufferisé) à cout pour le debug
std::cerr << "DEBUG: valeur=" << val << "\n";
```
