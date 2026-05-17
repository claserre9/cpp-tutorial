// ============================================================
// Chapitre 12 — Héritage
// Sujets : héritage simple/multiple, protected,
//          appel constructeur parent, redéfinition,
//          slicing, hiérarchie Animal → Chien/Chat
// Compilation : g++ -std=c++20 -o ch12 main.cpp
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>     // std::unique_ptr (pour éviter le slicing)

// ============================================================
// 1. Classe de base : Animal
// ============================================================

class Animal {
public:
    // Constructeur
    Animal(const std::string& nom, int age, const std::string& espece)
        : nom_(nom), age_(age), espece_(espece)
    {
        std::cout << "  [Animal::ctor] " << nom_ << "\n";
    }

    // Constructeur de copie
    Animal(const Animal& a)
        : nom_(a.nom_), age_(a.age_), espece_(a.espece_)
    {
        std::cout << "  [Animal::copie] " << nom_ << "\n";
    }

    // Destructeur VIRTUEL — indispensable pour l'héritage avec polymorphisme
    // Sans virtual, détruire via un pointeur de base ne détruit pas la partie dérivée
    virtual ~Animal() {
        std::cout << "  [Animal::dtor] " << nom_ << "\n";
    }

    // ---- Accesseurs ----
    const std::string& nom()    const { return nom_;    }
    int                age()    const { return age_;    }
    const std::string& espece() const { return espece_; }

    // ---- Méthodes virtuelles — peuvent être redéfinies par les classes dérivées ----
    virtual std::string cri() const {
        return "(son générique)";
    }

    virtual void dormir() const {
        std::cout << nom_ << " dort paisiblement.\n";
    }

    // ---- Méthode non-virtuelle — ne peut pas être redéfinie (masquage seulement) ----
    void respirer() const {
        std::cout << nom_ << " (Animal) respire.\n";
    }

    // ---- Méthode utilisant virtual ----
    void sePresenter() const {
        std::cout << "Je suis " << nom_ << ", un(e) " << espece_
                  << " de " << age_ << " an(s). Mon cri : " << cri() << "\n";
    }

protected:
    // protected : accessible depuis cette classe ET les classes dérivées
    //             mais pas depuis l'extérieur
    std::string nom_;
    int         age_;
    std::string espece_;
};

// ============================================================
// 2. Première classe dérivée : Chien
// ============================================================

class Chien : public Animal {
    // 'public' : les membres publics/protégés de Animal restent
    //            publics/protégés dans Chien
    // 'private' (défaut) : tout deviendrait privé
    // 'protected' : tout deviendrait protégé

public:
    // Appel explicite du constructeur parent dans la liste d'initialisation
    Chien(const std::string& nom, int age, const std::string& race)
        : Animal(nom, age, "Chien"), // constructeur parent
          race_(race)
    {
        std::cout << "  [Chien::ctor] " << nom_ << " (" << race_ << ")\n";
    }

    ~Chien() override {
        std::cout << "  [Chien::dtor] " << nom_ << "\n";
    }

    // Redéfinition (override) de cri()
    // 'override' vérifie à la compilation que la méthode parente existe bien
    std::string cri() const override {
        return "Woof !";
    }

    // Nouvelle fonctionnalité propre à Chien
    void rapporter() const {
        std::cout << nom_ << " va chercher la balle !\n";
    }

    void apprendre(const std::string& tour) {
        tours_.push_back(tour);
        std::cout << nom_ << " a appris : " << tour << "\n";
    }

    void montrerTours() const {
        std::cout << nom_ << " sait faire : ";
        if (tours_.empty()) {
            std::cout << "(rien)";
        } else {
            for (std::size_t i = 0; i < tours_.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << tours_[i];
            }
        }
        std::cout << "\n";
    }

    const std::string& race() const { return race_; }

private:
    std::string              race_;
    std::vector<std::string> tours_;
};

// ============================================================
// 3. Deuxième classe dérivée : Chat
// ============================================================

class Chat : public Animal {
public:
    Chat(const std::string& nom, int age, bool estDomestique)
        : Animal(nom, age, "Chat"),
          estDomestique_(estDomestique)
    {
        std::cout << "  [Chat::ctor] " << nom_ << "\n";
    }

