#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <memory>
#include <utility>

using namespace std;

// Forward declaration for the main library class
class L;

// Book Class (A)
class A {
private:
    string t, a, i;
    bool s;

public:
    A(string title, string author, string isbn, bool status = false)
        : t(std::move(title)), a(std::move(author)), i(std::move(isbn)), s(status) {}

    // Getters
    string gT() const { return t; }
    string gA() const { return a; }
    string gI() const { return i; }
    bool gS() const { return s; }

    // Setter
    void sS(bool status) { s = status; }

    void d() const {
        cout << "Title: " << t << endl;
        cout << "Author: " << a << endl;
        cout << "ISBN: " << i << endl;
        cout << "Status: " << (s ? "Borrowed" : "Available") << endl;
    }
};

// LibraryUser Class (B)
class B {
private:
    int u;
    string n;
    vector<string> b;

public:
    B(int uid, string name) : u(uid), n(std::move(name)) {}

    // Getters
    int gU() const { return u; }
    string gN() const { return n; }
    const vector<string>& gB() const { return b; }

    // Borrow/Return methods
    void aB(const string& isbn) { b.push_back(isbn); }
    void rB(const string& isbn) {
        for (size_t k = 0; k < b.size(); ++k) {
            if (b[k] == isbn) {
                b.erase(b.begin() + k);
                return;
            }
        }
    }

    void d() const {
        cout << "User ID: " << u << endl;
        cout << "Name: " << n << endl;
    }

    void dB(const vector<shared_ptr<A>>& all_books) const {
        cout << "Borrowed Books for " << n << ":" << endl;
        if (b.empty()) {
            cout << "  - None" << endl;
            return;
        }
        for (const auto& isbn : b) {
            for (const auto& book_ptr : all_books) {
                if (book_ptr->gI() == isbn) {
                    cout << "  - " << book_ptr->gT() << " (ISBN: " << isbn << ")" << endl;
                    break;
                }
            }
        }
    }
};

// Library Class (L)
class L {
private:
    vector<shared_ptr<A>> vA;
    vector<shared_ptr<B>> vB;
    const string fA = "books_final.txt";
    const string fB = "users_final.txt";

public:
    L() {
        lA();
        lB();
    }

    // File Handling
    void sA() const {
        ofstream o(fA);
        if (!o.is_open()) {
            cerr << "Unable to open file: " << fA << endl;
            return;
        }
        for (const auto& a : vA) {
            o << a->gT() << "|" << a->gA() << "|" << a->gI() << "|" << (a->gS() ? "1" : "0") << endl;
        }
    }

    void lA() {
        ifstream i(fA);
        if (!i.is_open()) {
            cout << "No existing books file found. Creating a new one." << endl;
            return;
        }
        string l;
        while (getline(i, l)) {
            string t, a, n, s;
            size_t p = 0;
            size_t p_prev = 0;
            p = l.find('|');
            t = l.substr(p_prev, p - p_prev);
            p_prev = p + 1;
            p = l.find('|', p_prev);
            a = l.substr(p_prev, p - p_prev);
            p_prev = p + 1;
            p = l.find('|', p_prev);
            n = l.substr(p_prev, p - p_prev);
            s = l.substr(p + 1);
            vA.push_back(make_shared<A>(t, a, n, s == "1"));
        }
        cout << "Books loaded from " << fA << endl;
    }

    void sB() const {
        ofstream o(fB);
        if (!o.is_open()) {
            cerr << "Unable to open file: " << fB << endl;
            return;
        }
        for (const auto& b : vB) {
            o << b->gU() << "|" << b->gN();
            for (const auto& i : b->gB()) {
                o << "|" << i;
            }
            o << endl;
        }
    }

