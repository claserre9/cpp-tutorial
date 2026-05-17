# Exercices — Chapitre 23 : Concurrence

## Exercice 1 ⭐ — Race condition

Ce code a une race condition. Identifiez-la et corrigez-la :

```cpp
int compteur = 0;

void incrementer(int n) {
    for (int i = 0; i < n; i++)
        compteur++;  // PROBLÈME
}

int main() {
    std::thread t1(incrementer, 50000);
    std::thread t2(incrementer, 50000);
    t1.join(); t2.join();
    std::cout << compteur << "\n"; // rarement 100000
}
```

Corrigez avec (a) `std::mutex` et (b) `std::atomic`.

## Exercice 2 ⭐⭐ — File thread-safe

Implémentez une file (queue) thread-safe :

```cpp
template<typename T>
class FileThreadSafe {
    std::queue<T> file;
    std::mutex mtx;
    std::condition_variable cv;
    bool fermee = false;

public:
    void enqueue(T val);
    bool dequeue(T& val); // retourne false si fermée et vide
    void fermer();
    bool vide() const;
};
```

Testez avec 3 producteurs et 2 consommateurs.

## Exercice 3 ⭐⭐⭐ — Parallel map

Implémentez une fonction `parallel_map` qui applique une fonction à un vecteur en utilisant N threads :

```cpp
template<typename T, typename F>
std::vector<std::invoke_result_t<F,T>>
parallel_map(const std::vector<T>& input, F fn, int nb_threads = 4);
```

Découpez le vecteur en tranches égales, une par thread. Testez sur un calcul coûteux (factorielle, racine carrée de 10^6 éléments).

## Exercice 4 ⭐⭐⭐⭐ — Barrière de synchronisation

Implémentez une barrière qui synchronise N threads à un point de rendez-vous :

```cpp
class Barriere {
    std::mutex mtx;
    std::condition_variable cv;
    int nb_threads;
    int count = 0;
    int generation = 0; // pour réutilisation

public:
    Barriere(int n) : nb_threads(n) {}
    void attendre(); // bloque jusqu'à ce que tous les N threads soient arrivés
};
```

Testez avec 5 threads effectuant 3 phases séquentielles.

## Exercice 5 ⭐⭐⭐⭐⭐ — Tri parallèle

Implémentez un merge sort parallèle :

```cpp
template<typename T>
void parallel_merge_sort(std::vector<T>& v,
                         int profondeur_max = 3) {
    // Si profondeur_max > 0 : diviser en 2 parties et trier en parallèle (async)
    // Sinon : trier séquentiellement
    // Fusionner les deux moitiés
}
```

Comparez les performances contre `std::sort` sur 10^6 éléments. Quel est le speedup sur votre machine ?
