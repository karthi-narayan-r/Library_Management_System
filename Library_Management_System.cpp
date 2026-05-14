#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Book {
private:
    int bookId;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook() {
        cout << "Enter Book ID: ";
        cin >> bookId;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        issued = false;
    }

    void displayBook() {
        cout << "\nBook ID : " << bookId;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;

        if (issued)
            cout << "\nStatus  : Issued";
        else
            cout << "\nStatus  : Available";

        cout << "\n-------------------------\n";
    }

    int getBookId() {
        return bookId;
    }

    char* getTitle() {
        return title;
    }

    char* getAuthor() {
        return author;
    }

    bool isIssued() {
        return issued;
    }

    void issueBook() {
        if (!issued) {
            issued = true;
            cout << "Book Issued Successfully!\n";
        } else {
            cout << "Book already issued!\n";
        }
    }

    void returnBook() {
        if (issued) {
            issued = false;
            cout << "Book Returned Successfully!\n";
        } else {
            cout << "Book was not issued!\n";
        }
    }
};

void addBookRecord() {
    Book b;

    ofstream file("library.dat", ios::binary | ios::app);

    b.addBook();

    file.write(reinterpret_cast<char*>(&b), sizeof(Book));

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayAllBooks() {
    Book b;

    ifstream file("library.dat", ios::binary);

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {
        b.displayBook();
    }

    file.close();
}

void searchByTitle() {
    char searchTitle[50];
    bool found = false;

    Book b;

    cin.ignore();

    cout << "Enter Title to Search: ";
    cin.getline(searchTitle, 50);

    ifstream file("library.dat", ios::binary);

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {

        if (strcmp(b.getTitle(), searchTitle) == 0) {
            b.displayBook();
            found = true;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

void searchByAuthor() {
    char searchAuthor[50];
    bool found = false;

    Book b;

    cin.ignore();

    cout << "Enter Author Name to Search: ";
    cin.getline(searchAuthor, 50);

    ifstream file("library.dat", ios::binary);

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {

        if (strcmp(b.getAuthor(), searchAuthor) == 0) {
            b.displayBook();
            found = true;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

void issueBookRecord() {
    int id;
    bool found = false;

    Book b;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {

        if (b.getBookId() == id) {

            b.issueBook();

            int pos = -1 * sizeof(Book);

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&b), sizeof(Book));

            found = true;

            break;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

void returnBookRecord() {
    int id;
    bool found = false;

    Book b;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to Return: ";
    cin >> id;

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {

        if (b.getBookId() == id) {

            b.returnBook();

            int pos = -1 * sizeof(Book);

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&b), sizeof(Book));

            found = true;

            break;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

int main() {

    int choice;

    do {

        cout << "\n====== LIBRARY MANAGEMENT SYSTEM ======\n";

        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search by Title\n";
        cout << "4. Search by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addBookRecord();
            break;

        case 2:
            displayAllBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBookRecord();
            break;

        case 6:
            returnBookRecord();
            break;

        case 7:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
