#include "InventoryManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>

namespace {
string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) {
        end--;
    }
    return s.substr(start, end - start);
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

vector<string> splitCSVLine(const string& line) {
    vector<string> fields;
    string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                current.push_back('"');
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == ',' && !inQuotes) {
            fields.push_back(trim(current));
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    fields.push_back(trim(current));
    return fields;
}
}  // namespace

InventoryManager::InventoryManager(string file) : filename(file) {
    loadFromFile();
}

InventoryManager::~InventoryManager() {
    // Clean up dynamically allocated memory
    for (auto item : items) {
        delete item;
    }
    items.clear();
    itemMap.clear();
}

int InventoryManager::generateID() {
    if (items.empty()) {
        return 1001;
    }
    
    int maxID = 1000;
    for (const auto& item : items) {
        if (item->getItemID() > maxID) {
            maxID = item->getItemID();
        }
    }
    return maxID + 1;
}

void InventoryManager::addItem(Item* item) {
    if (item == nullptr) {
        throw invalid_argument("Cannot add null item!");
    }
    
    // Check if ID already exists
    if (itemMap.find(item->getItemID()) != itemMap.end()) {
        throw runtime_error("Item with this ID already exists!");
    }
    
    items.push_back(item);
    itemMap[item->getItemID()] = item;
    cout << "\n✓ Item added successfully! ID: " << item->getItemID() << endl;
}

void InventoryManager::removeItem(int itemID) {
    auto it = itemMap.find(itemID);
    if (it == itemMap.end()) {
        throw runtime_error("Item not found!");
    }
    
    // Remove from vector
    auto vecIt = find_if(items.begin(), items.end(),
        [itemID](Item* item) { return item->getItemID() == itemID; });
    
    if (vecIt != items.end()) {
        delete *vecIt;  // Free memory
        items.erase(vecIt);
    }
    
    // Remove from map
    itemMap.erase(it);
    cout << "\n✓ Item removed successfully!" << endl;
}

void InventoryManager::updateItem(int itemID) {
    Item* item = searchByID(itemID);
    if (item == nullptr) {
        throw runtime_error("Item not found!");
    }
    
    cout << "\n=== Update Item ===\n";
    cout << "Current details:\n";
    item->display();
    
    string newName;
    double newPrice;
    int newQty;
    
    cout << "\nEnter new name (or press Enter to keep current): ";
    cin.ignore();
    getline(cin, newName);
    if (!newName.empty()) {
        item->setItemName(newName);
    }
    
    cout << "Enter new price (or -1 to keep current): $";
    cin >> newPrice;
    if (newPrice >= 0) {
        item->setPrice(newPrice);
    }
    
    cout << "Enter new quantity (or -1 to keep current): ";
    cin >> newQty;
    if (newQty >= 0) {
        item->setQuantity(newQty);
    }
    
    cout << "\n✓ Item updated successfully!" << endl;
}

Item* InventoryManager::searchByID(int itemID) {
    auto it = itemMap.find(itemID);
    if (it != itemMap.end()) {
        return it->second;
    }
    return nullptr;
}

vector<Item*> InventoryManager::searchByName(string name) {
    vector<Item*> results;
    
    // Convert search term to lowercase
    transform(name.begin(), name.end(), name.begin(), ::tolower);
    
    for (auto item : items) {
        string itemName = item->getItemName();
        transform(itemName.begin(), itemName.end(), itemName.begin(), ::tolower);
        
        if (itemName.find(name) != string::npos) {
            results.push_back(item);
        }
    }
    
    return results;
}

vector<Item*> InventoryManager::searchByCategory(string category) {
    vector<Item*> results;
    
    for (auto item : items) {
        if (item->getCategory() == category) {
            results.push_back(item);
        }
    }
    
    return results;
}

