#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

<<<<<<< HEAD
void clearInput() {
    cin.clear();
=======

int getValidInt() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input! Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
>>>>>>> f6533ea876d0e31d7f8c05bb2b208d0045b5a357
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

class MenuItem {
private:
    int id;
    string name;
    string category;
    double price;

public:
    MenuItem(int i = 0, string n = "", string c = "", double p = 0.0)
        : id(i), name(n), category(c), price(p) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }

    friend ostream& operator<<(ostream& out, const MenuItem& item) {
        out << left << setw(5) << item.id
            << setw(28) << item.name
            << setw(15) << item.category
            << "Rs. " << fixed << setprecision(2) << item.price;
        return out;
    }
};

class OrderItem {
private:
    MenuItem item;
    int quantity;

public:
    OrderItem(MenuItem m, int qty = 1) : item(m), quantity(qty) {}

    MenuItem getMenuItem() const { return item; }
    int getQuantity() const { return quantity; }
    void setQuantity(int q) { quantity = q; }
    double getSubtotal() const { return item.getPrice() * quantity; }

    OrderItem operator+(const OrderItem& other) const {
        return OrderItem(this->item, this->quantity + other.quantity);
    }

    bool operator==(const OrderItem& other) const {
        return this->item.getId() == other.item.getId();
    }
};

class Customer {
private:
    string name;
    string contactNo;

public:
    Customer() : name(""), contactNo("") {}

    void registerCustomer() {
        cout << "\n--- Customer Registration ---\n";
        do {
            cout << "Enter Customer Name: ";
            getline(cin, name);
            if (name.empty()) {
                cout << "Name cannot be empty. Please try again.\n";
            }
        } while (name.empty());

        do {
            cout << "Enter Contact Number (10 digits): ";
            getline(cin, contactNo);
            if (contactNo.length() < 10) {
                cout << "Please enter a valid contact number.\n";
            }
        } while (contactNo.length() < 10);
    }

    string getName() const { return name; }
    string getContactNo() const { return contactNo; }
};

class Table {
private:
    int tableNumber;
    int capacity;
    bool isBooked;

public:
    Table(int num = 0, int cap = 0) : tableNumber(num), capacity(cap), isBooked(false) {}

    int getTableNumber() const { return tableNumber; }
    int getCapacity() const { return capacity; }
    bool getIsBooked() const { return isBooked; }

    void book() { isBooked = true; }
    void release() { isBooked = false; }
};

class Restaurant {
private:
    string restaurantName;
    vector<MenuItem> menu;
    vector<Table> tables;
    Customer currentCustomer;
    int bookedTableNo;
    int partySize;
    vector<OrderItem> currentOrder;
    const double GST_RATE = 0.05;

    void loadMenu() {
        menu.push_back(MenuItem(1, "Paneer Tikka", "Starter", 240.00));
        menu.push_back(MenuItem(2, "Veg Spring Rolls", "Starter", 180.00));
        menu.push_back(MenuItem(3, "Chicken Malai Tikka", "Starter", 310.00));
        menu.push_back(MenuItem(4, "Butter Chicken", "Main Course", 380.00));
        menu.push_back(MenuItem(5, "Paneer Butter Masala", "Main Course", 300.00));
        menu.push_back(MenuItem(6, "Dal Makhani", "Main Course", 250.00));
        menu.push_back(MenuItem(7, "Garlic Naan", "Bread", 60.00));
        menu.push_back(MenuItem(8, "Tandoori Roti", "Bread", 35.00));
        menu.push_back(MenuItem(9, "Veg Hakka Noodles", "Main Course", 220.00));
        menu.push_back(MenuItem(10, "Cold Coffee", "Beverage", 120.00));
        menu.push_back(MenuItem(11, "Fresh Lime Soda", "Beverage", 90.00));
        menu.push_back(MenuItem(12, "Gulab Jamun (2 pcs)", "Dessert", 100.00));
    }

    void setupTables() {
        tables.push_back(Table(1, 2));
        tables.push_back(Table(2, 2));
        tables.push_back(Table(3, 4));
        tables.push_back(Table(4, 4));
        tables.push_back(Table(5, 6));
        tables.push_back(Table(6, 8));
        tables.push_back(Table(7, 10));
    }

    MenuItem* findMenuItem(int id) {
        for (auto& item : menu) {
            if (item.getId() == id) return &item;
        }
        return nullptr;
    }

    string getCurrentDateTime() const {
        time_t now = time(0);
        char* dt = ctime(&now);
        string dateTime(dt);
        if (!dateTime.empty() && dateTime.back() == '\n') {
            dateTime.pop_back();
        }
        return dateTime;
    }

public:
    Restaurant(string name) : restaurantName(name), bookedTableNo(-1), partySize(0) {
        loadMenu();
        setupTables();
    }

