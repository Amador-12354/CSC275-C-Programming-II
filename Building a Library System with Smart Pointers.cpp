//Amador Leon 7/1/2025
//Code below is a library management system using smart pointers
#include <iostream>
#include<vector>
#include<memory>
#include<string>
using namespace std;

class Book {
public:
    string title;
    string author;
    bool isBorrowed = false; //Will track whether the book is borrowed or not

    //Constructor
    Book(string t, string a) : title(t), author(a) {
        cout << "Book created: " << title << endl;
    }

    //Destructor
    ~Book() {
        cout << "Book was destroyed: " << title << endl;
    }
};

class Library {
public:
    vector<shared_ptr<Book>>books;
    //Will add a new book into the library
    void addBook(const string& title, const string& author) {
        books.push_back(make_shared<Book>(title, author));
    }

    //Displays all books found in the library
    void showBook() {
        cout << "\nLibrary Books:\n";
        if (books.empty()) {
            cout << "There are no books in the library.\n";
            return;
        }
        for (size_t i = 0; i < books.size(); ++i) {
            cout << i + 1 << ". " << books[i]->title << " by " << books[i]->author;
            cout << " | Borrowed: " << (books[i]->isBorrowed ? "Yes" : "No") << "|use_count " << books[i].use_count() << endl;
        }
    }
    //Return shared pointer to a book by index
    shared_ptr<Book> getBook(int index) {
        if (index >= 0 && index < books.size()) {
            return books[index];
        }
        return nullptr;
    }
};

class Member {
public:
    string name;
    vector<weak_ptr<Book>> borrowed;
    
    Member(string n) : name(n) {
        cout << endl;
        cout << "Member created: " << name << endl;
    }

    //Method will check if book is being borrowed or not
    void borrow(shared_ptr<Book>book) {
        if (book->isBorrowed) {
            cout << book->title << " is already borrowed.\n";
            //return;
        }
        book->isBorrowed = true;
        borrowed.push_back(book);
        cout << name << " borrowed: " << book->title <<" by " << book->author << endl;
    }

    //Display all borrowed books
    void showBorrowed() {
        cout << "\n" << name << "'s Borrowed Books:\n";
        if (borrowed.empty()) {
            cout << "No books are being borrowed.\n";
            return;
        }
        for (auto& wbook : borrowed) {
            if (auto book = wbook.lock()) {
                cout << "- " << book->title << "| use_count: " << book.use_count() << "\n";
            }
            else {
                cout << " - Book is no longer available.\n";
            }
        }
    }
};


int main()
{
    //Library is owned by a unique_ptr
    unique_ptr<Library> lib = make_unique < Library>();

    //Add books
    lib->addBook("Never Flinch : A Novel", "Stephen King");
    lib->addBook("Caught Up: Into Darkness Trilogy", "Navessa Allen");

    //show all avaibale books
    lib->showBook();

    //Create members in this case will create 2
    Member alice("Alice");
    Member bob("Bob");

    //Get books from library
    auto book1 = lib->getBook(0);
    auto book2 = lib->getBook(1);

    //Alice will borrow book 1
    if (book1) alice.borrow(book1);

    //Bob tries to borrow book 1 should display that book is being borrowed
    if (book1) bob.borrow(book1);

    //Bob will then borrow book 2
    if (book2) bob.borrow(book2);

    //Show borrowed books
    alice.showBorrowed();
    bob.showBorrowed();

    //Will update library
    lib->showBook();

    //Whenever the program ends all smart pointer will be cleaned up using memory automatically
    cout << "\nProgram ending......\n";
    return 0;
}