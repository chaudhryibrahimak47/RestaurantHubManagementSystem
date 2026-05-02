#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <tuple>
#include "../Models/MenuItem.h"
#include "../Models/Order.h"
#include "../Models/Customer.h"
#include "../Models/Transaction.h"
#include "../Models/Recipe.h"

using namespace std;

class FileManager {
private:
    string dataDir;
    
public:
    FileManager(string dir = "data/") : dataDir(dir) {}
    
    // save menu items
    bool saveMenu(vector<MenuItem> items, int nextId) {
        ofstream file(dataDir + "menu.dat");
        if (!file.is_open()) {
            cerr << "Error opening menu file for writing!" << endl;
            return false;
        }
        
        file << nextId << endl; // save next ID
        file << items.size() << endl;
        
        for (const auto& item : items) {
            file << item.id << "|" << item.name << "|" << item.price << "|" 
                 << item.category << "|" << item.available << "|" << item.prepTime << endl;
        }
        
        file.close();
        return true;
    }
    
    // load menu items
    bool loadMenu(vector<MenuItem>& items, int& nextId) {
        ifstream file(dataDir + "menu.dat");
        if (!file.is_open()) {
            return false; // file doesn't exist yet
        }
        
        file >> nextId;
        file.ignore();
        
        int count;
        file >> count;
        file.ignore();
        
        for (int i = 0; i < count; i++) {
            string line;
            getline(file, line);
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 6) {
                MenuItem item;
                item.id = stoi(tokens[0]);
                item.name = tokens[1];
                item.price = stod(tokens[2]);
                item.category = tokens[3];
                item.available = (tokens[4] == "1");
                item.prepTime = stoi(tokens[5]);
                items.push_back(item);
            }
        }
        
