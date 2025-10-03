// library.cpp
// Compile: g++ -std=c++17 library.cpp -o library
// Run: ./library

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <optional>
#include <unordered_map>
#include <iomanip>
#include <limits>

using std::string;
using std::vector;
using std::cout;
using std::cin;
using std::endl;
using std::optional;
using std::nullopt;

// -------------------- Book --------------------
class Book {
private:
    int id;
    string title;
    string author;
    string category;
    bool borrowed;

public:
    Book(int id_, const string& title_, const string& author_, const string& category_)
        : id(id_), title(title_), author(author_), category(category_), borrowed(false) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getCategory() const { return category; }
    bool isBorrowed() const { return borrowed; }

    void setBorrowed(bool b) { borrowed = b; }

    void printShort() const {
        cout << "[" << id << "] "
             << std::left << std::setw(25) << title.substr(0,24)
             << " by " << std::setw(15) << author.substr(0,14)
             << " | " << std::setw(10) << category.substr(0,9)
             << " | " << (borrowed ? "Borrowed" : "Available") << "\n";
    }

    void printFull() const {
        cout << "Book ID: " << id << "\nTitle: " << title << "\nAuthor: " << author
             << "\nCategory: " << category << "\nStatus: " << (borrowed ? "Borrowed" : "Available") << "\n";
    }
};

// -------------------- User --------------------
class User {
private:
    int id;
    string name;
    vector<int> borrowedBookIds; // store book IDs

public:
    User(int id_, const string& name_) : id(id_), name(name_) {}

    int getId() const { return id; }
    string getName() const { return name; }

    const vector<int>& getBorrowedBooks() const { return borrowedBookIds; }

    void borrowBook(int bookId) {
        borrowedBookIds.push_back(bookId);
    }

    bool returnBook(int bookId) {
        auto it = std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId);
        if (it == borrowedBookIds.end()) return false;
        borrowedBookIds.erase(it);
        return true;
    }

    void print() const {
        cout << "User ID: " << id << ", Name: " << name << ", Borrowed books: ";
        if (borrowedBookIds.empty()) cout << "None";
        else {
            for (size_t i=0;i<borrowedBookIds.size();++i) {
                if (i) cout << ", ";
                cout << borrowedBookIds[i];
            }
        }
        cout << "\n";
    }
};

// -------------------- Library --------------------
class Library {
private:
    vector<Book> books;
    vector<User> users;
    int nextBookId = 1;
    int nextUserId = 1;

    optional<Book*> findBookPtrById(int id) {
        for (auto &b : books) if (b.getId() == id) return &b;
        return nullopt;
    }

    optional<User*> findUserPtrById(int id) {
        for (auto &u : users) if (u.getId() == id) return &u;
        return nullopt;
    }

public:
    // Book management
    int addBook(const string& title, const string& author, const string& category) {
        Book b(nextBookId, title, author, category);
        books.push_back(b);
        return nextBookId++;
    }

    bool removeBook(int id) {
        auto it = std::remove_if(books.begin(), books.end(), [&](const Book& b){ return b.getId() == id; });
        if (it == books.end()) return false;
        // If removing a borrowed book, better to disallow or ensure users updated. We'll disallow.
        // So check before removing:
        for (const auto& b : books) {
            if (b.getId() == id) {
                if (b.isBorrowed()) return false;
            }
        }
        books.erase(it, books.end());
        return true;
    }

    vector<Book> searchByTitle(const string& term) const {
        vector<Book> res;
        for (const auto &b : books) {
            string t = b.getTitle();
            auto pos = t.find(term);
            if (pos != string::npos || term.empty()) res.push_back(b);
        }
        return res;
    }

    vector<Book> searchByAuthor(const string& term) const {
        vector<Book> res;
        for (const auto &b : books) {
            string a = b.getAuthor();
            if (a.find(term) != string::npos || term.empty()) res.push_back(b);
        }
        return res;
    }

