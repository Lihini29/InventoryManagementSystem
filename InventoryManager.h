#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <map>
#include <algorithm>
#include <fstream>

// Template class for inventory management (demonstrates templates)
template<typename T>
class InventoryStats {
public:
    static T findMax(const vector<T>& items);
    static T findMin(const vector<T>& items);
};

class InventoryManager {
private:
    vector<Item*> items;  // STL vector container
    map<int, Item*> itemMap;  // STL map for quick lookup
    string filename;
    
    // Helper function for generating unique IDs
    int generateID();

public:
    InventoryManager(string file = "inventory.txt");
    ~InventoryManager();
    
    // Core functionality
    void addItem(Item* item);
    void removeItem(int itemID);
    void updateItem(int itemID);
    Item* searchByID(int itemID);
    vector<Item*> searchByName(string name);
    vector<Item*> searchByCategory(string category);
    
    // Display functions
    void displayAllItems() const;
    void displayByCategory(string category) const;
    void displayStatistics() const;
    
    // Sorting
    void sortByName();
    void sortByPrice();
    void sortByQuantity();
    
    // File operations
    void saveToFile();
    void loadFromFile();
    int importFromCSV(const string& path, int mode);
    
    // Stock management
    void updateStock(int itemID, int quantity);
    void checkLowStock(int threshold = 10) const;
    
    // Utility
    int getTotalItems() const;
    double getTotalValue() const;
    void clearInventory();
};

// Template implementation
template<typename T>
T InventoryStats<T>::findMax(const vector<T>& items) {
    if (items.empty()) {
        throw runtime_error("Cannot find max of empty vector");
    }
    return *max_element(items.begin(), items.end());
}

template<typename T>
T InventoryStats<T>::findMin(const vector<T>& items) {
    if (items.empty()) {
        throw runtime_error("Cannot find min of empty vector");
    }
    return *min_element(items.begin(), items.end());
}

#endif
