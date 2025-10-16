//Chronicles of the Brave: The Beginning - Mini RPG Game 
//7/21/2025
#include <iostream>
#include<string>
#include <fstream> //Needed to use ofstream
#include<vector>
#include<thread>
#include<chrono>
#include<stdexcept>
#include <iterator>
#include<algorithm>
#include<mutex>
using namespace std;

//This function is the base class for the character
class Character {
protected:
    string name;
    int health;
    int maxHealth;
    int attackPower;
public:
    //This allows for protected values to be accessed
    Character(string n, int hp, int atk) : name(n), health(hp), maxHealth(hp), attackPower(atk) {
    }
    virtual ~Character(){
    }

    //Pure virtual function for attack (this is the polymorphism)
    virtual void attack(Character& target) = 0;

    //This function takes care of taking damage via encapsulation
    void takeDamage(int dmg) {
        health -= dmg;
            if (health < 0)
                health = 0;
    }
    bool isALive() const {
        return health > 0;
    }
    //Displays amount of health
    virtual void displayStatus() const { 
        cout << name << " HP: " << health << "/" << maxHealth << endl;
    }
    //Gets name of character
    string getName() const {
        return name;
    }
    //Gets health of character
    int getHealth() const {
        return health;
    }
    //Gets attack power on character
    int getAttackPower() const {
        return attackPower;
    }
};

//This is the player class which will be the base class for the Warrior and Mage class
class Player : public Character {
protected: //This is better than private so the Mage/Warrior classes can be sued directly
    int mana;
    int maxMana;
public:
    Player(string n, int hp, int atk, int m) : Character(n, hp, atk), mana(m), maxMana(m) {

    }
    virtual ~Player() {
    }
    virtual void attack(Character& target)override {
        //This is the basic attack which damage equals attack power
        cout << name << " attacks " << target.getName() << " for " << attackPower << " damage.\n";
        target.takeDamage(attackPower);
    }
    void displayStatus() const override {
        Character::displayStatus();
        cout << "Mana: " << mana << "/" << maxMana << endl;
    }
    int getMana() const {
        return mana;
    }
    void useMana(int cost) {
        mana -= cost;
        if (mana < 0) 
            mana = 0;
    }
    void restoreMana(int amount) {
        mana += amount;
        if (mana > maxMana)
            mana = maxMana; 
    }
};

//This is the warrior class that uses the public variable from the Player class
class Warrior :public Player {
public:
    Warrior(string n) : Player(n, 120, 20, 30) {

   }
    //This will override attack with special skills
    void attack(Character& target) override {
        cout << name << " swings sword with full power at " << target.getName() << " for " << attackPower << " damage.\n";
        target.takeDamage(attackPower);
    }
    //This is the special attack function for the warrior
    void specialAttack(Character& target) {
        int specialDamage = attackPower * 2;
        cout << name << " performs a special slash on " << target.getName() << " for " << specialDamage << " damage!\n";
        target.takeDamage(specialDamage);
    }
};

//This is the mage class that uses the public variable from the Player class
class Mage :public Player {
public:
    Mage(string n) : Player(n, 80, 15, 100) {

    }
    //Overrides attack with magic attack using mana
    void attack(Character& target) override {
        if (mana >= 10) {
            int magicDamage = attackPower + 10;
            cout << name << " casts a fireball at " << target.getName() << " for " << magicDamage << " damage.\n";
            target.takeDamage(magicDamage);
            useMana(10);
        }
        else {
            cout << name << " tries to cast fireball but you lack mana! Use weak staff attack for " << attackPower << " damage\n.";
            target.takeDamage(attackPower);
        }
    }
    void restoreMana(int amount) {
        mana += amount;
        if (mana > maxMana)
            mana = maxMana;
    }
};

//This is the enemy class that uses public variabel from the character class
class Enemy : public Character {
public:
    Enemy(string n, int hp, int atk) : Character(n, hp, atk) {
    }
    void attack(Character& target) override {
        cout << name << " attacks " << target.getName() << " for " << attackPower << " damage.\n";
        target.takeDamage(attackPower);
    }
};

//This is the template class for the inventory
template <typename T>
class Inventory {
private:
    vector<T> items;
public:
    void addItem(const T& item) {
        items.push_back(item);
    }
    void removeItem(int index) {
        if (index >= 0 && index < (int)items.size()) {
            items.erase(items.begin() + index);
        }
        else {
            throw out_of_range("invlaid item index");
        }
    }
    void displayItems() const {
        if (items.empty()) {
            cout << "Your inventory is empty.\n";
            return;
        }
        cout << "Inventory items:\n";
        int i = 0;
        for (auto it = items.begin(); it != items.end(); ++it, ++i) {
            cout << i << ": " << *it << "\n";
        }
    }
    int size() const {
        return (int)items.size();
    }
    //This is the iterator support
    typename vector<T>:: iterator begin() {
        return items.begin();
    }
    typename vector<T>:: iterator end() {
        return items.end();
    }
};

using Item = string;

