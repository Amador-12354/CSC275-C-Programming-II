// Assignment Allocation and Deallocation of Memory.cpp : This file contains the 'main' function. Program execution begins and ends there.
//7/8/2025
#include <iostream>
#include<string>
using namespace std;

//Define simple Pet struct
struct Pet {
    string* name; //dynamically allocated string
    int* age; //dynamically allocated int
    float* weight; //dynamically allocated float
    double* happiness; //dynamically allocated double

    //A constructor to allocate memory
    Pet(string n, int a, float w, double h) {
        cout << "\n---Allocating memory for a new pet---" << endl;

        name = new string(n);
        cout << "Allocated name at: " << name << " with value: " << *name << endl;

        age = new int(a);
        cout << "Allocated age at: " << age << " with value: " << *age << endl;

        weight = new float(w);
        cout << "Allocated weight at: " << weight << " with value: " << *weight << endl;

        happiness = new double(h);
        cout << "Allocated happiness at: " << happiness << " with value: " << *happiness << endl;
        
    }

    //Destructor to deallocate memory
    ~Pet() {
        cout << "\n--- Deallocating memory for pet: " << *name << "---" << endl;

        delete name;
        cout << "Successfully deallocated name pointer" << endl;

        delete age;
        cout << "Successfully deallocated age pointer" << endl;

        delete weight;
        cout << "Successfully deallocated weight pointer" << endl;

        delete happiness;
        cout << "Successfully deallocated happiness pointer" << endl;

    }

    //Display pet info
    void showInfo() {
        cout << "\n--- Pet Info ---" << endl;
        cout << "Name: " << *name << endl;
        cout << "Age: " << *age << " years" << endl;
        cout << "Weight: " << *weight << " lbs" << endl;
        cout << "Happiness: " << *happiness << " %" << endl;
    }
};

void displayIntro() {
    cout << "===========================================================================" << endl;
    cout << "Welcome to the Pet Adpotion Center!" << endl;
    cout << "Today, you'll adopt 5 pets and learn about memory allocation as a bonus" << endl;
    cout << "===========================================================================";
}

int main()
{
    displayIntro();

    //Create 5 pet objects
    Pet* pet1 = new Pet("Balto", 13, 10, 100);
    Pet* pet2 = new Pet("Spike", 4, 30.2, 80.5);
    Pet* pet3 = new Pet("Luna", 1, 8.2, 95.8);
    Pet* pet4 = new Pet("Shadow", 3, 22.7, 50.4);
    Pet* pet5 = new Pet("Mable", 3, 12, 100);

    cout << "\nGreat! You have adopted 5 pets. Lets meet them" << endl;

    pet1->showInfo();
    pet2->showInfo();
    pet3->showInfo();
    pet4->showInfo();
    pet5->showInfo();

    cout << "\nAlright. Now we will release (delete) the pets and deallocate their memory";

    //Deallocate memory using delete
    delete pet1;
    delete pet2;
    delete pet3;
    delete pet4;
    delete pet5;

    cout << "\nAll memroy has been successfully deallocated. No memory leakes" << endl;
    cout << "Thank you for visiting the Pet Adoptation Center and learning about heap memory.";


}
