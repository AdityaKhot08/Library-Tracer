#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Book {
private:
    string name;
    string author;
    bool isBorrowed;

public:

    Book(string name, string author) {
        this->name = name;
        this->author = author;
        this->isBorrowed = false;
    }

    
    string getBookName() {
        return name;
    }

    string getAuthorName() {
        return author;
    }

    bool isBorrowedStatus() {
        return isBorrowed;
    }

    void setBookStatus(bool status) {
        this->isBorrowed = status;
    }
};

class Library {
private:
    vector<Book> books;

public:
    
    Library() {} 

    void addBook() {
        string name, author;
        cin.ignore(); 
        cout << "Enter book name: ";
        getline(cin, name);
        
        cout << "Enter author name: ";
        getline(cin, author);

        
        Book newBook(name, author);
        
        books.push_back(newBook);
        
        cout << "✅ Book added successfully!\n";
    }

    void returnBook(int index) {
        
        if (index <= 0 || index > books.size()) {
            cout << "⚠ Invalid book index!\n";
            return;
        }

        
        if (!books[index - 1].isBorrowedStatus()) {
            cout << "⚠ This book was not borrowed.\n";
        } else {
            books[index - 1].setBookStatus(false);
            cout << "✅ Book returned successfully!\n";
        }
    }

    void borrowBook(int index) {
        
        if (index <= 0 || index > books.size()) {
            cout << "⚠ Invalid book index!\n";
            return;
        }

        
        if (books[index - 1].isBorrowedStatus()) {
            cout << "⚠ Book already borrowed!\n";
        } else {
            books[index - 1].setBookStatus(true);
            cout << "✅ Book borrowed successfully!\n";
        }
    }

    void displayAllBooks() {
        if (books.empty()) {
            cout << "📚 No books available in the library.\n";
            return;
        }
        cout << "\n--- All Books ---\n";
        for (int i = 0; i < books.size(); ++i) {
            cout << (i + 1) << ". " << books[i].getBookName()
                 << " by " << books[i].getAuthorName();
            if (books[i].isBorrowedStatus()) {
                cout << " (Borrowed)";
            }
            cout << endl;
        }
    }

    void displayBorrowedBooks() {
        bool found = false;
        cout << "\n--- Borrowed Books ---\n";
        for (int i = 0; i < books.size(); ++i) {
            if (books[i].isBorrowedStatus()) {
                if (!found) found = true;
                cout << (i + 1) << ". " << books[i].getBookName()
                     << " by " << books[i].getAuthorName() << endl;
            }
        }
        if (!found) {
            cout << "📕 No books are currently borrowed.\n";
        }
    }
};


int main() {
    Library lb;
    int choice = 0;

    while (choice != 6) {
        cout << "\n===== 📖 Library Menu =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Borrow Book" << endl;
        cout << "3. Return Book" << endl;
        cout << "4. Display All Books" << endl;
        cout << "5. Display Borrowed Books" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        
        if (cin.fail()) {
            cout << "❌ Invalid input. Please enter a number.\n";
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            continue; 
        }

        int bookIndex;

        switch (choice) {
            case 1:
                lb.addBook();
                break;
            case 2:
                lb.displayAllBooks();
                cout << "Enter book index to borrow: ";
                cin >> bookIndex;
                lb.borrowBook(bookIndex);
                break;
            case 3:
                lb.displayBorrowedBooks();
                cout << "Enter book index to return: ";
                cin >> bookIndex;
                lb.returnBook(bookIndex);
                break;
            case 4:
                lb.displayAllBooks();
                break;
            case 5:
                lb.displayBorrowedBooks();
                break;
            case 6:
                cout << "👋 Exiting..." << endl;
                break;
            default:
                cout << "❌ Wrong input, please try again." << endl;
        }
    }

    return 0;
}