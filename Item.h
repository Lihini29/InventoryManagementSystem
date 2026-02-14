#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>
using namespace std;

// Base class for inventory items
class Item {
protected:
    int itemID;
    string itemName;
    double price;
    int quantity;
    string category;

public:
    // Constructors
    Item();
    Item(int id, string name, double p, int qty, string cat);
    
    // Virtual destructor for proper cleanup
    virtual ~Item();
    
    // Getters
    int getItemID() const;
    string getItemName() const;
    double getPrice() const;
    int getQuantity() const;
    string getCategory() const;
    
    // Setters
    void setItemID(int id);
    void setItemName(string name);
    void setPrice(double p);
    void setQuantity(int qty);
    void setCategory(string cat);
    
    // Virtual function for polymorphism
    virtual void display() const;
    virtual double calculateValue() const;
    
    // Operator overloading
    bool operator==(const Item& other) const;
    bool operator<(const Item& other) const;
    friend ostream& operator<<(ostream& out, const Item& item);
};

// Derived class for Electronics
class Electronics : public Item {
private:
    int warrantyMonths;
    string brand;

public:
    Electronics();
    Electronics(int id, string name, double p, int qty, string cat, 
                int warranty, string b);
    
    int getWarrantyMonths() const;
    string getBrand() const;
    void setWarrantyMonths(int months);
    void setBrand(string b);
    
    void display() const override;
    double calculateValue() const override;
};

// Derived class for Groceries
class Groceries : public Item {
private:
    string expiryDate;
    bool isPerishable;

public:
    Groceries();
    Groceries(int id, string name, double p, int qty, string cat,
              string expiry, bool perishable);
    
    string getExpiryDate() const;
    bool getIsPerishable() const;
    void setExpiryDate(string date);
    void setIsPerishable(bool perishable);
    
    void display() const override;
    double calculateValue() const override;
};

#endif