void InventoryManager::displayAllItems() const {
    if (items.empty()) {
        cout << "\nNo items in inventory!\n";
        return;
    }
    
    cout << "\n" << string(100, '=') << endl;
    cout << "                          INVENTORY LIST" << endl;
    cout << string(100, '=') << endl;
    
    cout << left << setw(8) << "ID" 
         << setw(20) << "Name" 
         << setw(12) << "Category"
         << setw(12) << "Price"
         << setw(10) << "Quantity"
         << setw(12) << "Total Value" << endl;
    cout << string(100, '-') << endl;
    
    for (const auto& item : items) {
        item->display();
    }
    
    cout << string(100, '=') << endl;
    cout << "Total Items: " << items.size() << endl;
    cout << "Total Inventory Value: $" << fixed << setprecision(2) 
         << getTotalValue() << endl;
    cout << string(100, '=') << endl;
}

void InventoryManager::displayByCategory(string category) const {
    cout << "\n=== Items in Category: " << category << " ===\n";
    
    bool found = false;
    for (const auto& item : items) {
        if (item->getCategory() == category) {
            item->display();
            found = true;
        }
    }
    
    if (!found) {
        cout << "No items found in this category.\n";
    }
}

void InventoryManager::displayStatistics() const {
    if (items.empty()) {
        cout << "\nNo items to display statistics.\n";
        return;
    }
    
    cout << "\n" << string(60, '=') << endl;
    cout << "              INVENTORY STATISTICS" << endl;
    cout << string(60, '=') << endl;
    
    cout << "Total Items: " << items.size() << endl;
    cout << "Total Inventory Value: $" << fixed << setprecision(2) 
         << getTotalValue() << endl;
    
    // Find most expensive item
    Item* maxPriceItem = items[0];
    for (auto item : items) {
        if (item->getPrice() > maxPriceItem->getPrice()) {
            maxPriceItem = item;
        }
    }
    cout << "\nMost Expensive Item: " << maxPriceItem->getItemName() 
         << " ($" << maxPriceItem->getPrice() << ")" << endl;
    
    // Calculate average price
    double avgPrice = 0;
    for (auto item : items) {
        avgPrice += item->getPrice();
    }
    avgPrice /= items.size();
    cout << "Average Item Price: $" << avgPrice << endl;
    
    // Category breakdown
    map<string, int> categoryCount;
    for (auto item : items) {
        categoryCount[item->getCategory()]++;
    }
    
    cout << "\nCategory Breakdown:\n";
    for (const auto& pair : categoryCount) {
        cout << "  " << pair.first << ": " << pair.second << " items\n";
    }
    
    cout << string(60, '=') << endl;
}

void InventoryManager::sortByName() {
    sort(items.begin(), items.end(),
        [](Item* a, Item* b) { return a->getItemName() < b->getItemName(); });
    cout << "\n✓ Items sorted by name.\n";
}

void InventoryManager::sortByPrice() {
    sort(items.begin(), items.end(),
        [](Item* a, Item* b) { return a->getPrice() < b->getPrice(); });
    cout << "\n✓ Items sorted by price.\n";
}

void InventoryManager::sortByQuantity() {
    sort(items.begin(), items.end(),
        [](Item* a, Item* b) { return a->getQuantity() < b->getQuantity(); });
    cout << "\n✓ Items sorted by quantity.\n";
}

void InventoryManager::saveToFile() {
    ofstream file(filename);
    
    if (!file.is_open()) {
        throw runtime_error("Unable to open file for writing!");
    }
    
    for (const auto& item : items) {
        file << item->getItemID() << "|"
             << item->getItemName() << "|"
             << item->getPrice() << "|"
             << item->getQuantity() << "|"
             << item->getCategory() << "\n";
    }
    
    file.close();
    cout << "\n✓ Inventory saved to file successfully!\n";
}

void InventoryManager::loadFromFile() {
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "No existing inventory file found. Starting fresh.\n";
        return;
    }
    
    string line;
    int count = 0;
    
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, priceStr, qtyStr, category;
        
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, priceStr, '|');
        getline(ss, qtyStr, '|');
        getline(ss, category, '|');
        
        try {
            int id = stoi(idStr);
            double price = stod(priceStr);
            int qty = stoi(qtyStr);
            
            Item* item = new Item(id, name, price, qty, category);
            items.push_back(item);
            itemMap[id] = item;
            count++;
        } catch (...) {
            cout << "Error loading item from file.\n";
        }
    }
    
    file.close();
    cout << "✓ Loaded " << count << " items from file.\n";
}