    ~Chat() override {
        std::cout << "  [Chat::dtor] " << nom_ << "\n";
    }

    std::string cri() const override {
        return estDomestique_ ? "Miaou !" : "Feulement...";
    }

    void ronronner() const {
        std::cout << nom_ << " ronronne : prrrrrr...\n";
    }

    bool estDomestique() const { return estDomestique_; }

protected:
    bool estDomestique_;
};

// ============================================================
// 4. Héritage en chaîne : Chaton dérive de Chat
// ============================================================

class Chaton : public Chat {
public:
    Chaton(const std::string& nom)
        : Chat(nom, 0, true), // un chaton est jeune et domestique
          energie_(100)
    {
        std::cout << "  [Chaton::ctor] " << nom_ << "\n";
    }

    ~Chaton() override {
        std::cout << "  [Chaton::dtor] " << nom_ << "\n";
    }

    std::string cri() const override {
        return "Miouuu ! (chaton)";
    }

    void jouer() {
        if (energie_ >= 20) {
            energie_ -= 20;
            std::cout << nom_ << " joue ! (énergie=" << energie_ << ")\n";
        } else {
            std::cout << nom_ << " est trop fatigué pour jouer.\n";
        }
    }

private:
    int energie_;
};

// ============================================================
// 5. Héritage multiple
// ============================================================

class EstimableFinancierement {
public:
    explicit EstimableFinancierement(double valeur)
        : valeur_(valeur) {}

    virtual double valeurMarchande() const { return valeur_; }

    virtual ~EstimableFinancierement() = default;

protected:
    double valeur_;
};

class Pur : public Animal, public EstimableFinancierement {
    // Héritage multiple : Pur hérite de Animal ET de EstimableFinancierement
public:
    Pur(const std::string& nom, int age, const std::string& race, double valeur)
        : Animal(nom, age, "Cheval"),
          EstimableFinancierement(valeur),
          race_(race)
    {}

    std::string cri() const override { return "Hiiiiih !"; }

    double valeurMarchande() const override {
        // Bonus d'age : cheval prime (entre 4 et 8 ans) vaut plus
        double bonus = (age_ >= 4 && age_ <= 8) ? 1.3 : 1.0;
        return valeur_ * bonus;
    }

    void galoper() const {
        std::cout << nom_ << " (" << race_ << ") galope !\n";
    }

private:
    std::string race_;
};

// ============================================================
// 6. Démonstration du slicing
// ============================================================

void demonstrerSlicing()
{
    std::cout << "\n=== Problème du slicing ===\n";

    Chien rex("Rex", 3, "Berger Allemand");

    // Slicing : on copie un Chien dans un Animal
    // La partie "Chien" est perdue (tranchée)
    Animal animalCopie = rex; // constructeur de copie de Animal
    std::cout << "rex.cri()         = " << rex.cri()         << "\n"; // Woof !
    std::cout << "animalCopie.cri() = " << animalCopie.cri() << "\n"; // (son générique) !
    std::cout << "→ La partie Chien a été 'tranchée' (sliced)\n";

    std::cout << "\n--- Solution : utiliser des pointeurs/références ---\n";
    Animal& refAnimal = rex;
    std::cout << "refAnimal.cri() = " << refAnimal.cri() << "\n"; // Woof ! (polymorphisme)
}

