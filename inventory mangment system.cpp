#include <iostream>
#include <string>
using namespace std;

class Item {
private:
    string name;
    int qty;
    double price;

public:
    Item() {
        name = "";
        qty = 0;
        price = 0;
    }

    void set(string n, int q, double p) {
        name = n;
        qty = q;
        price = p;
    }

    string getName() {
        return name;
    }

    int getQty() {
        return qty;
    }

    double total() {
        return qty * price;
    }

    int update(int change) {
        if (qty + change < 0) {
            return 0;
        }
        qty = qty + change;
        return 1;
    }

    void show() {
        cout << "Item: " << name << " | Qty: " << qty << " | Price: " << price
            << " EGP | Total: " << total() << " EGP" << endl;
    }
};

int find(Item items[], int count, string name) {
    for (int i = 0; i < count; i++) {
        if (items[i].getName() == name) {
            return i;
        }
    }
    return -1;
}

int main() {
    Item items[30];
    int count = 0;
    int choice;

    cout << "=== Inventory Management System ===" << endl;
    cout << "1. Add Item" << endl;
    cout << "2. Remove Item" << endl;
    cout << "3. Update Quantity" << endl;
    cout << "4. Search Item" << endl;
    cout << "5. Display Inventory" << endl;
    cout << "6. Exit" << endl;

    while (true) {
        cout << "Choose an option: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Program ended." << endl;
            return 0;
        }

        if (choice == 1) {
            string name;
            int qty;
            double price;
            cout << "Enter item name: ";
            cin >> name;
            cout << "Enter quantity: ";
            if (!(cin >> qty)) {
                cout << "Invalid input. Program ended." << endl;
                return 0;
            }
            cout << "Enter unit price: ";
            if (!(cin >> price)) {
                cout << "Invalid input. Program ended." << endl;
                return 0;
            }

            if (qty < 0 || price < 0) {
                cout << "Quantity and price cannot be negative." << endl;
            }
            else if (count >= 30) {
                cout << "Inventory is full." << endl;
            }
            else if (find(items, count, name) != -1) {
                cout << "Item already exists." << endl;
            }
            else {
                items[count].set(name, qty, price);
                count++;
                cout << "Item \"" << name << "\" added." << endl;
            }
        }
        else if (choice == 2) {
            string name;
            cout << "Enter item name: ";
            cin >> name;

            int i = find(items, count, name);
            if (i == -1) {
                cout << "Item not found." << endl;
            }
            else {
                for (int j = i; j < count - 1; j++) {
                    items[j] = items[j + 1];
                }
                count--;
                items[count] = Item();
                cout << "Item \"" << name << "\" removed." << endl;
            }
        }
        else if (choice == 3) {
            string name;
            int change;
            cout << "Enter item name: ";
            cin >> name;

            int i = find(items, count, name);
            if (i == -1) {
                cout << "Item not found." << endl;
            }
            else {
                cout << "Enter quantity change: ";
                if (!(cin >> change)) {
                    cout << "Invalid input. Program ended." << endl;
                    return 0;
                }
                if (items[i].update(change) == 1) {
                    cout << "Updated quantity: " << items[i].getQty() << endl;
                }
                else {
                    cout << "Error: quantity cannot go below 0. Current quantity: " << items[i].getQty() << endl;
                }
            }
        }
        else if (choice == 4) {
            string name;
            cout << "Enter item name: ";
            cin >> name;

            int i = find(items, count, name);
            if (i == -1) {
                cout << "Item not found." << endl;
            }
            else {
                items[i].show();
            }
        }
        else if (choice == 5) {
            double sum = 0;
            if (count == 0) {
                cout << "Inventory is empty." << endl;
            }
            for (int i = 0; i < count; i++) {
                items[i].show();
                sum = sum + items[i].total();
            }
            cout << "Total inventory value: " << sum << " EGP" << endl;
        }
        else if (choice == 6) {
            cout << "Goodbye!" << endl;
            return 0;
        }
        else {
            cout << "Invalid option." << endl;
        }
    }
    return 0;
}