 #include <iostream>
#include <vector>
#include <string>
#include <fstream> // Required for file handling

using namespace std;

class Product {
private:
    int id;
    string name;
    int quantity;
    double price;

public:
    Product(int p_id, string p_name, int p_qty, double p_price)
        : id(p_id), name(p_name), quantity(p_qty), price(p_price) {}

    void display() const {
        cout << "ID: " << id << " | Name: " << name
             << " | Qty: " << quantity << " | Price: ksh: " << price;
        if (quantity < 5) cout << " [!!! LOW STOCK !!!]";
        cout << endl;
    }

    // Helper method to format data for the text file
    string toFileString() const {
        return to_string(id) + " " + name + " " + to_string(quantity) + " " + to_string(price);
    }

    int getId() const { return id; }
    void sell(int amount) {
        if (amount <= quantity) quantity -= amount;
        else cout << "Error: Insufficient stock.\n";
    }
};

// Writes the current vector of products to inventory.txt
void saveInventory(const vector<Product>& inventory) {
    ofstream outFile("inventory.txt");
    if (!outFile) {
        cout << "Error: Could not save data.\n";
        return;
    }
    for (const auto& item : inventory) {
        outFile << item.toFileString() << endl;
    }
    outFile.close();
}

// Reads data from inventory.txt and populates the vector
void loadInventory(vector<Product>& inventory) {
    ifstream inFile("inventory.txt");
    if (!inFile) return; // If file doesn't exist, start with empty list

    int id, qty;
    string name;
    double price;
    while (inFile >> id >> name >> qty >> price) {
        inventory.push_back(Product(id, name, qty, price));
    }
    inFile.close();
}

int main() {
    vector<Product> inventory;
    loadInventory(inventory); // Step 1: Load data from disk

    int choice;
    do {
        cout << "\n--- Shop Manager ---\n";
        cout << "1. Add Item\n2. View Inventory\n3. Sell Item\n4. Save and Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, qty; string name; double price;
            cout << "Enter ID, Name, Qty, Price: ";
            cin >> id >> name >> qty >> price;
            inventory.push_back(Product(id, name, qty, price));
        }
        else if (choice == 2) {
            cout << "\nCurrent Stock:\n";
            for (const auto& item : inventory) item.display();
        }
        else if (choice == 3) {
            int sid, sqty;
            cout << "Enter Product ID and Qty to sell: ";
            cin >> sid >> sqty;
            for (auto& item : inventory) {
                if (item.getId() == sid) item.sell(sqty);
            }
        }
    } while (choice != 4);

    saveInventory(inventory); // Step 2: Save data before quitting
    cout << "Inventory saved to inventory.txt. Goodbye!\n";

    return 0;
}
