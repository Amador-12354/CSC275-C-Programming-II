//Pirates vs Ninjas Part 2
//5/26/2025

#include <iostream>
using namespace std;

//New base class 
class GameStructure {
public:
    virtual void Help() = 0; //Pure virtual for Help function to be overridden
};

//Character class with GameStructure as parent class
class Character : public GameStructure {
private:
    int health; //Private health variable

public:
    Character() {
        health = 100;
    } //Need this to modify constructor
    string Name; //character name

    int GetHealth() { //This is the getter for health encapsulation
        return health;
    }

    void SetHealth(int h) { //This is the setter for the health
        //A setter with abstraction to ensure health never goes below 0
        if (h < 0) {
            health = 0; //changed h for code to check if health reached 0
            cout << "GAME OVER" << endl; //Will display when health reaches 0
        }
        else {
            health = h;
        }
    }

    //Talk method will be a base tha thas no parameters
    void Talk() {
        cout << Name << " says: Ready for Battle!" << endl;
    }

    //This will overload Talk method with some parameters
    void Talk(string name, string stuffToSay) {
        cout << name << " says: " << stuffToSay << endl;
    }

    //this virtual attack method will default to 10
    virtual int Attack() {
        return 10;
    }

    //This will override Help() basically an empty in base class
    virtual void Help() override {}
};

class Ninja : public Character {
public:
    Ninja(string name, int health) { //Constructor
        this->Name = name;
        SetHealth(health); //Will set inital health
    }
    void ThrowStars() { //Method to have ninja throw stars
        cout << Name << " I am throwing stars!" << endl;
    }
    //Override attack method
    int Attack() override {
        return 25;
    }
    //Ninja Help info
    void Help() override {
        cout << "Ninjas are stealthy and can use throwing stars to deal damage quickly!" << endl;
    }
};

class Pirate : public Character {
public:
    Pirate(string name, int health) { //Constructor that initailizes name & health
        Name = name;
        SetHealth(health); //Will set intial health
    }

    void UseSword() {//Method to have pirate swing sword
        cout << Name << " I am swooshing my sword!" << endl;
    }
    //Override attack method
    int Attack()override {
        return 25;
    }

    //This is the pirate Help info
    void Help() override {
        cout << "Pirates are strong and swing their swords to crush their enemies!" << endl;
    }
};


//Display for game
static void introDisplay() { //static will not make it static anymore helped stop warnings
    cout << "=======================================" << endl;
    cout << "           PIRATES VS NINJAS" << endl;
    cout << "=======================================" << endl;
    cout << "       Two legends. One codebase." << endl;
    cout << "   Fight for glory - or fade into 404." << endl << endl;
}

// Battle simulator function
static void BattleSimulator(Ninja& ninja, Pirate& pirate) {

    // Seed random generator
    srand(time(0));
    cout << endl;
    cout << "============ BATTLE STARTS ============\n";

    // Loop until one character's health is 0 or less
    while (ninja.GetHealth() > 0 && pirate.GetHealth() > 0) {
        // Ninja attacks first
        int ninjaAttack = ninja.Attack(); //Uses the override method
        pirate.SetHealth(pirate.GetHealth() - ninjaAttack);
        ninja.ThrowStars();
        cout << pirate.Name << " takes " << ninjaAttack << " damage! Health: " << pirate.GetHealth() << endl;

        if (pirate.GetHealth() <= 0) {
            cout << pirate.Name << " has fallen!\n";
            break;
        }

        //Pirate Attacks
        int pirateAttack = pirate.Attack(); //override method is used here as well
        ninja.SetHealth(ninja.GetHealth() - pirateAttack);
        pirate.UseSword();
        cout << ninja.Name << " takes " << pirateAttack << " damage! Health: " << ninja.GetHealth() << endl;

        if (ninja.GetHealth() <= 0) {
            cout << ninja.Name << " has fallen!\n";
            break;
        }

        cout << "----------------------" << endl;
    }

    // Will determine winner
    if (ninja.GetHealth() > 0) {
        cout << ninja.Name << " wins the battle!\n";
    }
    else {
        cout << pirate.Name << " wins the battle!\n";
    }
}

int main()
{
    introDisplay(); //Will call intro

    Ninja ninja1("Raiden", 100); //Ninja was created
    Pirate pirate1("BlackJack", 100); //Pirate was created

    //Demonstrate polymorphism with Talk()
    ninja1.Talk(); //No parameters
    pirate1.Talk("BlackJack", "I'm ready to plunder"); //Overloaded

    //Will call the Help method from each
    ninja1.Help();
    pirate1.Help();

    //Inital health will be set
    cout << ninja1.Name << " has " << ninja1.GetHealth() << " health points." << endl;
    cout << pirate1.Name << " has " << pirate1.GetHealth() << " health points." << endl;

    //Will start battle simulator
    BattleSimulator(ninja1, pirate1);
    return 0;
}