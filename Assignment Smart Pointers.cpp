// Assignment Smart Pointers.cpp : This file contains the 'main' function. Program execution begins and ends there.
//7/10/2025
//Code is a simple to-do list that uses unique_ptr, shared_ptr, and weak_ptr
#include <iostream>
#include <memory>
#include <vector>
#include <string>
using namespace std;

//Function will represent a single task
class Task {
private:
    string description;
public:
    Task(const string& desc) :description(desc) {
        cout << "Task has been created: " << description << endl;
    }

    ~Task() {
        cout << "Task destroyed: " << description << endl;
    }

    void show() const {
        cout << "- " << description << endl;
    }
};

void displayIntro() {
    cout << "Welcome to the VERY Simple To-DO List Manager" << endl;
    cout << "You can add tasks and see them all displayed. " << endl;
    cout << "All tasks are managed with smart pointers to ensure automatic cleanup" << endl;
}

int main()
{
    displayIntro();

    //Vector holds unique_ptrs managing tasks
    vector<unique_ptr<Task>> tasks;

    while (true) {
        cout << "\nOptions:\n";
        cout << "1. Add a new task\n";
        cout << "2. Show all tasks\n";
        cout << "3. Exit program\n";

        int choice; //Will allow user to pick an option
        cin >> choice;
        cin.ignore(); //Clears newline from input buffer

        if (choice == 1) {
            cout << "Enter task description: ";
            string desc;
            getline(cin, desc);

            //Creates a new task and adds to vector using unique_ptr
            tasks.push_back(make_unique<Task>(desc));
            cout << "Task has been added successfully!" << endl;
        }
        else if (choice == 2) {
            if (tasks.empty()) {
                cout << "No tasks are available. Try adding some!" << endl;
            }
            else {
                cout << "Your tasks: " << endl;
                for (const auto& taskPtr : tasks) {
                    taskPtr->show();
                }
            }
        }
        else if (choice == 3) {
            cout << "Exiting program..." << endl;
            cout << "All tasks will be automatically cleared now" << endl;
            break;
        }
        else {
            cout << "Invalid option. Please enter 1, 2, or 3" << endl;
        }
    }
    //Once main exits, tasks will be destroyed along with the unique_ptr be automatically deleted
    //which will be seen in the console from the Task destrcutor messages
    cout << "Adios" << endl;
    return 0;
}

