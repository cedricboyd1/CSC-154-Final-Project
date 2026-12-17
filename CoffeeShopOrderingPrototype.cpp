//CoffeeShopOrderingPrototype.cpp - Prototype for coffee shop
//ordering system.
//Created by Cedric Boyd on 12/7/26


#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Structure for menu items
struct MenuItem {
    string name;
    double price;
    bool available;
};

// Structure for customer orders
struct Order {
    int orderNumber;
    string customerName;
    string drinkName;
    string size;
    string addOns;
    string instructions;
    bool ready;
};

// Coffee shop menu
vector<MenuItem> menu = {
    {"Coffee", 4.00, true},
    {"Hot Chocolate", 3.50, true},
    {"Latte", 5.00, true},
    {"Cold Brew", 5.00, true}
};

// Store customer orders
vector<Order> orders;

int nextOrderNumber = 1;

// Function to display the menu
void displayMenu() {
    cout << "\n========== CRAVEN COFFEE SHOP MENU ==========\n";

    for (int x = 0; x < menu.size(); x++) {
        cout << x + 1 << ". "
             << menu[x].name << " - $"
             << fixed << setprecision(2)
             << menu[x].price;

        if (!menu[x].available) {
            cout << " (OUT OF STOCK)";
        }

        cout << endl;
    }

    cout << "=============================================\n";
}

// Function for customers to place orders
void placeOrder() {
    string customerName;
    string size;
    string addOns;
    string instructions;
    int choice;
    int sizeChoice;

    displayMenu();

    cout << "\nEnter your name: ";
    cin >> ws;
    getline(cin, customerName);

    cout << "Select a drink by entering its number: ";
    cin >> choice;

    if (choice < 1 || choice > menu.size()) {
        cout << "Invalid menu selection.\n";
        return;
    }

    // Check item availability
    if (!menu[choice - 1].available) {
        cout << "ERROR: This drink is out of stock.\n";
        return;
    }

    // Select drink size
    cout << "\nSelect drink size:\n";
    cout << "1. Small\n";
    cout << "2. Medium\n";
    cout << "3. Large\n";
    cout << "Enter choice: ";
    cin >> sizeChoice;

    if (sizeChoice == 1) {
        size = "Small";
    }
    else if (sizeChoice == 2) {
        size = "Medium";
    }
    else if (sizeChoice == 3) {
        size = "Large";
    }
    else {
        cout << "Invalid size selection.\n";
        return;
    }

    cin.ignore();

    cout << "Enter add-ons (or None): ";
    getline(cin, addOns);

    cout << "Enter special instructions (or None): ";
    getline(cin, instructions);

    // Create customer order
    Order newOrder;

    newOrder.orderNumber = nextOrderNumber++;
    newOrder.customerName = customerName;
    newOrder.drinkName = menu[choice - 1].name;
    newOrder.size = size;
    newOrder.addOns = addOns;
    newOrder.instructions = instructions;
    newOrder.ready = false;

    orders.push_back(newOrder);

    cout << "\nYour order was successfully submitted!\n";
    cout << "Order Number: " << newOrder.orderNumber << endl;
    cout << "Drink: " << newOrder.drinkName << endl;
    cout << "Size: " << newOrder.size << endl;
    cout << "Order Status: Pending\n";
}

// Function for customers to check order status
void checkOrderStatus() {
    int orderNumber;

    cout << "\nEnter your order number: ";
    cin >> orderNumber;

    bool found = false;

    for (int i = 0; i < orders.size(); i++) {
        if (orders[i].orderNumber == orderNumber) {
            found = true;

            cout << "\n========== ORDER STATUS ==========\n";
            cout << "Order Number: " << orders[i].orderNumber << endl;
            cout << "Customer: " << orders[i].customerName << endl;
            cout << "Drink: " << orders[i].drinkName << endl;
            cout << "Size: " << orders[i].size << endl;

            if (orders[i].ready) {
                cout << "Status: READY FOR PICKUP!\n";
            }
            else {
                cout << "Status: Pending / Being Prepared\n";
            }

            cout << "==================================\n";
            break;
        }
    }

    if (!found) {
        cout << "Order number not found. Please try again.\n";
    }
}

// Function for the manager to change item availability
void managerUpdateAvailability() {
    int choice;
    int status;

    displayMenu();

    cout << "\nSelect the drink to update: ";
    cin >> choice;

    if (choice < 1 || choice > menu.size()) {
        cout << "Invalid menu selection.\n";
        return;
    }

    cout << "\n1. Mark as Available\n";
    cout << "2. Mark as Out of Stock\n";
    cout << "Enter choice: ";
    cin >> status;

    if (status == 1) {
        menu[choice - 1].available = true;
        cout << menu[choice - 1].name
             << " is now available.\n";
    }
    else if (status == 2) {
        menu[choice - 1].available = false;
        cout << menu[choice - 1].name
             << " is now OUT OF STOCK.\n";
    }
    else {
        cout << "Invalid selection.\n";
    }
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << " CAMPUS COFFEE SHOP ORDERING SYSTEM\n";
        cout << "====================================\n";

        cout << "1. View Coffee Shop Menu\n";
        cout << "2. Place Customer Order\n";
        cout << "3. Manager: Update Item Availability\n";
        cout << "4. Check Order Status\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayMenu();
                break;

            case 2:
                placeOrder();
                break;

            case 3:
                managerUpdateAvailability();
                break;

            case 4:
                checkOrderStatus();
                break;

            case 5:
                cout << "\nThank you for visiting "
                     << "Campus Coffee Shop!\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
