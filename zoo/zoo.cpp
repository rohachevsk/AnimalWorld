#include <iostream>
#include <string>
using namespace std;

//Базовый класс для травоядных
class Herbivore {
protected:
    int weight;
    bool alive;
    string name;

public:
    Herbivore(int w, string n) : weight(w), alive(true), name(n) {}
    virtual ~Herbivore() = default;

    virtual void EatGrass() {} 

    int GetWeight() const { return weight; }
    bool IsAlive() const { return alive; }
    string GetName() const { return name; }

    void Die() { alive = false; }

    virtual void ShowInfo() const {
        cout << name << " (" << weight << " kg, "
            << (alive ? "alive" : "dead") << ")" << endl;
    }
};

//Базовый класс для хищников
class Carnivore {
protected:
    int power;
    string name;

public:
    Carnivore(int p, string n) : power(p), name(n) {}
    virtual ~Carnivore() = default;

    virtual void Hunt(Herbivore* h) {} 

    int GetPower() const { return power; }
    string GetName() const { return name; }

    virtual void ShowInfo() const {
        cout << name << " (power: " << power << ")" << endl;
    }
};

// Конкретные травоядные
class Wildebeest : public Herbivore {
public:
    Wildebeest() : Herbivore(50, "Wildebeest") {}

    void EatGrass() {
        if (alive) {
            weight += 5;
            cout << name << " eats grass. Now weight is " << weight << " kg.\n";
        }
    }
};

class Bison : public Herbivore {
public:
    Bison() : Herbivore(120, "Bison") {}

    void EatGrass() {
        if (alive) {
            weight += 8;
            cout << name << " eats grass. Now weight is " << weight << " kg.\n";
        }
    }
};

//Конкретные хищники
class Lion : public Carnivore {
public:
    Lion() : Carnivore(80, "Lion") {}

    void Hunt(Herbivore* h) {
        if (!h->IsAlive()) {
            cout << name << " says: this one is already dead.\n";
            return;
        }

        cout << name << " tries to hunt " << h->GetName() << "...\n";

        if (power > h->GetWeight()) {
            cout << "Success! " << name << " eats " << h->GetName() << ".\n";
            power += 10;
            h->Die();
        }
        else {
            cout << "Fail! " << h->GetName() << " is too strong.\n";
            power -= 5;
        }
    }
};

class Wolf : public Carnivore {
public:
    Wolf() : Carnivore(60, "Wolf") {}

    void Hunt(Herbivore* h) {
        if (!h->IsAlive()) {
            cout << name << " says: no, it’s already dead.\n";
            return;
        }

        cout << name << " hunts " << h->GetName() << "...\n";

        if (power > h->GetWeight()) {
            cout << "Good job! " << name << " eats " << h->GetName() << ".\n";
            power += 8;
            h->Die();
        }
        else {
            cout << "Oh no! " << h->GetName() << " runs away.\n";
            power -= 5;
        }
    }
};

//Континенты
class Continent {
public:
    virtual ~Continent() = default;
    virtual Herbivore* CreateHerbivore() { return nullptr; }
    virtual Carnivore* CreateCarnivore() { return nullptr; }
    virtual string GetName() const { return ""; }
};

class Africa : public Continent {
public:
    Herbivore* CreateHerbivore() { return new Wildebeest(); }
    Carnivore* CreateCarnivore() { return new Lion(); }
    string GetName() const { return "Africa"; }
};

class NorthAmerica : public Continent {
public:
    Herbivore* CreateHerbivore() { return new Bison(); }
    Carnivore* CreateCarnivore() { return new Wolf(); }
    string GetName() const { return "North America"; }
};

//Мир животных
class AnimalWorld {
    Herbivore* herbivore;
    Carnivore* carnivore;
    Continent* continent;

public:
    AnimalWorld(Continent* c) : continent(c) {
        herbivore = continent->CreateHerbivore();
        carnivore = continent->CreateCarnivore();

        cout << "\nWelcome to " << continent->GetName() << "!\n";
        herbivore->ShowInfo();
        carnivore->ShowInfo();
    }

    ~AnimalWorld() {
        delete herbivore;
        delete carnivore;
    }

    void FeedHerbivore() { herbivore->EatGrass(); }
    void Hunt() { carnivore->Hunt(herbivore); }

    void ShowStatus() const {
        cout << "\n--- Current Status ---\n";
        herbivore->ShowInfo();
        carnivore->ShowInfo();
    }
};

//Главное меню
void ShowMenu() {
    cout << "\n===========================\n";
    cout << "     ANIMAL WORLD MENU     \n";
    cout << "===========================\n";
    cout << "1. Africa\n";
    cout << "2. North America\n";
    cout << "0. Exit\n";
    cout << "Your choice: ";
}

int main() {
    int choice;

    do {
        ShowMenu();
        cin >> choice;

        Continent* cont = nullptr;

        if (choice == 1) cont = new Africa();
        else if (choice == 2) cont = new NorthAmerica();
        else if (choice == 0) break;
        else {
            cout << "Wrong number. Try again.\n";
            continue;
        }

        AnimalWorld* world = new AnimalWorld(cont);

        int action;
        do {
            cout << "\n1. Feed herbivore\n";
            cout << "2. Carnivore hunts\n";
            cout << "3. Show status\n";
            cout << "4. Back to main menu\n";
            cout << "Your choice: ";
            cin >> action;

            switch (action) {
            case 1: world->FeedHerbivore(); break;
            case 2: world->Hunt(); break;
            case 3: world->ShowStatus(); break;
            }
        } while (action != 4);

        delete world;
        delete cont;

    } while (choice != 0);

    cout << "\nGoodbye!\n";
    return 0;
}
