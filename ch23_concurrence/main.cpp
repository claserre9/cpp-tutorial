// Chapitre 23 : Concurrence (Multithreading)
// Sujets : std::thread, std::mutex, std::lock_guard, std::atomic,
//          std::async + std::future, std::condition_variable,
//          pool de threads simple (4 threads)

#include <iostream>
#include <thread>             // std::thread
#include <mutex>              // std::mutex, std::lock_guard, std::unique_lock
#include <atomic>             // std::atomic
#include <future>             // std::async, std::future, std::promise
#include <condition_variable> // std::condition_variable
#include <vector>
#include <queue>
#include <functional>         // std::function
#include <chrono>
#include <string>
#include <numeric>            // std::accumulate
#include <algorithm>
#include <sstream>

// Raccourci pour les durées
using namespace std::chrono_literals;

// ─────────────────────────────────────────────
// 1. std::thread — créer et joindre des threads
// ─────────────────────────────────────────────

// Fonction exécutée dans un thread
void travailThread(int id, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        // Simule un calcul (sans sleep pour être rapide)
        volatile int x = id * i;  // volatile : éviter l'optimisation totale
        (void)x;
    }
    // Accès à cout protégé (dans ce contexte les sorties peuvent s'entremêler
    // sans mutex — démonstration seulement)
    std::cout << "  Thread " << id << " terminé (" << iterations << " itérations)\n";
}

void demo_thread_base() {
    std::cout << "\n── std::thread de base ──\n";

    // Créer 4 threads
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(travailThread, i, 1000);
    }

    // join() : attendre la fin de chaque thread
    // IMPORTANT : tout thread créé doit être join() ou detach() avant destruction
    for (auto& t : threads) {
        t.join();
    }
    std::cout << "Tous les threads ont terminé\n";

    // Thread avec lambda
    std::thread t_lambda([](const std::string& msg) {
        std::cout << "  Thread lambda : " << msg << "\n";
    }, "Bonjour depuis un lambda thread");
    t_lambda.join();

    // Informations sur les threads
    std::cout << "ID du thread principal : " << std::this_thread::get_id() << "\n";
    std::cout << "Nombre de CPUs disponibles : "
              << std::thread::hardware_concurrency() << "\n";
}

// ─────────────────────────────────────────────
// 2. std::mutex et std::lock_guard
// ─────────────────────────────────────────────

std::mutex mtxCout;     // protège std::cout
std::mutex mtxCompteur;
int compteurUnsafe = 0;
int compteurSafe   = 0;

void demo_mutex() {
    std::cout << "\n── std::mutex et lock_guard ──\n";

    const int NTHREADS = 4;
    const int OPS_PAR_THREAD = 10000;

    // Sans protection : course aux données (undefined behavior)
    compteurUnsafe = 0;
    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NTHREADS; ++i) {
            threads.emplace_back([&]() {
                for (int j = 0; j < OPS_PAR_THREAD; ++j) {
                    ++compteurUnsafe;   // RACE CONDITION
                }
            });
        }
        for (auto& t : threads) t.join();
    }
    std::cout << "Sans mutex (race condition) : "
              << compteurUnsafe << " (attendu "
              << NTHREADS * OPS_PAR_THREAD << ")\n";

    // Avec std::lock_guard : protection automatique (RAII)
    compteurSafe = 0;
    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NTHREADS; ++i) {
            threads.emplace_back([&]() {
                for (int j = 0; j < OPS_PAR_THREAD; ++j) {
                    std::lock_guard<std::mutex> garde{mtxCompteur};
                    ++compteurSafe;
                    // Le mutex est libéré à la fin du bloc (destructeur de garde)
                }
            });
        }
        for (auto& t : threads) t.join();
    }
    std::cout << "Avec lock_guard : " << compteurSafe
              << " (attendu " << NTHREADS * OPS_PAR_THREAD << ")\n";

    // std::unique_lock : plus flexible que lock_guard
    // (peut être verrouillé/déverrouillé manuellement)
    std::mutex mtxEx;
    {
        std::unique_lock<std::mutex> verrou{mtxEx};           // verrouillé
        std::cout << "unique_lock verrouillé : " << verrou.owns_lock() << "\n";
        verrou.unlock();                                       // déverrouillé manuellement
        std::cout << "unique_lock après unlock : " << verrou.owns_lock() << "\n";
        verrou.lock();                                         // re-verrouillé
    }  // déverrouillage automatique dans le destructeur

    // try_lock : non bloquant
    std::mutex mtxTry;
    std::lock_guard<std::mutex> g{mtxTry};   // verrouillé
    bool reussi = mtxTry.try_lock();
    std::cout << "try_lock sur mutex déjà verrouillé : " << std::boolalpha << reussi << "\n";
}

