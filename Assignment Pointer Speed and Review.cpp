//Assignment: Pointer Speed and Review
//Amador Leon 6/16/2025
//Following code will run a book manager that will store a book's infromation
//add books, display all the books, and delete books 
#include <iostream>
#include<string>
using namespace std;

//Will define the max amount of book it can store
const int maxSize = 100;

//Following is the book structure of how book info will be stored
struct Book {
    int id;
    string title;
    string author;
};

//This function will add books by using pointers to pass through
//an array and count by reference
void addBook(Book* books, int* count) {
    cout << "Please enter Book ID: ";
    cin >> books[*count].id;
    cout << "Enter the book's title: ";
    cin.ignore();
    getline(cin, books[*count].title);
    cout << "Enter the book's author: ";
    getline(cin, books[*count].author);
    (*count)++;
    cout << "THe book was successfully added!\n";
}

//This function will display all the books
void displayBooks(Book* books, int* count) {
    cout << "\n--- Book List ---\n";
    for (int i = 0; i < *count; i++) {
        cout << "ID: " << books[i].id << ", Title: " << books[i].title << ", Author: " << books[i].author << endl;
    }
    cout << "-----------------\n";
}

//This function will update the book based on ID
void updateBook(Book* books, int* count, int* id) {
    for (int i = 0; i < *count; i++) {
        if (books[i].id == *id) {
            cout << "Enter the new title: ";
            cin.ignore();
            getline(cin, books[i].title);
            cout << "Enter the new author: ";
            getline(cin, books[i].author);
            cout << "The book was successfully updated!\n";
        }
    }
    cout << "The book was not found!|n";
}

//This function will delete the book based on ID
void deleteBook(Book* books, int* count, int* id) {
    for (int i = 0; i < *count; i++) {
        if (books[i].id == *id) {
            for (int j = i; j < *count - 1; j++) {
                books[j] = books[j + 1];
            }
            (*count)--;
            cout << "THe book was removed successfully!\n";
            return;
        }
    }
    cout << "Book was not found!\n";
}

//This lass function searches for books based on ID
void searchBook(Book* books, int* count, int* id) {
    for (int i = 0; i < *count; i++) {
        if (books[i].id == *id) {
            cout << "Book found:\n";
        cout << "ID: " << books[i].id << ",Title: " << books[i].title << ", Author: " << books[i].author << endl;
        return;
        }
    }
    cout << "Book was not found!\n";
}
int main()
{
    Book books[maxSize];
    int count = 0;
    int choice;

    cout << "Welcome to Book Manager!" << endl;

    do {
        cout << "\n1. Add Book\n2. Display All\n3. Update Book\n4. Delete Book\n5. Search Book\n6. Exit\n";
        cout << "Choose an option: "; cin >> choice;

        int id;
        int* idPtr = &id; // pointer to pass into functions

        Book* booksPtr = books; // pointer to array
        int* countPtr = &count; // pointer to count

        if (choice == 1) {
            addBook(booksPtr, countPtr);
        }
        else if (choice == 2) {
            displayBooks(booksPtr, countPtr);
        }
        else if (choice == 3) {
            cout << "Enter Book ID to Update: "; cin >> *idPtr;
            updateBook(booksPtr, countPtr, idPtr);
        }
        else if (choice == 4) {
            cout << "Enter Book ID to Delete: "; cin >> *idPtr;
            deleteBook(booksPtr, countPtr, idPtr);
        }
        else if (choice == 5) {
            cout << "Enter Book ID to Search: "; cin >> *idPtr;
            searchBook(booksPtr, countPtr, idPtr);
        }
        else if (choice == 6) {
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}