    void startSession() {
        cout << "=========================================================\n";
        cout << "            WELCOME TO " << restaurantName << "\n";
        cout << "=========================================================\n";

        currentCustomer.registerCustomer();
        bookTable();
        mainMenu();
    }

    void bookTable() {
        cout << "\n--- Table Booking ---\n";
        do {
            cout << "How many people are dining? (1-10): ";
            if (!(cin >> partySize) || partySize < 1 || partySize > 10) {
                cout << "Invalid input. Please enter a number between 1 and 10.\n";
                clearInput();
                partySize = 0;
            }
        } while (partySize == 0);

        clearInput();

        int assignedIndex = -1;
        for (size_t i = 0; i < tables.size(); i++) {
            if (!tables[i].getIsBooked() && tables[i].getCapacity() >= partySize) {
                assignedIndex = static_cast<int>(i);
                break;
            }
        }

        if (assignedIndex != -1) {
            tables[assignedIndex].book();
            bookedTableNo = tables[assignedIndex].getTableNumber();
            cout << "\nTable booked successfully!\n";
            cout << "Assigned Table No: " << bookedTableNo
                 << " (Seating Capacity: " << tables[assignedIndex].getCapacity() << ")\n";
        } else {
            cout << "\nNo exact single table available for " << partySize << " people. Assigning Lounge Table 0.\n";
            bookedTableNo = 0;
        }
    }

    void viewMenu() const {
        cout << "\n==================== TASTECRAFT MENU ====================\n";
        cout << left << setw(5) << "ID"
             << setw(28) << "Item Name"
             << setw(15) << "Category"
             << "Price\n";
        cout << "---------------------------------------------------------\n";
        for (const auto& item : menu) {
            cout << item << "\n";
        }
        cout << "=========================================================\n";
    }

    void placeOrder() {
        viewMenu();
        char more = 'y';
        while (more == 'y' || more == 'Y') {
            int id, qty;
            cout << "\nEnter Menu Item ID to order (0 to finish): ";
            if (!(cin >> id)) {
                cout << "Invalid ID.\n";
                clearInput();
                continue;
            }
            if (id == 0) break;

            MenuItem* item = findMenuItem(id);
            if (!item) {
                cout << "Item ID not found. Please try again.\n";
                continue;
            }

            cout << "Enter quantity for " << item->getName() << ": ";
            if (!(cin >> qty) || qty <= 0) {
                cout << "Quantity must be a positive number.\n";
                clearInput();
                continue;
            }

            OrderItem newOrder(*item, qty);
            bool found = false;

            for (auto& existing : currentOrder) {
                if (existing == newOrder) {
                    existing = existing + newOrder;
                    found = true;
                    break;
                }
            }
            if (!found) {
                currentOrder.push_back(newOrder);
            }

            cout << "Added " << qty << " x " << item->getName() << " to your order.\n";
            cout << "Add another item? (y/n): ";
            cin >> more;
            clearInput();
        }
    }

    void viewCurrentOrder() const {
        if (currentOrder.empty()) {
            cout << "\nYour order is currently empty.\n";
            return;
        }
        cout << "\n------------------- YOUR CURRENT ORDER ------------------\n";
        cout << left << setw(5) << "ID"
             << setw(25) << "Item Name"
             << setw(8) << "Qty"
             << setw(12) << "Rate"
             << "Subtotal\n";
        cout << "---------------------------------------------------------\n";
        for (const auto& oi : currentOrder) {
            cout << left << setw(5) << oi.getMenuItem().getId()
                 << setw(25) << oi.getMenuItem().getName()
                 << setw(8) << oi.getQuantity()
                 << setw(12) << fixed << setprecision(2) << oi.getMenuItem().getPrice()
                 << "Rs. " << oi.getSubtotal() << "\n";
        }
        cout << "---------------------------------------------------------\n";
    }

    void modifyOrder() {
        if (currentOrder.empty()) {
            cout << "\nNo items in your order to modify.\n";
            return;
        }

        viewCurrentOrder();
        int id;
        cout << "Enter Item ID to modify (0 to cancel): ";
        if (!(cin >> id) || id == 0) {
            clearInput();
            return;
        }

        for (size_t i = 0; i < currentOrder.size(); i++) {
            if (currentOrder[i].getMenuItem().getId() == id) {
                int newQty;
                cout << "Current quantity of " << currentOrder[i].getMenuItem().getName()
                     << " is " << currentOrder[i].getQuantity() << ".\n";
                cout << "Enter new quantity (0 to remove item): ";
                if (!(cin >> newQty) || newQty < 0) {
                    cout << "Invalid quantity.\n";
                    clearInput();
                    return;
                }

                if (newQty == 0) {
                    cout << "Removed " << currentOrder[i].getMenuItem().getName() << " from order.\n";
                    currentOrder.erase(currentOrder.begin() + i);
                } else {
                    currentOrder[i].setQuantity(newQty);
                    cout << "Quantity updated successfully.\n";
                }
                clearInput();
                return;
            }
        }
        cout << "Item ID not found in your order.\n";
        clearInput();
    }

