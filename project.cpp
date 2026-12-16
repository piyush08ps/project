#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// Helper function: galat input par infinite loop rokne ke liye
int getValidInt() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input! Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

class Food {
private:
    int id;
    string name;
    string category;
    double price;

public:
    Food() : id(0), name(""), category(""), price(0.0) {}

    Food(int i, string n, string c, double p)
        : id(i), name(n), category(c), price(p) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }
};

class Table {
private:
    int tableNo;
    int capacity;
    bool isBooked;
    string customerName;
    int numCustomers;
    string waiterName;

public:
    Table(int tNo, int cap)
        : tableNo(tNo), capacity(cap), isBooked(false),
          customerName(""), numCustomers(0), waiterName("") {}

    int getTableNo() const { return tableNo; }
    int getCapacity() const { return capacity; }
    bool getIsBooked() const { return isBooked; }
    string getCustomerName() const { return customerName; }
    int getNumCustomers() const { return numCustomers; }
    string getWaiterName() const { return waiterName; }

    void book(const string& custName, int customers, const string& waiter) {
        isBooked = true;
        customerName = custName;
        numCustomers = customers;
        waiterName = waiter;
    }

    void release() {
        isBooked = false;
        customerName = "";
        numCustomers = 0;
        waiterName = "";
    }
};

struct Waiter {
    int id;
    string name;
    bool isBusy;

    Waiter(int i, string n) : id(i), name(n), isBusy(false) {}
};

class OrderItem {
private:
    Food food;
    int quantity;

public:
    OrderItem() : quantity(0) {}

    OrderItem(Food f, int q) : food(f), quantity(q) {}

    int getQuantity() const { return quantity; }
    Food getFood() const { return food; }
    double getAmount() const { return food.getPrice() * quantity; }

    void setQuantity(int q) { quantity = q; }

    friend double operator+(double total, const OrderItem& item) {
        return total + item.getAmount();
    }
};

class Order {
private:
    vector<OrderItem> items;
    int tableNo;
    string customerName;
    int numCustomers;
    string waiterName;

    void printOrderTable() const {
        cout << left << setw(10) << "Food ID"
             << setw(20) << "Food Name"
             << setw(10) << "Qty"
             << setw(12) << "Price"
             << "Amount\n";

        for (const auto& item : items) {
            Food f = item.getFood();
            cout << left << setw(10) << f.getId()
                 << setw(20) << f.getName()
                 << setw(10) << item.getQuantity()
                 << setw(12) << f.getPrice()
                 << item.getAmount() << endl;
        }
    }

public:
    Order() : tableNo(0), customerName(""), numCustomers(0), waiterName("") {}

    void setBookingDetails(int tNo, const string& cName, int custCount, const string& wName) {
        tableNo = tNo;
        customerName = cName;
        numCustomers = custCount;
        waiterName = wName;
    }

    bool hasActiveTable() const { return tableNo != 0; }
    int getTableNo() const { return tableNo; }
    string getWaiterName() const { return waiterName; }

    void addItem(const Food& f, int quantity) {
        for (auto& item : items) {
            if (item.getFood().getId() == f.getId()) {
                item.setQuantity(item.getQuantity() + quantity);
                cout << "Quantity updated successfully!\n";
                return;
            }
        }

        items.push_back(OrderItem(f, quantity));
        cout << "Item added successfully!\n";
    }

    void displayOrder() const {
        if (!hasActiveTable()) {
            cout << "\nNo table booked yet.\n";
            return;
        }

        cout << "\n========== CURRENT ORDER ==========\n";
        cout << "Table No: " << tableNo
             << " | Customer: " << customerName
             << " (" << numCustomers << " Guests)"
             << " | Waiter: " << waiterName << "\n\n";

        if (items.empty()) {
            cout << "No food items added to this order yet.\n";
            return;
        }

        printOrderTable();
    }