        file.close();
        return true;
    }
    
    // save orders
    bool saveOrders(vector<Order> orders, int nextId) {
        ofstream file(dataDir + "orders.dat");
        if (!file.is_open()) {
            cerr << "Error opening orders file!" << endl;
            return false;
        }
        
        file << nextId << endl;
        file << orders.size() << endl;
        
        for (const auto& order : orders) {
            file << order.orderId << "|" << order.tableNumber << "|" 
                 << (int)order.status << "|" << order.total << "|" 
                 << order.items.size() << endl;
            
            for (const auto& item : order.items) {
                file << item.menuItemId << "|" << item.itemName << "|" 
                     << item.quantity << "|" << item.price << endl;
            }
        }
        
        file.close();
        return true;
    }
    
    // load orders
    bool loadOrders(vector<Order>& orders, int& nextId) {
        ifstream file(dataDir + "orders.dat");
        if (!file.is_open()) {
            return false;
        }
        
        file >> nextId;
        file.ignore();
        
        int orderCount;
        file >> orderCount;
        file.ignore();
        
        for (int i = 0; i < orderCount; i++) {
            string line;
            getline(file, line);
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 5) {
                Order order;
                order.orderId = stoi(tokens[0]);
                order.tableNumber = stoi(tokens[1]);
                order.status = (OrderStatus)stoi(tokens[2]);
                order.total = stod(tokens[3]);
                int itemCount = stoi(tokens[4]);
                
                for (int j = 0; j < itemCount; j++) {
                    getline(file, line);
                    stringstream ss2(line);
                    vector<string> itemTokens;
                    
                    while (getline(ss2, token, '|')) {
                        itemTokens.push_back(token);
                    }
                    
                    if (itemTokens.size() >= 4) {
                        OrderItem item;
                        item.menuItemId = stoi(itemTokens[0]);
                        item.itemName = itemTokens[1];
                        item.quantity = stoi(itemTokens[2]);
                        item.price = stod(itemTokens[3]);
                        order.items.push_back(item);
                    }
                }
                
                orders.push_back(order);
            }
        }
        
        file.close();
        return true;
    }
    
    // save waitlist
    bool saveWaitlist(vector<Customer> customers) {
        ofstream file(dataDir + "waitlist.dat");
        if (!file.is_open()) {
            return false;
        }
        
        file << customers.size() << endl;
        for (const auto& customer : customers) {
            file << customer.name << "|" << customer.partySize << endl;
        }
        
        file.close();
        return true;
    }
    
    // load waitlist
    bool loadWaitlist(vector<Customer>& customers) {
        ifstream file(dataDir + "waitlist.dat");
        if (!file.is_open()) {
            return false;
        }
        
        int count;
        file >> count;
        file.ignore();
        
        for (int i = 0; i < count; i++) {
            string line;
            getline(file, line);
            
            stringstream ss(line);
            string name, partySizeStr;
            
            getline(ss, name, '|');
            getline(ss, partySizeStr);
            
            Customer customer(name, stoi(partySizeStr));
            customers.push_back(customer);
        }
        
        file.close();
        return true;
    }
    
    // save transactions
    bool saveTransactions(vector<Transaction> transactions, int nextId) {
        ofstream file(dataDir + "transactions.dat");
        if (!file.is_open()) {
            return false;
        }
        
        file << nextId << endl;
        file << transactions.size() << endl;
        
        for (const auto& trans : transactions) {
            file << trans.transactionId << "|" << trans.orderId << "|" 
                 << trans.amount << endl;
        }
        
        file.close();
        return true;
    }
    
    // load transactions
    bool loadTransactions(vector<Transaction>& transactions, int& nextId) {
        ifstream file(dataDir + "transactions.dat");
        if (!file.is_open()) {
            return false;
        }
        
        file >> nextId;
        file.ignore();
        
        int count;
        file >> count;
        file.ignore();
        
        for (int i = 0; i < count; i++) {
            string line;
            getline(file, line);
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 3) {
                Transaction trans;
                trans.transactionId = stoi(tokens[0]);
                trans.orderId = stoi(tokens[1]);
                trans.amount = stod(tokens[2]);
                transactions.push_back(trans);
            }
        }
        
        file.close();
        return true;
    }
    
    // simple recipe save (just basics - steps are hardcoded)
    bool saveRecipes(map<int, Recipe*>& recipes, int nextId) {
        ofstream file(dataDir + "recipes.dat");
        if (!file.is_open()) {
            return false;
        }
        
        file << nextId << endl;
        file << recipes.size() << endl;
        
        for (auto& pair : recipes) {
            Recipe* recipe = pair.second;
            // Only save basic info - steps are hardcoded and will be regenerated on load
            file << recipe->recipeId << "|" << recipe->menuItemId << "|" 
                 << recipe->recipeName << endl;
        }
        
        file.close();
        return true;
    }
    
    // load recipes (steps are hardcoded and regenerated)
    bool loadRecipes(map<int, Recipe*>& recipes, int& nextId) {
        ifstream file(dataDir + "recipes.dat");
        if (!file.is_open()) {
            return false;
        }
        
        // Read nextId
        string nextIdStr;
        getline(file, nextIdStr);
        if (nextIdStr.empty()) {
            file.close();
            return false;
        }
        try {
            nextId = stoi(nextIdStr);
        } catch (const invalid_argument& e) {
            file.close();
            return false;
        }
        
        // Read recipe count
        string countStr;
        getline(file, countStr);
        if (countStr.empty()) {
            file.close();
            return false;
        }
        int recipeCount;
        try {
            recipeCount = stoi(countStr);
        } catch (const invalid_argument& e) {
            file.close();
            return false;
        }
        
        // Read each recipe
        for (int i = 0; i < recipeCount; i++) {
            string line;
            getline(file, line);
            
            // Skip empty lines
            if (line.empty()) {
                continue;
            }
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(token);
            }
            
            // Recipe format: recipeId|menuItemId|recipeName
            if (tokens.size() >= 3) {
                try {
                    int recipeId = stoi(tokens[0]);
                    int menuItemId = stoi(tokens[1]);
                    string recipeName = tokens[2];
                    
                    // Trim whitespace from recipe name
                    recipeName.erase(0, recipeName.find_first_not_of(" \t"));
                    recipeName.erase(recipeName.find_last_not_of(" \t") + 1);
                    
                    // Create recipe - hardcoded steps will be initialized automatically
                    Recipe* recipe = new Recipe(recipeId, menuItemId, recipeName);
                    recipes[menuItemId] = recipe;
                } catch (const invalid_argument& e) {
                    // Skip invalid lines (shouldn't happen with new format)
                    continue;
                } catch (const out_of_range& e) {
                    // Skip lines with out of range numbers
                    continue;
                }
            }
        }
        
        file.close();
        return true;
    }
};

#endif

