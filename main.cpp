#include "InventoryManager.h"
#include <iostream>
#include <limits>
#include <thread>
#include <chrono>

using namespace std;

// Function prototypes
void displayMenu();
void addItemMenu(InventoryManager& manager);
void removeItemMenu(InventoryManager& manager);
void searchMenu(InventoryManager& manager);
void updateMenu(InventoryManager& manager);
void sortMenu(InventoryManager& manager);
void stockMenu(InventoryManager& manager);
void importCsvMenu(InventoryManager& manager);
void clearScreen();
void pause();

int main() {
    InventoryManager manager("inventory.txt");
    // Auto-refresh stock from the sample CSV on startup (upsert by ID).
    try {
        manager.importFromCSV("sample_inventory.csv", 3);
    } catch (const exception& e) {
        cout << "\n⚠ Startup stock update skipped: " << e.what() << endl;
    }
    
    int choice;
    bool running = true;
    
    cout << "\n";
    cout << "╔════════════════════════════════════════════════════════╗\n";
    cout << "║                                                        ║\n";
    cout << "║     INVENTORY MANAGEMENT SYSTEM                        ║\n";
    cout << "║     CSP3341 - Programming Languages & Paradigms        ║\n";
    cout << "║     Lihini Mahawedage                                  ║\n";
    cout << "║                                                        ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    cout << endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));
    
    while (running) {
        displayMenu();
        cout << "Enter your choice: ";
        
        // Input validation
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n✗ Invalid input! Please enter a number.\n";
            pause();
            continue;
        }
        
        try {
            switch (choice) {
                case 1:
                    addItemMenu(manager);
                    break;  
                case 2:
                    manager.displayAllItems();
                    pause();
                    break;
                case 3:
                    searchMenu(manager);
                    break; 
                case 4:
                    updateMenu(manager);
                    break;
                case 5:
                    removeItemMenu(manager);
                    break;
                case 6:
                    sortMenu(manager);
                    manager.displayAllItems();
                    pause();
                    break; 
                case 7:
                    stockMenu(manager);
                    break; 
                case 8: {
                    int threshold;
                    cout << "\nEnter low stock threshold: ";
                    cin >> threshold;
                    manager.checkLowStock(threshold);
                    pause();
                    break;
                }    
                case 9:
                    manager.displayStatistics();
                    pause();
                    break;                 
                case 10:
                    manager.saveToFile();
                    pause();
                    break;
                    
                case 11:
                    cout << "\nAre you sure you want to exit? (y/n): ";
                    char confirm;
                    cin >> confirm;
                    if (confirm == 'y' || confirm == 'Y') {
                        // Persist latest stock to file on exit.
                        manager.saveToFile();
                        cout << "\n✓ Thank you for using the Inventory Management System!\n";
                        running = false;
                    }
                    break;
                    
                case 12:
                    importCsvMenu(manager);
                    break;
                    
                default:
                    cout << "\n✗ Invalid choice! Please select 1-12.\n";
                    pause();
            }
        } catch (const exception& e) {
            cout << "\n✗ Error: " << e.what() << endl;
            pause();
        }
    }
    
    return 0;
}

void displayMenu() {
    clearScreen();
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                    MAIN MENU                           ║\n";
    cout << "╠════════════════════════════════════════════════════════╣\n";
    cout << "║  1. Add New Item                                       ║\n";
    cout << "║  2. Display All Items                                  ║\n";
    cout << "║  3. Search Items                                       ║\n";
    cout << "║  4. Update Item                                        ║\n";
    cout << "║  5. Remove Item                                        ║\n";
    cout << "║  6. Sort Items                                         ║\n";
    cout << "║  7. Update Stock                                       ║\n";
    cout << "║  8. Check Low Stock                                    ║\n";
    cout << "║  9. View Statistics                                    ║\n";
    cout << "║ 10. Save to File                                       ║\n";
    cout << "║ 11. Exit                                               ║\n";
    cout << "║ 12. Import from CSV                                   ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    cout << endl;
}