    void modifyOrder() {
        displayOrder();
        if (items.empty()) return;

        cout << "\nEnter Food ID to modify: ";
        int id = getValidInt();

        for (auto& item : items) {
            if (item.getFood().getId() == id) {
                cout << "Enter new quantity: ";
                int quantity = getValidInt();

                if (quantity <= 0) {
                    cout << "Invalid quantity! Must be greater than 0.\n";
                    return;
                }

                item.setQuantity(quantity);
                cout << "Order modified successfully!\n";
                return;
            }
        }

        cout << "Food ID not found!\n";
    }

    void removeOrder() {
        displayOrder();
        if (items.empty()) return;

        cout << "\nEnter Food ID to remove: ";
        int id = getValidInt();

        for (size_t i = 0; i < items.size(); i++) {
            if (items[i].getFood().getId() == id) {
                items.erase(items.begin() + i);
                cout << "\nItem removed successfully!\n";
                return;
            }
        }

        cout << "\nFood ID not found!\n";
    }

    double calculateTotal() const {
        double total = 0.0;
        for (const auto& item : items) {
            total = total + item;
        }
        return total;
    }

    bool generateBill() {
        if (items.empty()) {
            cout << "\nYour order is empty! Add items before generating bill.\n";
            return false;
        }

        double subtotal = calculateTotal();
        double gst = subtotal * 0.05;
        double grandTotal = subtotal + gst;

        cout << "\n========== TASTECRAFT BILL ==========\n";
        cout << "Table No:     " << tableNo << "\n";
        cout << "Customer:     " << customerName << "\n";
        cout << "No. of Guests:" << numCustomers << "\n";
        cout << "Served By:    " << waiterName << "\n";
        cout << "-------------------------------------\n";

        printOrderTable();

        cout << "\nSubtotal:     Rs. " << subtotal;
        cout << "\nGST (5%):     Rs. " << gst;
        cout << "\nGrand Total:  Rs. " << grandTotal;
        cout << "\n=====================================\n";

        saveBill(subtotal, gst, grandTotal);

        items.clear();
        tableNo = 0;
        customerName = "";
        numCustomers = 0;
        waiterName = "";
        return true;
    }

    void saveBill(double subtotal, double gst, double grandTotal) const {
        ofstream file("RestaurantBill.txt", ios::app);

        if (!file) {
            cout << "Unable to save bill!\n";
            return;
        }

        file << fixed << setprecision(2);
        file << "\n========== TASTECRAFT BILL ==========\n";
        file << "Table No: " << tableNo
             << " | Customer: " << customerName
             << " (" << numCustomers << " Guests)"
             << " | Waiter: " << waiterName << "\n";

        for (const auto& item : items) {
            Food f = item.getFood();
            file << "Food ID: " << f.getId()
                 << " | " << f.getName()
                 << " x " << item.getQuantity()
                 << " = Rs. " << item.getAmount() << endl;
        }

        file << "Subtotal:     Rs. " << subtotal << endl;
        file << "GST (5%):     Rs. " << gst << endl;
        file << "Grand Total:  Rs. " << grandTotal << endl;
        file << "=====================================\n";

        file.close();
        cout << "\nBill saved in RestaurantBill.txt\n";
    }
};

class Restaurant {
private:
    vector<Food> menu;
    vector<Table> tables;
    vector<Waiter> waiters;
    Order customerOrder;

    string assignAvailableWaiter() {
        for (auto& w : waiters) {
            if (!w.isBusy) {
                w.isBusy = true;
                return w.name;
            }
        }
        return "";
    }

    void releaseTableAndWaiter(int tNo, const string& wName) {
        for (auto& t : tables) {
            if (t.getTableNo() == tNo) {
                t.release();
                break;
            }
        }
        for (auto& w : waiters) {
            if (w.name == wName) {
                w.isBusy = false;
                break;
            }
        }
    }