    void generateBill() {
        if (currentOrder.empty()) {
            cout << "\nCannot generate bill: No items ordered yet.\n";
            return;
        }

        double subtotal = 0.0;
        for (const auto& oi : currentOrder) {
            subtotal += oi.getSubtotal();
        }
        double gstAmount = subtotal * GST_RATE;
        double grandTotal = subtotal + gstAmount;
        string timestamp = getCurrentDateTime();

        string filename = "tastecraft_bill_" + currentCustomer.getContactNo() + ".txt";
        ofstream file(filename);
        ofstream logFile("tastecraft_all_bills.txt", ios::app);

        auto printReceipt = [&](ostream& out) {
            out << "\n=========================================================\n";
            out << "                       " << restaurantName << "\n";
            out << "                     Tax Invoice / Bill\n";
            out << "=========================================================\n";
            out << "Date & Time : " << timestamp << "\n";
            out << "Customer    : " << currentCustomer.getName() << "\n";
            out << "Contact No  : " << currentCustomer.getContactNo() << "\n";
            out << "Table No    : " << bookedTableNo << " (Party of " << partySize << ")\n";
            out << "---------------------------------------------------------\n";
            out << left << setw(26) << "Item"
                << setw(6) << "Qty"
                << setw(11) << "Price"
                << "Amount\n";
            out << "---------------------------------------------------------\n";
            for (const auto& oi : currentOrder) {
                out << left << setw(26) << oi.getMenuItem().getName()
                    << setw(6) << oi.getQuantity()
                    << setw(11) << fixed << setprecision(2) << oi.getMenuItem().getPrice()
                    << "Rs. " << fixed << setprecision(2) << oi.getSubtotal() << "\n";
            }
            out << "---------------------------------------------------------\n";
            out << right << setw(43) << "Subtotal: " << "Rs. " << fixed << setprecision(2) << subtotal << "\n";
            out << right << setw(43) << "CGST (2.5%): " << "Rs. " << fixed << setprecision(2) << (gstAmount / 2.0) << "\n";
            out << right << setw(43) << "SGST (2.5%): " << "Rs. " << fixed << setprecision(2) << (gstAmount / 2.0) << "\n";
            out << right << setw(43) << "Total GST (5%): " << "Rs. " << fixed << setprecision(2) << gstAmount << "\n";
            out << "---------------------------------------------------------\n";
            out << right << setw(43) << "GRAND TOTAL: " << "Rs. " << fixed << setprecision(2) << grandTotal << "\n";
            out << "=========================================================\n";
            out << "          Thank you for dining at " << restaurantName << "!\n";
            out << "=========================================================\n";
        };

        printReceipt(cout);

        if (file.is_open()) {
            printReceipt(file);
            file.close();
            cout << "\n[Saved receipt to '" << filename << "']\n";
        } else {
            cout << "\n[Error: Could not save receipt file]\n";
        }

        if (logFile.is_open()) {
            printReceipt(logFile);
            logFile.close();
        }
    }

    void mainMenu() {
        int choice = 0;
        do {
            cout << "\n--- " << restaurantName << " Main Menu (Table " << bookedTableNo << ") ---\n";
            cout << "1. View Menu\n";
            cout << "2. Place Food Order\n";
            cout << "3. View Current Order\n";
            cout << "4. Modify Order\n";
            cout << "5. Generate Bill (with GST & Save to File)\n";
            cout << "6. Exit\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid input. Please enter a number (1-6).\n";
                clearInput();
                continue;
            }
            clearInput();

            switch (choice) {
                case 1:
                    viewMenu();
                    break;
                case 2:
                    placeOrder();
                    break;
                case 3:
                    viewCurrentOrder();
                    break;
                case 4:
                    modifyOrder();
                    break;
                case 5:
                    generateBill();
                    break;
                case 6:
                    cout << "\nThank you for visiting " << restaurantName << ", "
                         << currentCustomer.getName() << "! Have a great day.\n";
                    break;
                default:
                    cout << "Invalid choice. Please select between 1 and 6.\n";
            }
        } while (choice != 6);
    }
};

int main() {
    Restaurant tastecraft("Tastecraft");
    tastecraft.startSession();
    return 0;
}
