#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MAX_LOANS = 2;

struct Book {
    int id;
    string title, author, publisher;
    bool available;
    int borrower;
};

struct Student {
    int id;
    vector<int> loans;
};

string padId(int id, size_t width) {
    string s = to_string(id);
    return string(s.size() < width ? width - s.size() : 0, '0') + s;
}
string bookId(int id) { return padId(id, 2); }
string studentId(int id) { return padId(id, 3); }

class Library {
    vector<Book> books;
    Student student;

    Book* findBook(int id) {
        for (auto& b : books)
            if (b.id == id) return &b;
        return nullptr;
    }

    void lend(int id, int who) {
        Book* b = findBook(id);
        b->available = false;
        b->borrower = who;
        if (who == student.id) student.loans.push_back(id);
    }

public:
    Library(int sid) {
        student = {sid, {}};

        books = {
            {0, "The Wings",                "Yi Sang",              "Jogwang (magazine)",     true, 0},
            {0, "Faust",                    "Johann W. von Goethe", "J.G. Cotta",             true, 0},
            {0, "Don Quixote",              "Miguel de Cervantes",  "Juan de la Cuesta",      true, 0},
            {0, "Hell Screen",              "Ryunosuke Akutagawa",  "Osaka Mainichi Shimbun", true, 0},
            {0, "The Stranger",             "Albert Camus",         "Gallimard",              true, 0},
            {0, "Dream of the Red Chamber", "Cao Xueqin",           "Cheng Weiyuan Press",    true, 0},
            {0, "Wuthering Heights",        "Emily Bronte",         "Thomas C. Newby",        true, 0},
            {0, "Moby-Dick",                "Herman Melville",      "Harper & Brothers",      true, 0},
            {0, "Crime and Punishment",     "Fyodor Dostoevsky",    "The Russian Messenger",  true, 0},
            {0, "Demian",                   "Hermann Hesse",        "S. Fischer Verlag",      true, 0},
            {0, "The Odyssey",              "Homer",                "Oxford Classical Texts", true, 0},
            {0, "The Metamorphosis",        "Franz Kafka",          "Kurt Wolff Verlag",      true, 0},
        };
        for (size_t i = 0; i < books.size(); i++) books[i].id = i + 1;

        lend(2, sid);
        lend(4, sid);
        lend(3, 999);
    }

    void showTable() const {
        cout << left << setw(4) << "ID" << "| " << setw(26) << "TITLE" << "| "
             << setw(22) << "AUTHOR" << "| " << setw(24) << "PUBLISHER"
             << "| AVAILABLE\n";
        cout << string(96, '-') << "\n";
        for (auto& b : books) {
            cout << left << setw(4) << bookId(b.id) << "| " << setw(26) << b.title
                 << "| " << setw(22) << b.author << "| " << setw(24) << b.publisher
                 << "| " << (b.available ? 1 : 0) << "\n";
        }
        cout << "\n";
    }

    void showLoans() const {
        cout << "Student " << studentId(student.id);
        if (student.loans.empty()) {
            cout << " is not borrowing any books\n";
            return;
        }
        cout << " is borrowing book(s) ";
        for (size_t i = 0; i < student.loans.size(); i++)
            cout << (i ? ", " : "") << bookId(student.loans[i]);
        cout << "\n";
    }

    bool quotaFull() const { return (int)student.loans.size() >= MAX_LOANS; }

    void borrow(int id) {
        Book* b = findBook(id);
        if (!b) {
            cout << "Sorry, book " << bookId(id) << " is not in the list\n";
        } else if (!b->available) {
            cout << "Sorry, the book is currently borrowed.\n";
        } else {
            b->available = false;
            b->borrower = student.id;
            student.loans.push_back(id);
            cout << "Student " << studentId(student.id)
                 << " has successfully borrowed book " << bookId(id) << "\n";
        }
    }

    void giveBack(int id) {
        Book* b = findBook(id);
        auto it = find(student.loans.begin(), student.loans.end(), id);
        if (!b) {
            cout << "Sorry, book " << bookId(id) << " is not in the list\n";
        } else if (it == student.loans.end()) {
            cout << "Book " << bookId(id) << " is not borrowed by you\n";
        } else {
            b->available = true;
            b->borrower = 0;
            student.loans.erase(it);
            cout << "Student " << studentId(student.id)
                 << " has successfully returned book " << bookId(id) << "\n";
        }
    }
};

bool readInput(string& out) {
    cout << "Your input: ";
    return static_cast<bool>(getline(cin, out));
}

bool parseId(const string& s, int& id) {
    if (s.empty() || s.size() > 3) return false;
    if (!all_of(s.begin(), s.end(), [](unsigned char c) { return isdigit(c); }))
        return false;
    id = stoi(s);
    return true;
}

void showMenu() {
    cout << "\nMenu options:\n"
            "    1. View table ('T')\n"
            "    2. View my loans ('S')\n"
            "    3. Borrow a book ('P')\n"
            "    4. Return a book ('K')\n"
            "    5. Exit ('L')\n";
}

void askBookId(const string& prompt, Library& lib, bool borrow) {
    cout << prompt << "\n";
    string s;
    if (!readInput(s)) return;
    int id;
    if (!parseId(s, id)) id = 0;
    if (borrow) lib.borrow(id);
    else lib.giveBack(id);
}

int main() {
    Library lib(7);

    cout << "Welcome to the school library!\n";
    while (true) {
        showMenu();
        string in;
        if (!readInput(in)) break;
        char c = in.size() == 1 ? toupper((unsigned char)in[0]) : '?';
        cout << "\n";

        if (c == 'T') {
            lib.showTable();
        } else if (c == 'S') {
            lib.showLoans();
        } else if (c == 'P') {
            if (lib.quotaFull())
                cout << "You have already borrowed " << MAX_LOANS
                     << " books, you cannot borrow more\n";
            else
                askBookId("Enter the ID of the book to borrow:", lib, true);
        } else if (c == 'K') {
            askBookId("Enter the ID of the book to return:", lib, false);
        } else if (c == 'L') {
            cout << "Program closed\n\nThank you\n";
            break;
        } else {
            cout << "Invalid input, not in the menu options\n";
        }
    }
    return 0;
}