    vector<Book> searchByCategory(const string& term) const {
        vector<Book> res;
        for (const auto &b : books) {
            string c = b.getCategory();
            if (c.find(term) != string::npos || term.empty()) res.push_back(b);
        }
        return res;
    }

    void listAllBooksShort() const {
        if (books.empty()) { cout << "No books in library.\n"; return; }
        cout << "Books in library:\n";
        for (const auto &b : books) b.printShort();
    }

    optional<Book> getBookCopyById(int id) const {
        for (const auto &b : books) if (b.getId() == id) return b;
        return nullopt;
    }

    // User management
    int addUser(const string& name) {
        User u(nextUserId, name);
        users.push_back(u);
        return nextUserId++;
    }

    optional<User> getUserCopyById(int id) const {
        for (const auto &u : users) if (u.getId() == id) return u;
        return nullopt;
    }

    void listUsers() const {
        if (users.empty()) { cout << "No users.\n"; return; }
        cout << "Users:\n";
        for (const auto &u : users) u.print();
    }

    // Borrow / Return
    bool borrowBook(int userId, int bookId, string& error) {
        auto ub = findUserPtrById(userId);
        if (!ub) { error = "User not found."; return false; }
        auto bb = findBookPtrById(bookId);
        if (!bb) { error = "Book not found."; return false; }
        Book* book = *bb;
        User* user = *ub;
        if (book->isBorrowed()) { error = "Book already borrowed."; return false; }
        // Optional business rule: limit borrow count per user
        if (user->getBorrowedBooks().size() >= 5) { error = "User has reached borrow limit (5)."; return false; }

        book->setBorrowed(true);
        user->borrowBook(bookId);
        return true;
    }

    bool returnBook(int userId, int bookId, string& error) {
        auto ub = findUserPtrById(userId);
        if (!ub) { error = "User not found."; return false; }
        auto bb = findBookPtrById(bookId);
        if (!bb) { error = "Book not found."; return false; }
        Book* book = *bb;
        User* user = *ub;
        if (!book->isBorrowed()) { error = "Book is not marked as borrowed."; return false; }
        bool had = user->returnBook(bookId);
        if (!had) { error = "This user did not borrow the specified book."; return false; }
        book->setBorrowed(false);
        return true;
    }

    // Helper to seed some data (for tests/demo)
    void seedDemoData() {
        addBook("King Coder", "Al-Amin Salim ", "Software");
        addBook("C++ Programming", "Leila Salim", "Programming");
        addBook("Modern C++", "Mohammed Salim", "Programming");
        addUser("Al-Amin");
        addUser("Leila");
        addUser("Mohammed");
    }
};

// -------------------- Test Suite --------------------
void runTests() {
    cout << "=== Running automated tests ===\n";
    Library lib;
    lib.seedDemoData();

    // Test1: search positive
    auto res = lib.searchByAuthor("Gitau");
    cout << "Test1 - searchByAuthor('Gitau') found " << res.size() << " (expected 1)\n";

    // Test2: borrow success
    string err;
    bool ok = lib.borrowBook(1, 3, err);  
    cout << "Test2 - borrowBook(user=1,book=3): " << (ok ? "OK" : ("FAIL: " + err)) << "\n";

    
    ok = lib.borrowBook(2, 3, err); 
    cout << "Test3 - borrowBook(user=2,book=3) should fail: " << (ok ? "Unexpected OK" : ("Expected fail: " + err)) << "\n";

    // Test4: return by wrong user negative
    ok = lib.returnBook(2, 3, err);
    cout << "Test4 - returnBook(user=2,book=3) should fail: " << (ok ? "Unexpected OK" : ("Expected fail: " + err)) << "\n";

    // Test5: correct return positive
    ok = lib.returnBook(1, 3, err);
    cout << "Test5 - returnBook(user=1,book=3): " << (ok ? "OK" : ("FAIL: " + err)) << "\n";

    // Test6: borrow limit
    // Make user 1 borrow 5 books (we need to add more books)
    for (int i=0;i<5;i++) lib.addBook("Extra"+std::to_string(i), "AuthorX", "Extra");
    for (int i=6;i<=10;i++) { // book ids 6..10
        ok = lib.borrowBook(1, i, err);
        cout << "Borrow attempt book " << i << ": " << (ok ? "OK" : ("FAIL: " + err)) << "\n";
    }
    // One more should fail
    lib.addBook("Another", "A", "X"); // id 11
    ok = lib.borrowBook(1, 11, err);
    cout << "Test6 - borrow beyond limit (should fail): " << (ok ? "Unexpected OK" : ("Expected fail: " + err)) << "\n";

    cout << "=== Tests finished ===\n\n";
}

