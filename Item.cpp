#include "Item.h"
#include <iomanip>

// Item Base Class Implementation

Item::Item() : itemID(0), itemName(""), price(0.0), quantity(0), category("") {}

Item::Item(int id, string name, double p, int qty, string cat)
    : itemID(id), itemName(name), price(p), quantity(qty), category(cat) {}

Item::~Item() {
    // Base class destructor
}

// Getters
int Item::getItemID() const { return itemID; }
string Item::getItemName() const { return itemName; }
double Item::getPrice() const { return price; }
int Item::getQuantity() const { return quantity; }
string Item::getCategory() const { return category; }

// Setters
void Item::setItemID(int id) { itemID = id; }
void Item::setItemName(string name) { itemName = name; }
void Item::setPrice(double p) { 
    if (p < 0) {
        throw invalid_argument("Price cannot be negative!");
    }
    price = p; 
}
void Item::setQuantity(int qty) { 
    if (qty < 0) {
        throw invalid_argument("Quantity cannot be negative!");
    }
    quantity = qty; 
}
void Item::setCategory(string cat) { category = cat; }

// Virtual functions
void Item::display() const {
    cout << left << setw(8) << itemID 
         << setw(20) << itemName 
         << setw(12) << category
         << "$" << setw(10) << fixed << setprecision(2) << price 
         << setw(10) << quantity 
         << "$" << setw(10) << calculateValue() << endl;
}

double Item::calculateValue() const {
    return price * quantity;
}

// Operator overloading
bool Item::operator==(const Item& other) const {
    return this->itemID == other.itemID;
}

bool Item::operator<(const Item& other) const {
    return this->itemName < other.itemName;
}

ostream& operator<<(ostream& out, const Item& item) {
    out << "ID: " << item.itemID << ", Name: " << item.itemName 
        << ", Price: $" << item.price << ", Qty: " << item.quantity;
    return out;
}

// Electronics Class Implementation

Electronics::Electronics() : Item(), warrantyMonths(0), brand("") {}

Electronics::Electronics(int id, string name, double p, int qty, string cat,
                         int warranty, string b)
    : Item(id, name, p, qty, cat), warrantyMonths(warranty), brand(b) {}

int Electronics::getWarrantyMonths() const { return warrantyMonths; }
string Electronics::getBrand() const { return brand; }
void Electronics::setWarrantyMonths(int months) { warrantyMonths = months; }
void Electronics::setBrand(string b) { brand = b; }

void Electronics::display() const {
    cout << left << setw(8) << itemID 
         << setw(20) << itemName 
         << setw(12) << category
         << "$" << setw(10) << fixed << setprecision(2) << price 
         << setw(10) << quantity 
         << "$" << setw(10) << calculateValue() 
         << setw(15) << brand
         << warrantyMonths << " months" << endl;
}

double Electronics::calculateValue() const {
    // Electronics with warranty have 5% higher value
    double baseValue = price * quantity;
    if (warrantyMonths > 0) {
        return baseValue * 1.05;
    }
    return baseValue;
}

// Groceries Class Implementation

Groceries::Groceries() : Item(), expiryDate(""), isPerishable(false) {}

Groceries::Groceries(int id, string name, double p, int qty, string cat,
                     string expiry, bool perishable)
    : Item(id, name, p, qty, cat), expiryDate(expiry), isPerishable(perishable) {}

string Groceries::getExpiryDate() const { return expiryDate; }
bool Groceries::getIsPerishable() const { return isPerishable; }
void Groceries::setExpiryDate(string date) { expiryDate = date; }
void Groceries::setIsPerishable(bool perishable) { isPerishable = perishable; }

void Groceries::display() const {
    cout << left << setw(8) << itemID 
         << setw(20) << itemName 
         << setw(12) << category
         << "$" << setw(10) << fixed << setprecision(2) << price 
         << setw(10) << quantity 
         << "$" << setw(10) << calculateValue() 
         << setw(15) << expiryDate
         << (isPerishable ? "Perishable" : "Non-Perishable") << endl;
}

double Groceries::calculateValue() const {
    // Perishable items have 10% lower value due to risk
    double baseValue = price * quantity;
    if (isPerishable) {
        return baseValue * 0.90;
    }
    return baseValue;
}
