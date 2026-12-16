#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Food {
private:
    int id;
    string name;
    string category;
    double price;

public:
    Food() {
        id = 0;
        name = "";
        category = "";
        price = 0;
    }

    Food(int i, string n, string c, double p) {
        id = i;
        name = n;
        category = c;
        price = p;
    }

    int getId() {
        return id;
    }

    string getName() {
        return name;
    }

    string getCategory() {
        return category;
    }

    double getPrice() {
        return price;
    }
};

class OrderItem {
private:
    Food food;
    int quantity;

public:
    OrderItem() {
        quantity = 0;
    }

    OrderItem(Food f, int q) {
        food = f;
        quantity = q;
    }

    int getQuantity() {
        return quantity;
    }

    Food getFood() {
        return food;
    }

    double getAmount() {
        return food.getPrice() * quantity;
    }

    void setQuantity(int q) {
        quantity = q;
    }

    double operator+(double total) {
        return total + getAmount();
    }
};

class Order {
private:
    OrderItem items[50];
    int count;

public:
    Order() {
        count = 0;
    }

    void addItem(Food f, int quantity) {
        if (count >= 50) {
            cout << "Order is full!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            if (items[i].getFood().getId() == f.getId()) {
                items[i].setQuantity(items[i].getQuantity() + quantity);
                cout << "Quantity updated successfully!\n";
                return;
            }
        }

        items[count] = OrderItem(f, quantity);
        count++;
        cout << "Item added successfully!\n";
    }

    void displayOrder() {
        if (count == 0) {
            cout << "\nNo items in your order.\n";
            return;
        }

        cout << "\n========== CURRENT ORDER ==========\n";

        cout << left << setw(10) << "Food ID"
             << setw(20) << "Food Name"
             << setw(10) << "Qty"
             << setw(12) << "Price"
             << "Amount\n";

        for (int i = 0; i < count; i++) {
            Food f = items[i].getFood();

            cout << left << setw(10) << f.getId()
                 << setw(20) << f.getName()
                 << setw(10) << items[i].getQuantity()
                 << setw(12) << f.getPrice()
                 << items[i].getAmount() << endl;
        }
    }

    void modifyOrder() {
        displayOrder();

        if (count == 0)
            return;

        int id, quantity;

        cout << "\nEnter Food ID to modify: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (items[i].getFood().getId() == id) {
                cout << "Enter new quantity: ";
                cin >> quantity;

                if (quantity <= 0) {
                    cout << "Invalid quantity!\n";
                    return;
                }

                items[i].setQuantity(quantity);
                cout << "Order modified successfully!\n";
                return;
            }
        }

        cout << "Food ID not found!\n";
    }

    void removeOrder() {
        displayOrder();

        if (count == 0)
            return;

        int id;

        cout << "\nEnter Food ID to remove: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (items[i].getFood().getId() == id) {
                for (int j = i; j < count - 1; j++) {
                    items[j] = items[j + 1];
                }

                count--;

                cout << "\nItem removed successfully!\n";
                return;
            }
        }

        cout << "\nFood ID not found!\n";
    }

    double calculateTotal() {
        double total = 0;

        for (int i = 0; i < count; i++) {
            total = items[i] + total;
        }

        return total;
    }

    void generateBill() {
        if (count == 0) {
            cout << "\nYour order is empty!\n";
            return;
        }

        double subtotal = calculateTotal();
        double gst = subtotal * 0.05;
        double grandTotal = subtotal + gst;

        cout << fixed << setprecision(2);

        cout << "\n========== TASTECRAFT BILL ==========\n";

        displayOrder();

        cout << "\nSubtotal: Rs. " << subtotal;
        cout << "\nGST (5%): Rs. " << gst;
        cout << "\nGrand Total: Rs. " << grandTotal;
        cout << "\n=====================================\n";

        saveBill(subtotal, gst, grandTotal);
    }

    void saveBill(double subtotal, double gst, double grandTotal) {
        ofstream file("RestaurantBill.txt", ios::app);

        if (!file) {
            cout << "Unable to save bill!\n";
            return;
        }

        file << fixed << setprecision(2);

        file << "\n========== TASTECRAFT BILL ==========\n";

        for (int i = 0; i < count; i++) {
            Food f = items[i].getFood();

            file << "Food ID: " << f.getId()
                 << " | " << f.getName()
                 << " x " << items[i].getQuantity()
                 << " = Rs. " << items[i].getAmount() << endl;
        }

        file << "Subtotal: Rs. " << subtotal << endl;
        file << "GST (5%): Rs. " << gst << endl;
        file << "Grand Total: Rs. " << grandTotal << endl;
        file << "=====================================\n";

        file.close();

        cout << "\nBill saved in RestaurantBill.txt\n";
    }
};

