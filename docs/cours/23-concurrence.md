# Chapitre 23 — Concurrence

## Table des matières
1. [Threads](#threads)
2. [Protection par mutex](#protection-par-mutex)
3. [Atomiques](#atomiques)
4. [Futures et async](#futures-et-async)
5. [Variables de condition](#variables-de-condition)
6. [Thread pool simplifié](#thread-pool-simplifié)

---

## Threads

```cpp
#include <iostream>
#include <thread>
#include <vector>

void tache(int id) {
    std::cout << "Thread " << id << " démarré\n";
    // travail...
    std::cout << "Thread " << id << " terminé\n";
}

int main() {
    // Créer des threads
    std::thread t1(tache, 1);
    std::thread t2(tache, 2);

    // Lambda
    std::thread t3([](){ std::cout << "Lambda thread\n"; });

    // join() — attendre la fin du thread
    t1.join();
    t2.join();
    t3.join();

    // Nombre de threads hardware
    std::cout << "HW threads : " << std::thread::hardware_concurrency() << "\n";

    // Plusieurs threads sur une tâche
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; i++)
        threads.emplace_back(tache, i);
    for (auto& t : threads)
        t.join();
}
```

> **Ne jamais detach() sans garantie que le thread se termine avant les ressources** qu'il utilise.

---

## Protection par mutex

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

std::mutex mtx;
int compteur = 0;

void incrementer(int n) {
    for (int i = 0; i < n; i++) {
        std::lock_guard<std::mutex> lock(mtx); // RAII — unlock automatique
        compteur++;
    }
}

int main() {
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; i++)
        threads.emplace_back(incrementer, 25000);
    for (auto& t : threads) t.join();

    std::cout << "Compteur : " << compteur << "\n"; // 100000 — correct
}
```

### unique_lock — plus flexible

```cpp
#include <mutex>

std::mutex mtx;

void avec_condition() {
    std::unique_lock<std::mutex> lock(mtx);
    // Peut être déverrouillé temporairement
    lock.unlock();
    // ... travail sans verrou ...
    lock.lock();
    // ... travail protégé ...
}
```

### scoped_lock C++17 — plusieurs mutex sans deadlock

```cpp
#include <mutex>

std::mutex m1, m2;

void echanger(int& a, int& b) {
    std::scoped_lock lock(m1, m2); // acquiert les deux sans deadlock
    std::swap(a, b);
}
```

---

## Atomiques

Pour les opérations simples sans mutex.

```cpp
#include <iostream>
#include <thread>
#include <atomic>
#include <vector>

std::atomic<int> compteur{0};

void incrementer(int n) {
    for (int i = 0; i < n; i++)
        compteur.fetch_add(1, std::memory_order_relaxed);
}

int main() {
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; i++)
        threads.emplace_back(incrementer, 25000);
    for (auto& t : threads) t.join();

    std::cout << "Compteur : " << compteur.load() << "\n"; // 100000

    // Opérations atomiques
    std::atomic<bool> signal{false};
    // signal.store(true);
    // bool old = signal.exchange(true);
    // bool expected = false;
    // signal.compare_exchange_strong(expected, true);
}
```

---

## Futures et async

```cpp
#include <iostream>
#include <future>
#include <thread>

int calculer(int n) {
    // Simulation de calcul coûteux
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return n * n;
}

int main() {
    // async — lance en arrière-plan (peut créer un thread)
    std::future<int> f1 = std::async(std::launch::async, calculer, 5);
    std::future<int> f2 = std::async(std::launch::async, calculer, 10);

    // Faire autre chose pendant le calcul...
    std::cout << "Calculs en cours...\n";

    // get() bloque jusqu'à obtention du résultat
    std::cout << "5^2 = " << f1.get() << "\n";
    std::cout << "10^2 = " << f2.get() << "\n";

    // promise/future — communication entre threads
    std::promise<std::string> promesse;
    std::future<std::string> resultat = promesse.get_future();

    std::thread producteur([&promesse]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        promesse.set_value("Données prêtes !");
    });

    std::cout << resultat.get() << "\n"; // Attend
    producteur.join();
}
```

---

## Variables de condition

Mécanisme producteur-consommateur.

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

std::mutex mtx;
std::condition_variable cv;
std::queue<int> file;
bool termine = false;

void producteur(int n) {
    for (int i = 0; i < n; i++) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            file.push(i);
            std::cout << "Produit : " << i << "\n";
        }
        cv.notify_one(); // réveille un consommateur
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    {
        std::lock_guard<std::mutex> lock(mtx);
        termine = true;
    }
    cv.notify_all();
}

void consommateur() {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []{ return !file.empty() || termine; });

        while (!file.empty()) {
            int val = file.front();
            file.pop();
            lock.unlock();
            std::cout << "Consommé : " << val << "\n";
            lock.lock();
        }

        if (termine && file.empty()) break;
    }
}

int main() {
    std::thread prod(producteur, 5);
    std::thread cons(consommateur);
    prod.join();
    cons.join();
}
```

---

## Thread pool simplifié

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <vector>

class ThreadPool {
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> taches;
    std::mutex mtx;
    std::condition_variable cv;
    bool arret = false;

public:
    ThreadPool(std::size_t n) {
        for (std::size_t i = 0; i < n; i++) {
            workers.emplace_back([this]() {
                while (true) {
                    std::function<void()> tache;
                    {
                        std::unique_lock<std::mutex> lock(mtx);
                        cv.wait(lock, [this]{ return arret || !taches.empty(); });
                        if (arret && taches.empty()) return;
                        tache = std::move(taches.front());
                        taches.pop();
                    }
                    tache();
                }
            });
        }
    }

    void envoyer(std::function<void()> tache) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            taches.push(std::move(tache));
        }
        cv.notify_one();
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            arret = true;
        }
        cv.notify_all();
        for (auto& t : workers) t.join();
    }
};

int main() {
    ThreadPool pool(4);
    std::atomic<int> count{0};

    for (int i = 0; i < 20; i++) {
        pool.envoyer([i, &count]() {
            count++;
            std::cout << "Tâche " << i << " (thread "
                      << std::this_thread::get_id() << ")\n";
        });
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    std::cout << "Tâches exécutées : " << count << "\n";
}
```

---

## Récapitulatif

| Outil | Usage |
|-------|-------|
| `std::thread` | Créer et gérer des threads |
| `std::mutex` + `lock_guard` | Exclusion mutuelle RAII |
| `std::atomic<T>` | Opérations simples sans mutex |
| `std::async` + `future` | Calculs asynchrones avec résultat |
| `std::condition_variable` | Synchronisation producteur-consommateur |
| `std::scoped_lock` | Verrouiller plusieurs mutex sans deadlock |