    void displayMainMenu() const {
        cout << "\n====================================\n";
        cout << "             TASTECRAFT\n";
        cout << "       RESTAURANT MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. View Veg Menu\n";
        cout << "2. View Non-Veg Menu\n";
        cout << "3. View Tables & Waiter Status\n";
        cout << "4. Book a Table\n";
        cout << "5. Place Order\n";
        cout << "6. View Current Order\n";
        cout << "7. Modify Order\n";
        cout << "8. Remove Order Item\n";
        cout << "9. Generate Bill\n";
        cout << "10. Exit\n";
        cout << "====================================\n";
    }

public:
    Restaurant() {
        menu = {
            Food(1, "Pizza", "Veg", 150),
            Food(2, "Pasta", "Veg", 120),
            Food(3, "Burger", "Veg", 80),
            Food(4, "French Fries", "Veg", 60),
            Food(5, "Garlic Bread", "Veg", 90),
            Food(6, "Chicken Curry", "Non-Veg", 180),
            Food(7, "Egg Curry", "Non-Veg", 120),
            Food(8, "Mutton Curry", "Non-Veg", 250),
            Food(9, "Chicken Lollipop", "Non-Veg", 160),
            Food(10, "Chicken Wings", "Non-Veg", 180),
            Food(11, "Mutton Bhuna", "Non-Veg", 280),
            Food(12, "Chicken Bhuna", "Non-Veg", 200)
        };

        tables = {
            Table(1, 2),
            Table(2, 2),
            Table(3, 4),
            Table(4, 4),
            Table(5, 6),
            Table(6, 6)
        };

        waiters = {
            Waiter(1, "Rahul"),
            Waiter(2, "Priya"),
            Waiter(3, "Amit"),
            Waiter(4, "Sneha"),
            Waiter(5, "Vikram"),
            Waiter(6, "Neha")
        };
    }

    void displayTables() const {
        cout << "\n==================== TABLE & WAITER STATUS ====================\n";
        cout << left << setw(10) << "Table No"
             << setw(12) << "Capacity"
             << setw(12) << "Status"
             << setw(16) << "Customer"
             << setw(10) << "Guests"
             << "Assigned Waiter\n";

        for (const auto& t : tables) {
            cout << left << setw(10) << t.getTableNo()
                 << setw(12) << (to_string(t.getCapacity()) + " Seats")
                 << setw(12) << (t.getIsBooked() ? "Booked" : "Available")
                 << setw(16) << (t.getIsBooked() ? t.getCustomerName() : "-")
                 << setw(10) << (t.getIsBooked() ? to_string(t.getNumCustomers()) : "-")
                 << (t.getIsBooked() ? t.getWaiterName() : "-") << endl;
        }
    }

    bool bookTable() {
        if (customerOrder.hasActiveTable()) {
            cout << "\nTable #" << customerOrder.getTableNo()
                 << " is already booked for the current order!\n"
                 << "Please generate the bill first before booking a new table.\n";
            return true;
        }

        displayTables();

        cout << "\nEnter Customer Name: ";
        string custName;
        getline(cin, custName);
        while (custName.empty()) {
            cout << "Name cannot be empty. Enter Customer Name: ";
            getline(cin, custName);
        }

        cout << "Enter Number of Customers: ";
        int numCustomers = getValidInt();

        if (numCustomers <= 0) {
            cout << "Invalid number of customers!\n";
            return false;
        }

        if (numCustomers > 6) {
            cout << "Sorry! Maximum capacity for a single table is 6 customers.\n";
            return false;
        }

        bool anySuitableAvailable = false;
        for (const auto& t : tables) {
            if (!t.getIsBooked() && t.getCapacity() >= numCustomers) {
                anySuitableAvailable = true;
                break;
            }
        }

        if (!anySuitableAvailable) {
            cout << "Sorry! No available table can accommodate " << numCustomers << " customers right now.\n";
            return false;
        }

        cout << "Select Table Number to book: ";
        int chosenTable = getValidInt();

        for (auto& t : tables) {
            if (t.getTableNo() == chosenTable) {
                if (t.getIsBooked()) {
                    cout << "Table #" << chosenTable << " is already booked!\n";
                    return false;
                }
                if (t.getCapacity() < numCustomers) {
                    cout << "Table #" << chosenTable << " only has " << t.getCapacity()
                         << " seats (you need " << numCustomers << ").\n";
                    return false;
                }

                string assignedWaiter = assignAvailableWaiter();
                if (assignedWaiter.empty()) {
                    cout << "Sorry! No waiter is currently available.\n";
                    return false;
                }

                t.book(custName, numCustomers, assignedWaiter);
                customerOrder.setBookingDetails(chosenTable, custName, numCustomers, assignedWaiter);

                cout << "\n--- Table Booked Successfully! ---\n";
                cout << "Table No:        #" << chosenTable << "\n";
                cout << "Customer Name:   " << custName << "\n";
                cout << "No. of Customers:" << numCustomers << "\n";
                cout << "Assigned Waiter: " << assignedWaiter << "\n";
                return true;
            }
        }

        cout << "Invalid Table Number!\n";
        return false;
    }