class Restaurant {
private:
    Food menu[12];
    Order customerOrder;

public:
    Restaurant() {
        menu[0] = Food(1, "Pizza", "Veg", 150);
        menu[1] = Food(2, "Pasta", "Veg", 120);
        menu[2] = Food(3, "Burger", "Veg", 80);
        menu[3] = Food(4, "French Fries", "Veg", 60);
        menu[4] = Food(5, "Garlic Bread", "Veg", 90);

        menu[5] = Food(6, "Chicken Curry", "Non-Veg", 180);
        menu[6] = Food(7, "Egg Curry", "Non-Veg", 120);
        menu[7] = Food(8, "Mutton Curry", "Non-Veg", 250);
        menu[8] = Food(9, "Chicken Lollipop", "Non-Veg", 160);
        menu[9] = Food(10, "Chicken Wings", "Non-Veg", 180);
        menu[10] = Food(11, "Mutton Bhuna", "Non-Veg", 280);
        menu[11] = Food(12, "Chicken Bhuna", "Non-Veg", 200);
    }

    void displayMenu(string category) {
        cout << "\n========== " << category << " MENU ==========\n";

        cout << left << setw(8) << "ID"
             << setw(22) << "Food Name"
             << "Price\n";

        for (int i = 0; i < 12; i++) {
            if (menu[i].getCategory() == category) {
                cout << left << setw(8) << menu[i].getId()
                     << setw(22) << menu[i].getName()
                     << "Rs. " << menu[i].getPrice() << endl;
            }
        }
    }

    void placeOrder() {
        int categoryChoice, id, quantity;
        char choice;

        do {
            cout << "\nSelect Food Category:\n";
            cout << "1. Veg\n";
            cout << "2. Non-Veg\n";
            cout << "Enter choice: ";
            cin >> categoryChoice;

            if (categoryChoice == 1) {
                displayMenu("Veg");
            }
            else if (categoryChoice == 2) {
                displayMenu("Non-Veg");
            }
            else {
                cout << "Invalid category!\n";
                continue;
            }

            cout << "\nEnter Food ID: ";
            cin >> id;

            bool found = false;

            for (int i = 0; i < 12; i++) {
                if (menu[i].getId() == id &&
                    ((categoryChoice == 1 && menu[i].getCategory() == "Veg") ||
                     (categoryChoice == 2 && menu[i].getCategory() == "Non-Veg"))) {

                    cout << "Enter Quantity: ";
                    cin >> quantity;

                    if (quantity <= 0) {
                        cout << "Invalid quantity!\n";
                        found = true;
                        break;
                    }

                    customerOrder.addItem(menu[i], quantity);
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Invalid Food ID!\n";
            }

            cout << "\nWhat would you like to do?\n";
            cout << "1. Add More Items\n";
            cout << "2. Generate Bill\n";
            cout << "Enter choice: ";
            cin >> choice;

        } while (choice == '1');

        if (choice == '2') {
            customerOrder.generateBill();
        }
    }

    void run() {
        int choice;

        do {
            cout << "\n====================================\n";
            cout << "             TASTECRAFT\n";
            cout << "       RESTAURANT MANAGEMENT\n";
            cout << "====================================\n";

            cout << "1. View Veg Menu\n";
            cout << "2. View Non-Veg Menu\n";
            cout << "3. Place Order\n";
            cout << "4. View Current Order\n";
            cout << "5. Modify Order\n";
            cout << "6. Remove Order Item\n";
            cout << "7. Generate Bill\n";
            cout << "8. Exit\n";

            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    displayMenu("Veg");
                    break;

                case 2:
                    displayMenu("Non-Veg");
                    break;

                case 3:
                    placeOrder();
                    break;

                case 4:
                    customerOrder.displayOrder();
                    break;

                case 5:
                    customerOrder.modifyOrder();
                    break;

                case 6:
                    customerOrder.removeOrder();
                    break;

                case 7:
                    customerOrder.generateBill();
                    break;

                case 8:
                    cout << "\nThank you for visiting TasteCraft!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Try again.\n";
            }

        } while (choice != 8);
    }
};

int main() {
    Restaurant restaurant;
    restaurant.run();

    return 0;
}