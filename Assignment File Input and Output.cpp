// Assignment: File I/O
// //Amador Leon 6/9/2025
// Journal App code - Allows user to write daily logs, saves logs and reads from a file
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//This function will display an intro about app
void showInstructions() {
	cout << "Welcome to your Daily Journal App\n";
	cout << "Here you can write your thoughts for the day\n";
    cout << "It will be saved and displayed on the screen" << endl << endl;
}
//This function will allow user to write entry and be added to "journal.txt"
void writeEntry() {
    ofstream outFile("journal.txt", ios::app); // Will do append
    string entry;
    cin.ignore(); // Will clear newline
    cout << "Enter your journal entry: ";
    getline(cin, entry);
    cout << "Saving...\n\n";
    cout << entry << endl; // Displays on screen
    if (outFile.is_open()) {
        outFile << entry << endl; // Saves to file
        outFile.close();
    }
}
//Function will read "journal.txt" file
void readEntries() {
    ifstream inFile("journal.txt");
    string line;
    cout << "\n--- Past Entries ---\n";
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();
}
int main()
{
    showInstructions(); //Will call display of instructions
    int choice;
    cout << "1. Write new entry\n2. Read past entries\nChoose: ";
    cin >> choice; //Will allow user to pick which option they want to do
    if (choice == 1) {
        writeEntry();
    }
    else if (choice == 2) {
        readEntries();
    }
    else {
        cout << "Invalid choice.\n";
    }
    return 0;
}