// ─────────────────────────────────────────────
// 3. std::atomic — opérations atomiques sans mutex
// ─────────────────────────────────────────────

void demo_atomic() {
    std::cout << "\n── std::atomic ──\n";

    const int NTHREADS = 4;
    const int OPS = 10000;

    // atomic<int> : les opérations sont garanties indivisibles
    std::atomic<int> compteurAtomique{0};
    std::atomic<int> compteurAtomique2{0};

    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NTHREADS; ++i) {
            threads.emplace_back([&]() {
                for (int j = 0; j < OPS; ++j) {
                    ++compteurAtomique;            // équivalent à fetch_add(1)
                    compteurAtomique2.fetch_add(1, std::memory_order_relaxed);
                }
            });
        }
        for (auto& t : threads) t.join();
    }
    std::cout << "atomic++ : " << compteurAtomique
              << " (attendu " << NTHREADS * OPS << ")\n";
    std::cout << "fetch_add relaxed : " << compteurAtomique2
              << " (attendu " << NTHREADS * OPS << ")\n";

    // atomic<bool> : drapeau de signalisation
    std::atomic<bool> pret{false};
    std::atomic<bool> fini{false};

    std::thread producteur([&]() {
        // Simule une initialisation
        std::this_thread::sleep_for(1ms);
        pret.store(true, std::memory_order_release);
    });

    std::thread consommateur([&]() {
        // Attente active (spin-wait) — pas idéal pour de vraies attentes longues
        while (!pret.load(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
        fini.store(true);
    });

    producteur.join();
    consommateur.join();
    std::cout << "Signalisation atomique : fini=" << fini.load() << "\n";

    // compare_exchange : opération atomique de type CAS (Compare-And-Swap)
    std::atomic<int> valeur{10};
    int attendu = 10;
    bool echange = valeur.compare_exchange_strong(attendu, 20);
    std::cout << "CAS (10->20) : échangé=" << echange
              << ", valeur=" << valeur.load() << "\n";
    echange = valeur.compare_exchange_strong(attendu, 30);  // attendu est 20 maintenant
    std::cout << "CAS (attendu=10, valeur=20) : échangé=" << echange
              << " (échoue car valeur≠attendu)\n";
}

// ─────────────────────────────────────────────
// 4. std::async et std::future
// ─────────────────────────────────────────────

// Calcul intensif simulé
long long sommeParallele(int debut, int fin) {
    long long s = 0;
    for (int i = debut; i <= fin; ++i) s += i;
    return s;
}

void demo_async_future() {
    std::cout << "\n── std::async + std::future ──\n";

    // Lancer un calcul asynchrone
    auto futur = std::async(std::launch::async,
                            sommeParallele, 1, 1000000);

    // Pendant ce temps, on fait autre chose
    std::cout << "Calcul lancé asynchronement...\n";
    std::cout << "  (le thread principal continue)\n";

    // get() : attendre le résultat (bloque si pas encore prêt)
    long long resultat = futur.get();
    std::cout << "Somme(1..1000000) = " << resultat << "\n";

    // Vérifier si le résultat est prêt (non bloquant)
    auto f2 = std::async(std::launch::async, []() {
        std::this_thread::sleep_for(5ms);
        return 42;
    });
    // Attendre avec timeout
    auto statut = f2.wait_for(1ms);
    if (statut == std::future_status::ready) {
        std::cout << "Résultat prêt : " << f2.get() << "\n";
    } else if (statut == std::future_status::timeout) {
        std::cout << "Pas encore prêt, on attend...\n";
        std::cout << "Résultat : " << f2.get() << "\n";
    }

    // Diviser pour régner : somme en parallèle sur 4 segments
    const long long N = 10000000LL;
    const int NSEG = 4;
    long long segment = N / NSEG;

    std::vector<std::future<long long>> futurs;
    for (int i = 0; i < NSEG; ++i) {
        long long debut = i * segment + 1;
        long long fin   = (i == NSEG - 1) ? N : (i + 1) * segment;
        futurs.push_back(std::async(std::launch::async,
            sommeParallele,
            static_cast<int>(debut),
            static_cast<int>(fin)));
    }

    long long total = 0;
    for (auto& f : futurs) total += f.get();
    std::cout << "Somme parallèle(1.." << N << ") = " << total
              << " (attendu " << N * (N + 1) / 2 << ")\n";

    // std::promise : envoyer une valeur depuis un thread vers un autre
    std::promise<std::string> promesse;
    auto futur_msg = promesse.get_future();

    std::thread t([](std::promise<std::string> p) {
        std::this_thread::sleep_for(2ms);
        p.set_value("Message du thread producteur");
    }, std::move(promesse));

    std::cout << "En attente du message...\n";
    std::cout << "Reçu : " << futur_msg.get() << "\n";
    t.join();
}

// ─────────────────────────────────────────────
// 5. std::condition_variable — synchronisation producteur/consommateur
// ─────────────────────────────────────────────

void demo_condition_variable() {
    std::cout << "\n── std::condition_variable (producteur/consommateur) ──\n";

    std::queue<int> file_attente;
    std::mutex mtx;
    std::condition_variable cv;
    bool termine = false;
    int total_consomme = 0;

    // Producteur : ajoute 10 éléments avec des pauses
    std::thread producteur([&]() {
        for (int i = 1; i <= 10; ++i) {
            {
                std::lock_guard<std::mutex> g{mtx};
                file_attente.push(i);
            }
            cv.notify_one();   // réveille un consommateur endormi
            std::this_thread::sleep_for(1ms);
        }
        {
            std::lock_guard<std::mutex> g{mtx};
            termine = true;
        }
        cv.notify_all();   // réveille tous les consommateurs pour qu'ils finissent
    });

    // Consommateur : traite les éléments au fur et à mesure
    std::thread consommateur([&]() {
        while (true) {
            std::unique_lock<std::mutex> verrou{mtx};
            // wait() : 1) libère le mutex, 2) s'endort, 3) se réveille quand notifié,
            //           4) re-verrouille le mutex, 5) vérifie la condition (re-check)
            cv.wait(verrou, [&]() {
                return !file_attente.empty() || termine;
            });

            // Vider la file
            while (!file_attente.empty()) {
                int val = file_attente.front();
                file_attente.pop();
                total_consomme += val;
            }

            if (termine) break;
        }
    });

    producteur.join();
    consommateur.join();

    std::cout << "Somme des éléments consommés : " << total_consomme
              << " (attendu 55)\n";
}

// ─────────────────────────────────────────────
// 6. Pool de threads (Thread Pool simple, 4 threads)
// ─────────────────────────────────────────────

class ThreadPool {
public:
    explicit ThreadPool(std::size_t nb_threads) {
        // Démarrer les threads de travail
        workers_.reserve(nb_threads);
        for (std::size_t i = 0; i < nb_threads; ++i) {
            workers_.emplace_back([this, i]() {
                boucle_travail(static_cast<int>(i));
            });
        }
    }

    // Soumettre une tâche au pool — retourne un future pour le résultat
    template<typename F, typename... Args>
    auto soumettre(F&& f, Args&&... args)
        -> std::future<std::invoke_result_t<F, Args...>>
    {
        using ReturnType = std::invoke_result_t<F, Args...>;

        // Encapsuler la tâche dans un packaged_task pour récupérer le résultat
        auto tache = std::make_shared<std::packaged_task<ReturnType()>>(
            [f = std::forward<F>(f),
             args_tuple = std::make_tuple(std::forward<Args>(args)...)]() mutable {
                return std::apply(std::move(f), std::move(args_tuple));
            }
        );
        auto futur = tache->get_future();

        {
            std::lock_guard<std::mutex> g{mtx_};
            if (arret_) {
                throw std::runtime_error("ThreadPool arrêté");
            }
            taches_.emplace([tache]() { (*tache)(); });
        }
        cv_.notify_one();

        return futur;
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> g{mtx_};
            arret_ = true;
        }
        cv_.notify_all();            // réveiller tous les threads
        for (auto& w : workers_) {
            if (w.joinable()) w.join();
        }
    }

    std::size_t nb_threads() const { return workers_.size(); }

private:
    void boucle_travail(int id) {
        while (true) {
            std::function<void()> tache;
            {
                std::unique_lock<std::mutex> verrou{mtx_};
                cv_.wait(verrou, [this]() {
                    return arret_ || !taches_.empty();
                });
                if (arret_ && taches_.empty()) return;
                tache = std::move(taches_.front());
                taches_.pop();
            }
            tache();   // exécuter la tâche hors du lock
        }
    }

    std::vector<std::thread>          workers_;
    std::queue<std::function<void()>> taches_;
    std::mutex                        mtx_;
    std::condition_variable           cv_;
    bool                              arret_{false};
};

