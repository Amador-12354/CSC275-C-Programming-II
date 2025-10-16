// In Class OOP.cpp : This file contains the 'main' function. Program execution begins and ends there.
// 7/10/2025
// OOP of a simple Car Rental System
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

//Vehicle class is going to be the base class
class Vehicle {
private: //All this information is private no one can see it other than people with key
    string make;
    string model;
    string plateNumber;
    double rentalRate = 0.0;
    bool isAvailable = true;
public:
    //Constructor
    Vehicle(string mk, string mod, string plate, double rate) 
        : make(mk), model(mod), plateNumber(plate), rentalRate(rate), isAvailable(true) {
    };

    //Will calcuate total rental cost based on days
    virtual double calculateRentalPrice(int days) {
        return days * rentalRate;
    }

    //Show vehicle details
    virtual void displayInfo() {
        cout << make << " " << model << " | Plate: " << plateNumber << " | $ " << rentalRate << "/day | "
            << (isAvailable ? "Available" : "Not Available") << endl;
    }

    //The getters and setters
    string getPlateNumber() {
        return plateNumber;
    }
    bool getAvailability() const {
        return isAvailable;
    }
    void setAvailability(bool available) {
        isAvailable = available;
    }

    //Overloaded output operator for display
    friend ostream& operator<<(ostream& out, const Vehicle& v) {
        out << v.make << " " << v.model << " ($" << v.rentalRate << "/day)";
        return out;
    }
};

//Customer class
class Customer {
private:
    string name;
public:
    Customer(string n) :name(n) {}
    string getName() {
        return name;
    }
};

//Rental class
class Rental {
private:
    Vehicle* vehicle;
    Customer customer;
    int rentalDays;
    double totalCost;
public:
    //Constructor that will create a rental and calcute cost
    Rental(Vehicle* v, const Customer c, int days) :vehicle(v), customer(c), rentalDays(days) {
        if (!v->getAvailability())
            throw runtime_error("Vehicle is not available");
        totalCost = v->calculateRentalPrice(days);
        v->setAvailability(false); //Mark as rented
    }

    //This will print a simple receipt
    void printReceipt() {
        cout << "\n------Rental Receipt------" << endl;
        cout << "Customer: " << customer.getName() << endl;
        cout << "Vehicle: " << *vehicle << endl;
        cout << "Days: " << rentalDays << endl;
        cout << "Total Cost: $" << totalCost << endl;
    }
};

//Rental Manager class
class RentalManager {
private:
    vector<Vehicle*> vehicles; //List of all vehicles

public:
    //Will add a new vehicle
    void addVehicle(Vehicle* v) {
        vehicles.push_back(v);
    }

    //List of the only available vehicles
    void listAvailableVehicles() {
        cout << "\nAvailable Vehicles:\n";
        for (Vehicle* v : vehicles) {
            if (v->getAvailability()) {
                v->displayInfo();
            }
        }
    }

    //Find a vehicle by its plate number
    Vehicle* findVehicleByPlate(string plate) {
        for (Vehicle* v : vehicles) {
            if (v->getPlateNumber() == plate && v->getAvailability()) {
                return v;
            }
        }
        return nullptr;
    }

    //Added to delete all vehicle pointers
    ~RentalManager() {
        for (Vehicle* v : vehicles) {
            delete v;
        }
    }
};

int main()
{
    //Create a manager
    RentalManager manager;

    //Add some vehicles
    manager.addVehicle(new Vehicle("Toyota", "Camry", "AMA4763", 40.0));
    manager.addVehicle(new Vehicle("Nissan", "Altima", "XYZA789", 38.5));
    manager.addVehicle(new Vehicle("Lamborghini", "Huracan", "2COLD", 200));

    //Will use try to catch any errors
    try {
        //List all the available vehicles
        manager.listAvailableVehicles();

        //Ask for user input
        string plate;
        cout << "\nPlease enter the plate number you want to rent: ";
        cin >> plate;

        Vehicle* selected = manager.findVehicleByPlate(plate);
        if (!selected)
            throw runtime_error("Vehicle not found or unavailable.");
        
        //Get custmer name
        string name;
        cout << "Enter your name please: ";
        cin.ignore();
        getline(cin, name);

        //Get number of days of customer wants to rent
        int days;
        cout << "Enter rental days: ";
        cin >> days;
        if (days <= 0)
            throw invalid_argument("Rental days must be postive.");

        //Create customer and rental for records
        Customer customer(name);
        Rental rental(selected, customer, days);

        //Show receipt
        rental.printReceipt();
    }
    catch (exception& e) {
        //Will handle any errors
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}

