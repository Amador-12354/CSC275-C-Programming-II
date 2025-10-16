//Amador Leon 6/2/2025
//Exception

//This code will ensure someone is 21 or older to buy restricted items 
//like alcohol or any item that requires buyer to be over 21
#include <iostream>
#include <string> //For the name and any other string input
#include <stdexcept> // For any standard exception types
using namespace std;


//This function checks that buyer's name is valid and it has to be filled out
void checkName(const string& name) {
    if (name.empty()) {
        throw invalid_argument("Name cannot be empty. MUST ENTER NAME");
    }

    //Had to search for how to write code for it to run an error when user adds a number or invalid name
    // Check each character: allow only letters and spaces
    for (char ch : name) {
        if (!isalpha(ch) && !isspace(ch)) {
            throw invalid_argument("Name must contain only letters and spaces.");
        }
    }
}
//This function checks the person age
void checkEligibility(int age) {
    if (age < 0) {
        throw invalid_argument("Age cannot be negative"); //The user can't not enter a negative number for age
    }
    else if (age < 21) {
        throw domain_error("You must be at least 21 to buy restricted items");
    }
    else if (age == 21) {
        cout << "You just made it! You're exactly 21. Access granted.\n";
    }
    else {
        cout << "You're over 21. Access granted.\n";
    }
}

void introDisplay() { //Will display this when called
     cout << "=====================================================================\n";
     cout << "              Age Verification for Restricted Items\n";
     cout << "=====================================================================\n";
     cout << "This program checks if you're 21+ to buy alcohol, tobacco, etc.\n\n";
}
int main()
{
    introDisplay();//To call function
    string name;
    int age;

    try { //Will check for any errors while program is running
        cout << "Please enter your name: ";
        //cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline and help for code to register code error
        getline(cin, name);
        checkName(name); //Will check name if name is empty will throw a invalid_argument

        cout << "Please enter your age: ";
        cin >> age;

        if (cin.fail()) { //if age is not a number will throw a logic error
            throw logic_error("Invalid input. Age must be a number");
        }
        checkEligibility(age); //If underage or age is negative will throw a invalid_argument or domain_error 
        cout << "\n Access granted. You may purchase any age restricted items.\n";
    }//Following are for catching any invaild_argument errors, logic_errors, domain_errors or any other errors 
    catch (const invalid_argument& e) {
        cout << "Caught an invalid_argument error\n" << e.what() << endl;
    }
    catch (const domain_error& e) {
        cout << "Caught an domain_error\n" << e.what() << endl;
    }
    catch (const logic_error& e) {
        cout << "Caught an logic_error\n" << e.what() << endl;
    }
    catch (...) {
        cout << "An unknown error occured!\n" << endl;
    }
    cout << "Program ended safely after error handling.";
    return 0;
}
