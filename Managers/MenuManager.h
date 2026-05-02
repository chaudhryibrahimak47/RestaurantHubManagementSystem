#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include "../DataStructures/HybridHashMap.h"
#include "../Models/MenuItem.h"
#include <iostream>
#include <vector>

class MenuManager {
private:
    HybridHashMap<int, MenuItem>* menuMap; // key: item ID
    int nextId;
    
public:
    MenuManager() {
        menuMap = new HybridHashMap<int, MenuItem>(20);
        nextId = 1;
    }
    
    ~MenuManager() {
        delete menuMap;
    }
    
    // add menu item
    bool addItem(string name, double price, string category, int prepTime) {
        MenuItem item(nextId, name, price, category, prepTime);
        menuMap->insert(nextId, item);
        cout << "Menu item added with ID: " << nextId << endl;
        nextId++;
        return true;
    }
    
    // search by ID
    MenuItem* searchById(int id) {
        return menuMap->search(id);
    }
    
    // filter by price range
    vector<MenuItem> filterByPriceRange(double minPrice, double maxPrice) {
        // Note: this won't work perfectly with our current implementation
        // because we hash by ID, not price. For demo purposes:
        vector<MenuItem> allItems = menuMap->getAllItems();
        vector<MenuItem> filtered;
        
        for (const auto& item : allItems) {
            if (item.price >= minPrice && item.price <= maxPrice) {
                filtered.push_back(item);
            }
        }
        
        return filtered;
    }
    
    // get all items
    vector<MenuItem> getAllItems() {
        return menuMap->getAllItems();
    }
    
    void displayAllItems() {
        vector<MenuItem> items = getAllItems();
        
        if (items.empty()) {
            cout << "No menu items available." << endl;
            return;
        }
        
        cout << "\n=== MENU ===" << endl;
        for (const auto& item : items) {
            item.display();
        }
    }
    
    void setNextId(int id) {
        nextId = id;
    }
    
    int getNextId() {
        return nextId;
    }
    
    HybridHashMap<int, MenuItem>* getMenuMap() {
        return menuMap;
    }
};

#endif

