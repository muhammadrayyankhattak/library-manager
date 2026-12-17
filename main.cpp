
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool available;
};

vector<Book> books;

void searchBook() {
    int searchId;

    cout << "\nEnter Book ID to search: ";

        if (!(cin >> searchId)) {
        cout << "Invalid Book ID. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
        if (searchId <= 0) {
        cout << "Book ID must be a positive number.\n";
        return;
        }
    for (const Book& book : books) {
        if (book.id == searchId) {
            cout << "\nBook Found!\n";
            cout << "Book ID: " << book.id << "\n";
            cout << "Title: " << book.title << "\n";
            cout << "Author: " << book.author << "\n";
            cout << "Status: "
                 << (book.available ? "Available" : "Issued") << "\n";
            return;
        }
    }

    cout << "\nBook not found!\n";
}


void addBook() {
    Book book;

    cout << "\nEnter Book ID: ";
    cin >> book.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (book.id <= 0) {
    cout << "Book ID must be positive.\n";
    return;
}

for (const Book& existing : books) {
    if (existing.id == book.id) {
        cout << "A book with this ID already exists.\n";
        return;
    }
}

    cout << "Enter Book Title: ";
    getline(cin, book.title);

    cout << "Enter Author Name: ";
    getline(cin, book.author);

    book.available = true;

    books.push_back(book);

    cout << "\nBook added successfully!\n";
}

void issueReturnBook() {
    int id;
    int action;

    cout << "\nEnter Book ID: ";
    if (!(cin >> id)) {
        cout << "Invalid Book ID. Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (id <= 0) {
        cout << "Book ID must be positive.\n";
        return;
    }

    for (Book& book : books) {
        if (book.id == id) {
            cout << "\n1. Issue Book\n";
            cout << "2. Return Book\n";
            cout << "Choose action: ";

            if (!(cin >> action)) {
                cout << "Invalid action.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            if (action == 1) {
                if (!book.available) {
                    cout << "Book is already issued.\n";
                } else {
                    book.available = false;
                    cout << "Book issued successfully!\n";
                }
            } else if (action == 2) {
                if (book.available) {
                    cout << "Book is already available.\n";
                } else {
                    book.available = true;
                    cout << "Book returned successfully!\n";
                }
            } else {
                cout << "Invalid action.\n";
            }

            return;
        }
    }

    cout << "Book not found!\n";
}


void displayBooks() {
    cout << "\n===== Library Books =====\n";

    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }

    for (const Book& book : books) {
        cout << "\nBook ID: " << book.id;
        cout << "\nTitle: " << book.title;
        cout << "\nAuthor: " << book.author;
        cout << "\nStatus: "
             << (book.available ? "Available" : "Issued");
        cout << "\n-------------------------\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGER =====\n";
        cout << "1. Add a Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search a Book by ID\n";
        cout << "0. Exit\n";
        
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;
            case 3:
                searchBook();
                break;

            case 4:
                issueReturnBook();
                break;
            case 0:
                cout << "Thank you for using Library Manager!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
