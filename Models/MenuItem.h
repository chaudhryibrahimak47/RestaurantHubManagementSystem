#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
#include <iostream>
using namespace std;

class MenuItem {
public:
    int id;
    string name;
    double price;
    string category;
    bool available;
    int prepTime; // in minutes
    
    MenuItem() : id(0), name(""), price(0.0), category(""), available(true), prepTime(0) {}
    
    MenuItem(int i, string n, double p, string c, int pt) 
        : id(i), name(n), price(p), category(c), available(true), prepTime(pt) {}
    
    void display() const {
        cout << "ID: " << id << " | " << name << " | $" << price 
             << " | " << category << " | " << prepTime << " min";
        if (!available) cout << " [UNAVAILABLE]";
        cout << endl;
    }
    
    // for sorting by price in BST
    bool operator<(const MenuItem& other) const {
        return price < other.price;
    }
    
    bool operator>(const MenuItem& other) const {
        return price > other.price;
    }
    
    bool operator==(const MenuItem& other) const {
        return id == other.id;
    }
};

#endif