// ============================================================
// main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Hiérarchie Animal → Chien/Chat
    // --------------------------------------------------------
    std::cout << "=== Création des animaux ===\n";

    Chien rex("Rex", 3, "Berger Allemand");
    Chat  luna("Luna", 5, true);
    Chat  sauvage("Tigrou", 4, false);
    Chaton mimi("Mimi");

    std::cout << "\n=== Présentation ===\n";
    rex.sePresenter();
    luna.sePresenter();
    sauvage.sePresenter();
    mimi.sePresenter();

    // --------------------------------------------------------
    // 2. Fonctionnalités spécifiques
    // --------------------------------------------------------
    std::cout << "\n=== Fonctionnalités spécifiques ===\n";

    rex.rapporter();
    rex.apprendre("s'asseoir");
    rex.apprendre("rouler");
    rex.apprendre("donner la patte");
    rex.montrerTours();

    luna.ronronner();
    mimi.jouer();
    mimi.jouer();
    mimi.jouer();
    mimi.jouer();
    mimi.jouer(); // 5 fois = 100 énergie dépensée → trop fatigué

    // --------------------------------------------------------
    // 3. Polymorphisme via pointeurs de base
    // --------------------------------------------------------
    std::cout << "\n=== Polymorphisme (pointeurs de base) ===\n";

    std::vector<Animal*> zoo = {&rex, &luna, &sauvage, &mimi};

    for (const Animal* a : zoo) {
        std::cout << a->nom() << " dit : " << a->cri() << "\n";
    }

    std::cout << "\nTous les animaux dorment :\n";
    for (const Animal* a : zoo) {
        a->dormir(); // appel virtuel → comportement selon le type réel
    }

    // --------------------------------------------------------
    // 4. Méthode non-virtuelle (masquage vs redéfinition)
    // --------------------------------------------------------
    std::cout << "\n=== Méthode non-virtuelle (masquage) ===\n";

    Animal* ptr = &rex;
    ptr->respirer();  // appelle Animal::respirer (non-virtuelle)
    rex.respirer();   // idem (pas de masquage ici, Chien n'a pas de respirer)

    // --------------------------------------------------------
    // 5. Appel constructeur/destructeur en cascade
    // --------------------------------------------------------
    std::cout << "\n=== Création et destruction en cascade ===\n";
    {
        Chaton petitChat("Pixel");
        petitChat.sePresenter();
        petitChat.ronronner(); // hérité de Chat
    } // destruction : Chaton::dtor → Chat::dtor → Animal::dtor

    // --------------------------------------------------------
    // 6. Héritage multiple
    // --------------------------------------------------------
    std::cout << "\n=== Héritage multiple ===\n";

    Pur etalon("Pegase", 6, "Pur-sang Anglais", 50000.0);
    etalon.sePresenter();
    etalon.galoper();
    std::cout << "Valeur marchande : " << etalon.valeurMarchande() << " €\n";

    // Accès via pointeur de base Animal
    Animal* anim = &etalon;
    std::cout << "Via Animal* : " << anim->cri() << "\n";

    // Accès via pointeur de base EstimableFinancierement
    EstimableFinancierement* fin = &etalon;
    std::cout << "Via EstimableFinancierement* : " << fin->valeurMarchande() << " €\n";

    // --------------------------------------------------------
    // 7. Slicing
    // --------------------------------------------------------
    demonstrerSlicing();

    // --------------------------------------------------------
    // 8. Pointeurs intelligents pour éviter le slicing
    // --------------------------------------------------------
    std::cout << "\n=== unique_ptr (pas de slicing) ===\n";

    std::vector<std::unique_ptr<Animal>> refuge;
    refuge.push_back(std::make_unique<Chien>("Buddy", 2, "Labrador"));
    refuge.push_back(std::make_unique<Chat>("Félix", 7, true));
    refuge.push_back(std::make_unique<Chaton>("Pixel2"));

    std::cout << "Animaux au refuge :\n";
    for (const auto& a : refuge) {
        a->sePresenter();
    }
    // Les destructeurs virtuels garantissent la destruction correcte

    // --------------------------------------------------------
    // 9. Résumé
    // --------------------------------------------------------
    std::cout << "\n=== Résumé héritage ===\n";
    std::cout << "Héritage public    : les membres public/protected restent tels quels\n";
    std::cout << "Héritage protected : public → protected\n";
    std::cout << "Héritage private   : tout devient private\n";
    std::cout << "virtual            : permet le polymorphisme\n";
    std::cout << "override           : vérifie la redéfinition à la compilation\n";
    std::cout << "virtual ~dtor      : essentiel pour la destruction correcte\n";
    std::cout << "Slicing            : évité grâce aux pointeurs/références\n";

    std::cout << "\n=== Destruction des animaux de la portée principale ===\n";
    // rex, luna, sauvage, mimi → détruits à la fin de main
    return 0;
}