    void lB() {
        ifstream i(fB);
        if (!i.is_open()) {
            cout << "No existing users file found. Creating a new one." << endl;
            return;
        }
        string l;
        while (getline(i, l)) {
            size_t p = 0;
            size_t p_prev = 0;
            p = l.find('|');
            int u = stoi(l.substr(p_prev, p - p_prev));
            p_prev = p + 1;
            p = l.find('|', p_prev);
            string n = l.substr(p_prev, p - p_prev);
            auto nB = make_shared<B>(u, n);
            p_prev = p + 1;
            while (p_prev < l.length()) {
                p = l.find('|', p_prev);
                if (p == string::npos) {
                    nB->aB(l.substr(p_prev));
                    break;
                }
                string b = l.substr(p_prev, p - p_prev);
                nB->aB(b);
                p_prev = p + 1;
            }
            vB.push_back(nB);
        }
        cout << "Users loaded from " << fB << endl;
    }

    // Helper functions
    shared_ptr<A> fA_i(const string& i) const {
        for (const auto& a : vA) {
            if (a->gI() == i) {
                return a;
            }
        }
        return nullptr;
    }

    shared_ptr<B> fB_u(int u) const {
        for (const auto& b : vB) {
            if (b->gU() == u) {
                return b;
            }
        }
        return nullptr;
    }

    // Book Management
    void aA(const string& t, const string& a, const string& i) {
        if (fA_i(i)) {
            cout << "Error: A book with this ISBN already exists." << endl;
            return;
        }
        vA.push_back(make_shared<A>(t, a, i));
        sA();
        cout << "Book added successfully." << endl;
    }

    void rA(const string& i) {
        for (auto it = vA.begin(); it != vA.end(); ++it) {
            if ((*it)->gI() == i) {
                if (!(*it)->gS()) {
                    cout << "Error: Cannot remove a borrowed book." << endl;
                    return;
                }
                vA.erase(it);
                sA();
                cout << "Book removed successfully." << endl;
                return;
            }
        }
        cout << "Error: Book not found." << endl;
    }

    void dA() const {
        cout << "\n--------------- All Books --------------" << endl;
        if (vA.empty()) {
            cout << "No books in the library." << endl;
            return;
        }
        for (const auto& a : vA) {
            a->d();
            cout << "------------------------------------" << endl;
        }
    }

    // User Management
    void rB(int u, const string& n) {
        if (fB_u(u)) {
            cout << "Error: A user with this ID already exists." << endl;
            return;
        }
        vB.push_back(make_shared<B>(u, n));
        sB();
        cout << "User registered successfully." << endl;
    }

    void rU(int u) {
        for (auto it = vB.begin(); it != vB.end(); ++it) {
            if ((*it)->gU() == u) {
                if (!(*it)->gB().empty()) {
                    cout << "Error: Cannot remove a user with borrowed books." << endl;
                    return;
                }
                vB.erase(it);
                sB();
                cout << "User removed successfully." << endl;
                return;
            }
        }
        cout << "Error: User not found." << endl;
    }

    void dU() const {
        cout << "\n---------- All Users ----------" << endl;
        if (vB.empty()) {
            cout << "No users registered." << endl;
            return;
        }
        for (const auto& b : vB) {
            b->d();
            b->dB(vA);
            cout << "--------------------" << endl;
        }
    }

    // Borrowing and Returning
    void bA(int u, const string& i) {
        auto b = fB_u(u);
        auto a = fA_i(i);

        if (!b) {
            cout << "Error: User not found." << endl;
            return;
        }
        if (!a) {
            cout << "Error: Book not found." << endl;
            return;
        }
        if (a->gS()) {
            cout << "Error: Book is already borrowed." << endl;
            return;
        }

        b->aB(i);
        a->sS(true);
        sB();
        sA();
        cout << "Book borrowed successfully." << endl;
    }

    void rA(int u, const string& i) {
        auto b = fB_u(u);
        auto a = fA_i(i);

        if (!b) {
            cout << "Error: User not found." << endl;
            return;
        }
        if (!a) {
            cout << "Error: Book not found." << endl;
            return;
        }

        bool c = false;
        for (const auto& bi : b->gB()) {
            if (bi == i) {
                c = true;
                break;
            }
        }
        if (!c) {
            cout << "Error: This user has not borrowed this book." << endl;
            return;
        }

        b->rB(i);
        a->sS(false);
        sB();
        sA();
        cout << "Book returned successfully." << endl;
    }

