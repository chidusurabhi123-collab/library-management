#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool isIssued = false;
    string issuedTo = "";
};

struct Member {
    int id;
    string name;
};

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

class Library {
private:
    vector<Book> books;
    vector<Member> members;

    Book* findBook(int id) {
        for (auto &b : books) {
            if (b.id == id) return &b;
        }
        return nullptr;
    }

    Member* findMember(int id) {
        for (auto &m : members) {
            if (m.id == id) return &m;
        }
        return nullptr;
    }

public:
    void addBook() {
        Book b;
        cout << "\nEnter Book ID: ";
        cin >> b.id;
        if (findBook(b.id) != nullptr) {
            cout << "Book ID already exists!\n";
            return;
        }
        cin.ignore();
        cout << "Enter Book Title: ";
        getline(cin, b.title);
        cout << "Enter Author: ";
        getline(cin, b.author);
        books.push_back(b);
        cout << "Book added successfully!\n";
    }

    void addMember() {
        Member m;
        cout << "\nEnter Member ID: ";
        cin >> m.id;
        if (findMember(m.id) != nullptr) {
            cout << "Member ID already exists!\n";
            return;
        }
        cin.ignore();
        cout << "Enter Member Name: ";
        getline(cin, m.name);
        members.push_back(m);
        cout << "Member added successfully!\n";
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "\nNo books in library.\n";
            return;
        }
        cout << "\n--- All Books ---\n";
        for (auto &b : books) {
            cout << "ID: " << b.id
                 << " | Title: " << b.title
                 << " | Author: " << b.author
                 << " | Status: ";
            if (b.isIssued) cout << "Issued to " << b.issuedTo << "\n";
            else cout << "Available\n";
        }
    }

    void displayMembers() {
        if (members.empty()) {
            cout << "\nNo members found.\n";
            return;
        }
        cout << "\n--- All Members ---\n";
        for (auto &m : members) {
            cout << "ID: " << m.id << " | Name: " << m.name << "\n";
        }
    }

    void searchBook() {
        if (books.empty()) {
            cout << "\nNo books to search.\n";
            return;
        }
        int choice;
        cout << "\nSearch by:\n1. Title\n2. Author\nEnter choice: ";
        cin >> choice;
        cin.ignore();
        cout << "Enter keyword: ";
        string keyword;
        getline(cin, keyword);
        keyword = toLower(keyword);

        bool found = false;
        cout << "\n--- Search Results ---\n";
        for (auto &b : books) {
            string target = (choice == 1) ? toLower(b.title) : toLower(b.author);
            if (target.find(keyword) != string::npos) {
                cout << "ID: " << b.id << " | Title: " << b.title
                     << " | Author: " << b.author
                     << " | Status: " << (b.isIssued ? "Issued" : "Available") << "\n";
                found = true;
            }
        }
        if (!found) cout << "No matching book found.\n";
    }

    void issueBook() {
        int bookId, memberId;
        cout << "\nEnter Book ID to issue: ";
        cin >> bookId;
        cout << "Enter Member ID: ";
        cin >> memberId;

        Book* b = findBook(bookId);
        Member* m = findMember(memberId);

        if (b == nullptr) { cout << "Book not found!\n"; return; }
        if (m == nullptr) { cout << "Member not found!\n"; return; }
        if (b->isIssued) { cout << "Book already issued to " << b->issuedTo << "\n"; return; }

        b->isIssued = true;
        b->issuedTo = m->name;
        cout << "Book '" << b->title << "' issued to " << m->name << "\n";
    }

    void returnBook() {
        int bookId;
        cout << "\nEnter Book ID to return: ";
        cin >> bookId;
        Book* b = findBook(bookId);
        if (b == nullptr) { cout << "Book not found!\n"; return; }
        if (!b->isIssued) { cout << "Book is not issued.\n"; return; }

        b->isIssued = false;
        b->issuedTo = "";
        cout << "Book returned successfully!\n";
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Display All Books\n";
        cout << "4. Display All Members\n";
        cout << "5. Search Book by Title / Author\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.addMember(); break;
            case 3: lib.displayBooks(); break;
            case 4: lib.displayMembers(); break;
            case 5: lib.searchBook(); break;
            case 6: lib.issueBook(); break;
            case 7: lib.returnBook(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