void addItemMenu(InventoryManager& manager) {
    cout << "\n=== Add New Item ===\n";
    cout << "Select item type:\n";
    cout << "1. General Item\n";
    cout << "2. Electronics\n";
    cout << "3. Groceries\n";
    cout << "Choice: ";
    
    int type;
    cin >> type;
    
    int id = 1001 + manager.getTotalItems();
    string name, category;
    double price;
    int quantity;
    
    cin.ignore();
    cout << "\nEnter item name: ";
    getline(cin, name);
    
    cout << "Enter category: ";
    getline(cin, category);
    
    cout << "Enter price: $";
    cin >> price;
    
    cout << "Enter quantity: ";
    cin >> quantity;
    
    Item* newItem = nullptr;
    
    try {
        if (type == 1) {
            newItem = new Item(id, name, price, quantity, category);
        } 
        else if (type == 2) {
            string brand;
            int warranty;
            
            cin.ignore();
            cout << "Enter brand: ";
            getline(cin, brand);
            
            cout << "Enter warranty (months): ";
            cin >> warranty;
            
            newItem = new Electronics(id, name, price, quantity, category, warranty, brand);
        }
        else if (type == 3) {
            string expiry;
            char perishable;
            
            cin.ignore();
            cout << "Enter expiry date (DD/MM/YYYY): ";
            getline(cin, expiry);
            
            cout << "Is perishable? (y/n): ";
            cin >> perishable;
            
            newItem = new Groceries(id, name, price, quantity, category, 
                                   expiry, perishable == 'y' || perishable == 'Y');
        }
        else {
            cout << "\n✗ Invalid item type!\n";
            pause();
            return;
        }
        
        manager.addItem(newItem);
        pause();
        
    } catch (const exception& e) {
        if (newItem != nullptr) {
            delete newItem;
        }
        throw;
    }
}

void removeItemMenu(InventoryManager& manager) {
    cout << "\n=== Remove Item ===\n";
    cout << "Enter Item ID to remove: ";
    int id;
    cin >> id;
    
    cout << "Are you sure you want to remove this item? (y/n): ";
    char confirm;
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        manager.removeItem(id);
    } else {
        cout << "\nOperation cancelled.\n";
    }
    pause();
}

void searchMenu(InventoryManager& manager) {
    cout << "\n=== Search Items ===\n";
    cout << "1. Search by ID\n";
    cout << "2. Search by Name\n";
    cout << "3. Search by Category\n";
    cout << "Choice: ";
    
    int choice;
    cin >> choice;
    
    if (choice == 1) {
        int id;
        cout << "Enter Item ID: ";
        cin >> id;
        
        Item* item = manager.searchByID(id);
        if (item != nullptr) {
            cout << "\nItem found:\n";
            item->display();
        } else {
            cout << "\n✗ Item not found!\n";
        }
    }
    else if (choice == 2) {
        string name;
        cout << "Enter item name: ";
        cin.ignore();
        getline(cin, name);
        
        vector<Item*> results = manager.searchByName(name);
        if (results.empty()) {
            cout << "\n✗ No items found!\n";
        } else {
            cout << "\nFound " << results.size() << " item(s):\n";
            for (auto item : results) {
                item->display();
            }
        }
    }
    else if (choice == 3) {
        string category;
        cout << "Enter category: ";
        cin.ignore();
        getline(cin, category);
        
        manager.displayByCategory(category);
    }
    
    pause();
}

void updateMenu(InventoryManager& manager) {
    cout << "\n=== Update Item ===\n";
    cout << "Enter Item ID to update: ";
    int id;
    cin >> id;
    
    manager.updateItem(id);
    pause();
}

void sortMenu(InventoryManager& manager) {
    cout << "\n=== Sort Items ===\n";
    cout << "1. Sort by Name\n";
    cout << "2. Sort by Price\n";
    cout << "3. Sort by Quantity\n";
    cout << "Choice: ";
    
    int choice;
    cin >> choice;
    
    switch (choice) {
        case 1:
            manager.sortByName();
            break;
        case 2:
            manager.sortByPrice();
            break;
        case 3:
            manager.sortByQuantity();
            break;
        default:
            cout << "\n✗ Invalid choice!\n";
    }
}

void stockMenu(InventoryManager& manager) {
    cout << "\n=== Update Stock ===\n";
    cout << "Enter Item ID: ";
    int id;
    cin >> id;
    
    cout << "Enter quantity to add (negative to reduce): ";
    int qty;
    cin >> qty;
    
    manager.updateStock(id, qty);
    pause();
}

void importCsvMenu(InventoryManager& manager) {
    cout << "\n=== Import Inventory from CSV ===\n";
    cout << "CSV format: id,name,price,quantity,category\n";
    cout << "Enter CSV path (default: sample_inventory.csv): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string path;
    getline(cin, path);
    if (path.empty()) {
        path = "sample_inventory.csv";
    }
    
    cout << "\nChoose import mode:\n";
    cout << "1. Add only (skip existing IDs)\n";
    cout << "2. Update only (skip missing IDs)\n";
    cout << "3. Add or Update (upsert)\n";
    cout << "Choice: ";
    int mode = 3;
    cin >> mode;
    if (mode < 1 || mode > 3) {
        cout << "\n✗ Invalid choice! Defaulting to Add or Update.\n";
        mode = 3;
    }
    
    manager.importFromCSV(path, mode);
    pause();
}

void clearScreen() {
    // Platform-independent screen clearing
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