    void displayMenu(const string& category) const {
        cout << "\n========== " << category << " MENU ==========\n";
        cout << left << setw(8) << "ID"
             << setw(22) << "Food Name"
             << "Price\n";

        for (const auto& item : menu) {
            if (item.getCategory() == category) {
                cout << left << setw(8) << item.getId()
                     << setw(22) << item.getName()
                     << "Rs. " << item.getPrice() << endl;
            }
        }
    }

    void placeOrder() {
        if (!customerOrder.hasActiveTable()) {
            cout << "\nPlease book a table first before placing an order!\n";
            if (!bookTable()) {
                return;
            }
        }

        int postChoice = 0;

        do {
            cout << "\nSelect Food Category:\n";
            cout << "1. Veg\n";
            cout << "2. Non-Veg\n";
            cout << "Enter choice: ";
            int categoryChoice = getValidInt();

            string selectedCategory;
            if (categoryChoice == 1) {
                selectedCategory = "Veg";
            } else if (categoryChoice == 2) {
                selectedCategory = "Non-Veg";
            } else {
                cout << "Invalid category!\n";
                continue;
            }

            displayMenu(selectedCategory);

            cout << "\nEnter Food ID: ";
            int id = getValidInt();

            bool found = false;
            for (const auto& item : menu) {
                if (item.getId() == id && item.getCategory() == selectedCategory) {
                    cout << "Enter Quantity: ";
                    int quantity = getValidInt();

                    if (quantity <= 0) {
                        cout << "Invalid quantity! Must be greater than 0.\n";
                    } else {
                        customerOrder.addItem(item, quantity);
                    }
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Invalid Food ID for " << selectedCategory << " menu!\n";
            }

            cout << "\nWhat would you like to do?\n";
            cout << "1. Add More Items\n";
            cout << "2. Generate Bill\n";
            cout << "3. Back to Main Menu\n";
            cout << "Enter choice: ";
            postChoice = getValidInt();

        } while (postChoice == 1);

        if (postChoice == 2) {
            handleBilling();
        }
    }

    void handleBilling() {
        int activeTable = customerOrder.getTableNo();
        string activeWaiter = customerOrder.getWaiterName();

        if (customerOrder.generateBill()) {
            releaseTableAndWaiter(activeTable, activeWaiter);
            cout << "Table #" << activeTable << " and Waiter " << activeWaiter << " are now available.\n";
        }
    }

    void run() {
        cout << fixed << setprecision(2);
        int choice;

        // Menu sirf ek baar start mein print hoga
        displayMainMenu();

        do {
            cout << "\nEnter your choice (0 to show Menu, 10 to Exit): ";
            choice = getValidInt();

            switch (choice) {
                case 0:
                    displayMainMenu();
                    break;
                case 1:
                    displayMenu("Veg");
                    break;
                case 2:
                    displayMenu("Non-Veg");
                    break;
                case 3:
                    displayTables();
                    break;
                case 4:
                    bookTable();
                    break;
                case 5:
                    placeOrder();
                    break;
                case 6:
                    customerOrder.displayOrder();
                    break;
                case 7:
                    customerOrder.modifyOrder();
                    break;
                case 8:
                    customerOrder.removeOrder();
                    break;
                case 9:
                    handleBilling();
                    break;
                case 10:
                    cout << "\nThank you for visiting TasteCraft!\n";
                    break;
                default:
                    cout << "\nInvalid choice! Enter 0 to view Menu.\n";
            }

        } while (choice != 10);
    }
};

int main() {
    Restaurant restaurant;
    restaurant.run();
    return 0;
}