// -------------------- Interactive Menu --------------------
void printMainMenu() {
    cout << "\n=== Library Menu ===\n"
         << "1. List all books\n"
         << "2. Search books by title\n"
         << "3. Search books by author\n"
         << "4. Search books by category\n"
         << "5. Add book\n"
         << "6. Add user\n"
         << "7. List users\n"
         << "8. Borrow book\n"
         << "9. Return book\n"
         << "10. Run automated tests\n"
         << "0. Exit\n"
         << "Choose option: ";
}

int main() {
    Library lib;
    lib.seedDemoData();

    // small note
    cout << "Online Library Management (simple demo). Seeded demo data with a few books and users.\n";
    while (true) {
        printMainMenu();
        int opt;
        if (!(cin >> opt)) {
            cin.clear();
            string skip; std::getline(cin, skip);
            cout << "Invalid input. Try again.\n";
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (opt == 0) {
            cout << "Goodbye!\n";
            break;
        }
        else if (opt == 1) {
            lib.listAllBooksShort();
        }
        else if (opt == 2) {
            cout << "Enter title term: ";
            string term; std::getline(cin, term);
            auto res = lib.searchByTitle(term);
            cout << "Found " << res.size() << " results:\n";
            for (const auto &b : res) b.printShort();
        }
        else if (opt == 3) {
            cout << "Enter author term: ";
            string term; std::getline(cin, term);
            auto res = lib.searchByAuthor(term);
            cout << "Found " << res.size() << " results:\n";
            for (const auto &b : res) b.printShort();
        }
        else if (opt == 4) {
            cout << "Enter category term: ";
            string term; std::getline(cin, term);
            auto res = lib.searchByCategory(term);
            cout << "Found " << res.size() << " results:\n";
            for (const auto &b : res) b.printShort();
        }
        else if (opt == 5) {
            cout << "Enter title: "; string title; std::getline(cin, title);
            cout << "Enter author: "; string author; std::getline(cin, author);
            cout << "Enter category: "; string cat; std::getline(cin, cat);
            int id = lib.addBook(title, author, cat);
            cout << "Added book with ID " << id << "\n";
        }
        else if (opt == 6) {
            cout << "Enter user name: "; string name; std::getline(cin, name);
            int id = lib.addUser(name);
            cout << "Added user with ID " << id << "\n";
        }
        else if (opt == 7) {
            lib.listUsers();
        }
        else if (opt == 8) {
            cout << "Enter user ID: "; int uid; cin >> uid; cout << "Enter book ID: "; int bid; cin >> bid;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            string err;
            if (lib.borrowBook(uid, bid, err)) cout << "Borrowed successfully.\n";
            else cout << "Failed to borrow: " << err << "\n";
        }
        else if (opt == 9) {
            cout << "Enter user ID: "; int uid; cin >> uid; cout << "Enter book ID: "; int bid; cin >> bid;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            string err;
            if (lib.returnBook(uid, bid, err)) cout << "Returned successfully.\n";
            else cout << "Failed to return: " << err << "\n";
        }
        else if (opt == 10) {
            runTests();
        }
        else {
            cout << "Unknown option.\n";
        }
    }

    return 0;
}