    // Display Menus
    void dM() const {
        cout << "\n-----------------------------------" << endl;
        cout << " >>>>>>>>>>>  MAIN MENU  <<<<<<<<<";
	    cout << "\n-----------------------------------" << endl;
        cout << "1. Book Management" << endl;
        cout << "2. User Management" << endl;
        cout << "3. Borrow/Return Books" << endl;
        cout << "4. Exit" << endl;
        cout << "<<-------------------------------->>" << endl;
        cout << "Enter your choice: ";
    }

    void dBM() const {
        cout << "\n---------->> Book Management <<----------" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Remove Book" << endl;
        cout << "3. Display All Books" << endl;
        cout << "4. Back to Main Menu" << endl;
        cout << "<<-------------------------------->>" << endl;
        cout << "Enter your choice: ";
    }

    void dUM() const {
        cout << "\n---------->> User Management <<----------" << endl;
        cout << "1. Register User" << endl;
        cout << "2. Remove User" << endl;
        cout << "3. Display All Users" << endl;
        cout << "4. Back to Main Menu" << endl;
        cout << "<<-------------------------------->>" << endl;
        cout << "Enter your choice: ";
    }

    void dBRM() const {
        cout << "\n---------->> Borrow/Return <<----------" << endl;
        cout << "1. Borrow a Book" << endl;
        cout << "2. Return a Book" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "<<------------------------------>>" << endl;
        cout << "Enter your choice: ";
    }
};

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    L l;
    int c;
    string t, a, i, n;
    int u;

    while (true) {
        l.dM();
        cin >> c;
        clearInputBuffer();

        switch (c) {
            case 1: {
                int bc;
                while (true) {
                    l.dBM();
                    cin >> bc;
                    clearInputBuffer();
                    if (bc == 4) break;

                    switch (bc) {
                        case 1:
                            cout << "Enter book title: ";
                            getline(cin, t);
                            cout << "Enter author: ";
                            getline(cin, a);
                            cout << "Enter ISBN: ";
                            getline(cin, i);
                            l.aA(t, a, i);
                            break;
                        case 2:
                            cout << "Enter ISBN of book to remove: ";
                            getline(cin, i);
                            l.rA(i);
                            break;
                        case 3:
                            l.dA();
                            break;
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                    }
                }
                break;
            }
            case 2: {
                int uc;
                while (true) {
                    l.dUM();
                    cin >> uc;
                    clearInputBuffer();
                    if (uc == 4) break;

                    switch (uc) {
                        case 1:
                            cout << "Enter user name: ";
                            getline(cin, n);
                            cout << "Enter user ID: ";
                            cin >> u;
                            clearInputBuffer();
                            l.rB(u, n);
                            break;
                        case 2:
                            cout << "Enter user ID to remove: ";
                            cin >> u;
                            clearInputBuffer();
                            l.rU(u);
                            break;
                        case 3:
                            l.dU();
                            break;
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                    }
                }
                break;
            }
            case 3: {
                int brc;
                while (true) {
                    l.dBRM();
                    cin >> brc;
                    clearInputBuffer();
                    if (brc == 3) break;

                    switch (brc) {
                        case 1:
                            cout << "Enter user ID: ";
                            cin >> u;
                            clearInputBuffer();
                            cout << "Enter book ISBN to borrow: ";
                            getline(cin, i);
                            l.bA(u, i);
                            break;
                        case 2:
                            cout << "Enter user ID: ";
                            cin >> u;
                            clearInputBuffer();
                            cout << "Enter book ISBN to return: ";
                            getline(cin, i);
                            l.rA(u, i);
                            break;
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                    }
                }
                break;
            }
            case 4:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}