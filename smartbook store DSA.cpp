#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <sstream>
#include <cctype>

using namespace std;

/* ================= UTILITY ================= */

string toLower(string s) {
    for (char &c : s)
        c = tolower(c);
    return s;
}

int getValidInt(const string& prompt, int min = 0) {
    string line;
    int value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        if (!getline(cin, line)) continue;
        stringstream ss(line);
        if (ss >> value && ss.eof() && value >= min) return value;
        cout << "Invalid input. Enter integer >= " << min << endl;
    }
}

float getValidFloat(const string& prompt, float min = 0.0f) {
    string line;
    float value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        if (!getline(cin, line)) continue;
        stringstream ss(line);
        if (ss >> value && ss.eof() && value >= min) return value;
        cout << "Invalid input. Enter number greater than 0 " << min << endl;
    }
}

string getValidString(const string& prompt) {
    string value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        if (!getline(cin, value)) continue;
        if (!value.empty()) return value;
        cout << "Input can't be empty.\n";
    }
}

/* ================= BOOK ================= */

class Book {
public:
    int id;
    string title;
    string author;
    float price;
    int quantity;
    Book* next;

    Book(int i, string t, string a, float p, int q) {
        id = i;
        title = t;
        author = a;
        price = p;
        quantity = q;
        next = nullptr;
    }
};

/* ================= INVENTORY ================= */

class Inventory {
    Book* head;

    bool idExists(int id) {
        Book* cur = head;
        while (cur) {
            if (cur->id == id) return true;
            cur = cur->next;
        }
        return false;
    }

public:
    Inventory() {
        head = nullptr;
    }