int InventoryManager::importFromCSV(const string& path, int mode) {
    ifstream file(path);
    if (!file.is_open()) {
        throw runtime_error("Unable to open CSV file!");
    }

    string line;
    int added = 0;
    int updated = 0;
    int skipped = 0;
    int errors = 0;
    bool firstLine = true;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        vector<string> fields = splitCSVLine(line);
        if (firstLine) {
            firstLine = false;
            if (!fields.empty()) {
                string f0 = toLower(trim(fields[0]));
                if (f0 == "id" || f0 == "itemid") {
                    continue;
                }
            }
        }

        if (fields.size() < 5) {
            errors++;
            continue;
        }

        string idStr = trim(fields[0]);
        string name = trim(fields[1]);
        string priceStr = trim(fields[2]);
        string qtyStr = trim(fields[3]);
        string category = trim(fields[4]);

        try {
            int id = -1;
            if (!idStr.empty()) {
                id = stoi(idStr);
            }
            double price = stod(priceStr);
            int qty = stoi(qtyStr);

            if (mode == 1) {  // add only
                if (id < 0) {
                    id = generateID();
                }
                if (itemMap.find(id) != itemMap.end()) {
                    skipped++;
                    continue;
                }
                Item* item = new Item(id, name, price, qty, category);
                items.push_back(item);
                itemMap[id] = item;
                added++;
            } else if (mode == 2) {  // update only
                if (id < 0) {
                    skipped++;
                    continue;
                }
                auto it = itemMap.find(id);
                if (it == itemMap.end()) {
                    skipped++;
                    continue;
                }
                Item* item = it->second;
                item->setItemName(name);
                item->setPrice(price);
                item->setQuantity(qty);
                item->setCategory(category);
                updated++;
            } else {  // upsert
                if (id < 0) {
                    id = generateID();
                }
                auto it = itemMap.find(id);
                if (it == itemMap.end()) {
                    Item* item = new Item(id, name, price, qty, category);
                    items.push_back(item);
                    itemMap[id] = item;
                    added++;
                } else {
                    Item* item = it->second;
                    item->setItemName(name);
                    item->setPrice(price);
                    item->setQuantity(qty);
                    item->setCategory(category);
                    updated++;
                }
            }
        } catch (...) {
            errors++;
        }
    }

    file.close();
    cout << "\n✓ CSV import complete.\n";
    cout << "Added: " << added << ", Updated: " << updated
         << ", Skipped: " << skipped << ", Errors: " << errors << "\n";
    return added + updated;
}

void InventoryManager::updateStock(int itemID, int quantity) {
    Item* item = searchByID(itemID);
    if (item == nullptr) {
        throw runtime_error("Item not found!");
    }
    
    int newQty = item->getQuantity() + quantity;
    if (newQty < 0) {
        throw runtime_error("Cannot reduce stock below zero!");
    }
    
    item->setQuantity(newQty);
    
    if (quantity > 0) {
        cout << "\n✓ Stock added. New quantity: " << newQty << endl;
    } else {
        cout << "\n✓ Stock reduced. New quantity: " << newQty << endl;
    }
}

void InventoryManager::checkLowStock(int threshold) const {
    cout << "\n=== Low Stock Alert (Threshold: " << threshold << ") ===\n";
    
    bool found = false;
    for (const auto& item : items) {
        if (item->getQuantity() < threshold) {
            cout << "⚠ " << item->getItemName() 
                 << " (ID: " << item->getItemID() 
                 << ") - Quantity: " << item->getQuantity() << endl;
            found = true;
        }
    }
    
    if (!found) {
        cout << "All items are well stocked!\n";
    }
}

int InventoryManager::getTotalItems() const {
    return items.size();
}

double InventoryManager::getTotalValue() const {
    double total = 0;
    for (const auto& item : items) {
        total += item->calculateValue();
    }
    return total;
}

void InventoryManager::clearInventory() {
    for (auto item : items) {
        delete item;
    }
    items.clear();
    itemMap.clear();
    cout << "\n✓ Inventory cleared!\n";
}