void demo_thread_pool() {
    std::cout << "\n── Thread Pool (4 threads) ──\n";

    ThreadPool pool{4};
    std::cout << "Pool créé avec " << pool.nb_threads() << " threads\n";

    const int N = 16;

    // Soumettre N tâches indépendantes
    std::vector<std::future<long long>> futurs;
    futurs.reserve(N);
    for (int i = 0; i < N; ++i) {
        futurs.push_back(pool.soumettre([i]() -> long long {
            // Calcul : somme de 0..i*100
            long long s = 0;
            for (int j = 0; j <= i * 100; ++j) s += j;
            return s;
        }));
    }

    // Récupérer tous les résultats
    long long somme_totale = 0;
    for (int i = 0; i < N; ++i) {
        long long res = futurs[i].get();
        somme_totale += res;
    }
    std::cout << "Somme de tous les résultats : " << somme_totale << "\n";

    // Tâches hétérogènes : mélange de calculs et d'accès chaîne
    std::mutex mtx_out;
    std::vector<std::future<std::string>> futurs_str;
    for (int i = 0; i < 8; ++i) {
        futurs_str.push_back(pool.soumettre([i, &mtx_out]() -> std::string {
            std::ostringstream oss;
            oss << "tache_" << i << "_resultat_" << (i * i);
            return oss.str();
        }));
    }

    std::cout << "Résultats hétérogènes :\n";
    for (auto& f : futurs_str) {
        std::cout << "  " << f.get() << "\n";
    }

    // Le destructeur du pool attend que toutes les tâches soient terminées
    std::cout << "Destruction du pool (join automatique)...\n";
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    std::cout << "=== Chapitre 23 : Concurrence ===\n";
    std::cout << std::boolalpha;

    demo_thread_base();
    demo_mutex();
    demo_atomic();
    demo_async_future();
    demo_condition_variable();
    demo_thread_pool();

    std::cout << "\n=== Fin du chapitre 23 ===\n";
    return 0;
}