//This will be the save/load player for user to load his progress
void savePlayer(const Player& player, const string& filename) {
    ofstream file(filename);
    if (!file) throw std::ios_base::failure("Error opening file for saving");

    file << player.getName() << "\n" << player.getHealth() << "\n" << player.getAttackPower() << "\n";
    file.close();
}

Player* loadPlayer(const string& filename) {
    ifstream file(filename);
    if (!file)
        throw std::ios_base::failure("Error opening file for loading");
    string name;
    int hp;
    int atk;
    getline(file, name);
    file >> hp >> atk;
    file.close();

    //Just for the demo this will always load as the warrior
    Player* player = new Warrior(name);
    return player; //This will restore hp/atk here

}

//This function will be the skill combo chain and this will use recursion
void skillCombo(int comboStep, int maxSteps) {
    if (comboStep > maxSteps) {
        cout << "Combo was completed!\n";
        return;
    }
    cout << "Performing attack combo step " << comboStep << "\n";
    skillCombo(comboStep + 1, maxSteps);
}

//This function is the enemy thinking timer using multithreading
std::mutex coutMutex;

void enemyThink(int seconds) {
    for (int i = seconds; i > 0; --i) {
        {
            lock_guard<mutex> guard(coutMutex);
            cout << "The enemy is thinking... " << i << " seconds left\n";
        }
        this_thread::sleep_for(chrono::seconds(1));
    }
    {
        lock_guard<mutex> guard(coutMutex);
        cout << "Enemy finished thinking\n";
    }
}


//Opening screen of game
void openingScreen() {
    cout << "----------------------------------------" << endl;
    cout << " WELCOME TO THE CHRONCILES OF THE BRAVE " << endl;
    cout << "               THE BEGINNING            " << endl;
    cout << "----------------------------------------" << endl;
    cout << endl;
    cout << "Instructions: \n";
    cout << "- Decide your character class either Warrior or Mage.\n";
    cout << "- Battle enemies using different attacks and speical skills\n";
    cout << "- Make sure to manage your health and mana wisely\n";
    cout << "- Make sure to save your game to load it up later\n\n";
}

//This function will be the main menu for the game
void mainMenu() {
    int choice = 0;
    Player* player = nullptr;
    Inventory<Item> inventory;

    while (true) {
        cout << "\n---MAIN MENU---\n";
        cout << "1. Start a New Game\n";
        cout << "2. Load Game\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        try {
            if (cin.fail()) {
                throw invalid_argument("Invalid input. Please enter a number between 1-3");
            }
            if (choice == 1) {
                string playerName;
                int classChoice;
                cout << "Enter your name: ";
                cin >> playerName;
                cout << "Choose your class:\n 1.Warrior\n2. Mage\nEnter choice: ";
                cin >> classChoice;

                if (classChoice == 1) {
                    player = new Warrior(playerName);
                }
                else if (classChoice == 2) {
                    player = new Mage(playerName);
                }
                else {
                    throw invalid_argument("Invalid class choice");
                }
                cout << "Your character was created! Welcome, " << player->getName() << "\n";
                //Here a simple battle simulation will start
                Enemy enemy("Goblin", 50, 10);

                //This will start the enemy to shart thinking
                thread enemyThread(enemyThink, 5);

                while (player->isALive() && enemy.isALive()) {
                    cout << "\nYour turn:\n";
                    cout << "1. Attack\n2. Special Combo\nEnter your choice: ";
                    int action;
                    cin >> action;
                    
                    if (action == 1) {
                        player->attack(enemy);
                    }
                    else if (action == 2) {
                        cout << "Performing skill!\n";
                        skillCombo(1, 3); //Here is the recursive combo example
                        enemy.takeDamage(player->getAttackPower() * 3); //extra damage
                    }
                    else {
                        cout << "Invalid action. Your turn has been skipped.\n";
                    }
                    if (!enemy.isALive()) {
                        cout << "You defeated the " << enemy.getName() << " !\n";
                        break;
                    }
                    cout << "Enemy's turn...\n";
                    enemy.attack(*player);

                    if (!player->isALive()) {
                        cout << "You have been defeat. GAME OVER\n";
                        break;
                    }
                    player->displayStatus();
                    enemy.displayStatus();
                }
                enemyThread.join();

                //After the battle it will save player data
                try {
                    savePlayer(*player, "savegame.txt");
                    cout << "Game has been saved\n";
                }
                catch (exception& e) {
                    cout << "Failed to save game: " << e.what() << "\n";
                }
                delete player;
                player = nullptr;
            }
            else if (choice == 2) {
                try {
                    player = loadPlayer("savegame.txt");
                    cout << "Game has loaded. WELCOME BACK, " << player->getName() << "!\n";
                    player->displayStatus();
                    delete player;
                    player = nullptr;
                }
                catch (exception& e) {
                    cout << "Failed to load game: " << e.what() << "\n";
                }
            }
            else if (choice == 3) {
                cout << "Exiting the game. Goodbye!\n";
                break;
            }
            else {
                cout << "Invalid menu choice. TRY AGAIN\n";
            }
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << "\n";
            cin.clear();
            cin.ignore(10000,'\n');
        }
    }
}

int main()
{
    openingScreen();
    mainMenu();
    return 0;
}