    ~Inventory() {
        while (head) {
            Book* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void addBookInteractive() {
        int id;
        do {
            id = getValidInt("Enter Book ID: ",1);
            if (idExists(id))
                cout << "ID already exists!\n";
        } while (idExists(id));

        string title = getValidString("Enter Title: ");
        string author = getValidString("Enter Author: ");
        float price = getValidFloat("Enter Price: ",0);
        int qty = getValidInt("Enter Quantity: ",0);

        Book* b = new Book(id, title, author, price, qty);
        b->next = head;
        head = b;

        cout << "Book Added Successfully!\n";
    }

    void addBookDirect(int id, string t, string a, float p, int q) {
        if (idExists(id)) return;
        Book* b = new Book(id, t, a, p, q);
        b->next = head;
        head = b;
    }

    Book* findByTitle(const string &title) {
        Book* cur = head;
        string key = toLower(title);
        while (cur) {
            if (toLower(cur->title) == key)
                return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    bool bookExistsTitle(const string& title) {
        return findByTitle(title) != nullptr;
    }

    void viewBooks() {
        if (!head) {
            cout << "No books in inventory.\n";
            return;
        }

        cout << "\n===== INVENTORY =====\n";
        Book* cur = head;
        while (cur) {
            cout << "ID: " << cur->id
                 << " | Title: " << cur->title
                 << " | Author: " << cur->author
                 << " | Price: $" << cur->price
                 << " | Qty: " << cur->quantity << endl;
            cur = cur->next;
        }
    }
};

/* ================= TRANSACTION STACK ================= */

struct Transaction {
    int id;
    string type;
    string title;
    int qty;
    float amount;
};

class TransactionStack {
private:
    stack<Transaction> st;
    int nextId = 1;

public:
    void pushSale(string title, int qty, float amount) {
        st.push({nextId++, "SALE", title, qty, amount});
    }

    void pushPurchase(string title, int qty, float amount) {
        st.push({nextId++, "PURCHASE", title, qty, amount});
    }

    void pushReturn(string title, int qty) {
        st.push({nextId++, "RETURN", title, qty, 0});
    }

    void displayHistory() {
        if (st.empty()) {
            cout << "No Transactions.\n";
            return;
        }

        cout << "\n===== TRANSACTION HISTORY =====\n";
        stack<Transaction> temp = st;
        while (!temp.empty()) {
            Transaction t = temp.top();
            temp.pop();

            cout << "ID: " << t.id
                 << " \n| Type: " << t.type
                 << " \n| Book: " << t.title
                 << " \n| Qty: " << t.qty
                 << " \n| Amount: $" << t.amount << endl;
        }
    }

    void undo(Inventory &inv) {
        if (st.empty()) {
            cout << "Nothing to undo.\n";
            return;
        }

        Transaction t = st.top();
        st.pop();

        Book* b = inv.findByTitle(t.title);
        if (!b) {
            cout << "Book not found for undo.\n";
            return;
        }

        if (t.type == "SALE")
            b->quantity += t.qty;

        else if (t.type == "PURCHASE" || t.type == "RETURN") {
            if (b->quantity >= t.qty)
                b->quantity -= t.qty;
        }

        cout << "Last transaction undone.\n";
    }
};

/* ================= ORDER SYSTEM ================= */

struct Order {
    int id;
    string title;
    int quantity;
};

class OrderSystem {
private:
    queue<Order> orders;
    stack<Order> returns;
    int counter = 1;

public:
    void placeOrderInteractive(Inventory &inv) {
        Order o;
        o.id = counter++;
        o.title = getValidString("Book Title: ");

        Book* b = inv.findByTitle(o.title);
        if (!b) {
            cout << "Book does not exist.\n";
            return;
        }

        o.quantity = getValidInt("Quantity: ",1);

        if (b->quantity < o.quantity) {
            cout << "\nOnly " << b->quantity << " Books available.\n";
            return;
        }

        b->quantity -= o.quantity;
        orders.push(o);

        cout << "Order placed\n";
    }

    void returnOrderInteractive(Inventory &inv, TransactionStack &trans) {
        string title = getValidString("Book to return: ");

        Book* b = inv.findByTitle(title);
        if (!b) {
            cout << "Book not found.\n";
            return;
        }

        int qty = getValidInt("Quantity: ",1);

        b->quantity += qty;
        returns.push({counter++, title, qty});
        trans.pushReturn(title, qty);

        cout << "Return successful \n";
    }

    void viewOrders() {
        if (orders.empty()) {
            cout << "\nNo Orders Found.\n";
            return;
        }

        queue<Order> temp = orders;
        while (!temp.empty()) {
            Order o = temp.front();
            temp.pop();

            cout << "ID: " << o.id
                 << " | Book: " << o.title
                 << " | Qty: " << o.quantity << endl;
        }
    }

    bool hasPendingOrders() {
        return !orders.empty();
    }

    Order dequeueOrder() {
        Order o = orders.front();
        orders.pop();
        return o;
    }
};

/* ================= BOOKSTORE SYSTEM ================= */

class BookstoreSystem {
private:
    Inventory inventory;
    OrderSystem orders;
    TransactionStack transactions;

public:
    BookstoreSystem() {
        inventory.addBookDirect(101, "Book 1", "Auhtor 1", 10, 10);
        inventory.addBookDirect(102, "Book 2", "Auhtor 2", 70, 5);
        inventory.addBookDirect(103, "Book 3", "Auhtor 3", 50, 1);
        inventory.addBookDirect(104, "Book 4", "Auhtor 4", 35 , 2);
        inventory.addBookDirect(105, "Book 5", "Auhtor 5", 30, 99);
        inventory.addBookDirect(106, "Book 6", "Auhtor 6", 25, 37);
        inventory.addBookDirect(107, "Book 7", "Auhtor 7", 75, 8);
        inventory.addBookDirect(108, "Book 8", "Auhtor 8", 15, 15);
        inventory.addBookDirect(109, "Book 9", "Auhtor 9", 96, 67);
    }

    void processNextOrder() {
        if (!orders.hasPendingOrders()) {
            cout << "No pending orders.\n";
            return;
        }

        Order o = orders.dequeueOrder();
        Book* b = inventory.findByTitle(o.title);

        if (b) {
            float total = b->price * o.quantity;
            transactions.pushSale(o.title, o.quantity, total);
            cout << "Order processed successfully.\n";
        }
    }

    void adminMenu() {
        int choice;
        do {
            cout << "\n=== ADMIN MENU ===\n";
            cout << "1.Add Book\n2.View Books\n3.Process Order\n4.Restock\n5.View Transactions\n6.Undo\n0.Logout\nChoice: ";
            choice = getValidInt("",0);

            if (choice == 1) inventory.addBookInteractive();
            else if (choice == 2) inventory.viewBooks();
            else if (choice == 3) processNextOrder();
            else if (choice == 4) {
                string t = getValidString("Title: ");
                Book* b = inventory.findByTitle(t);

                if (!b) {
                    cout << "Book not found.\n";
                    continue;
                }

                int q = getValidInt("Quantity: ",1);
                b->quantity += q;

                transactions.pushPurchase(t, q, b->price * q);
                cout << "Stock increased.\n";
            }
            else if (choice == 5) transactions.displayHistory();
            else if (choice == 6) transactions.undo(inventory);

        } while (choice != 0);
    }

    void customerMenu() {
        int choice;
        do {
            cout << "\n=== CUSTOMER MENU ===\n";
            cout << "1.Place Order\n2.Return\n3.View Orders\n0.Logout\nChoice: ";
            choice = getValidInt("",0);

            if (choice == 1)
                orders.placeOrderInteractive(inventory);
            else if (choice == 2)
                orders.returnOrderInteractive(inventory, transactions);
            else if (choice == 3)
                orders.viewOrders();

        } while (choice != 0);
    }

    void run() {
        int choice;
        do {
            cout << "\n=== MAIN MENU ===\n";
            cout << "1.Admin\n2.Customer\n3.View Inventory\n0.Exit\nChoice: ";
            choice = getValidInt("",0);

            if (choice == 1) adminMenu();
            else if (choice == 2) customerMenu();
            else if (choice == 3) inventory.viewBooks();

        } while (choice != 0);
    }
};

int main() {
    BookstoreSystem system;
    system.run();
    return 0;
}
