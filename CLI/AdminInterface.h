#ifndef ADMININTERFACE_H
#define ADMININTERFACE_H

#include <iostream>
#include <limits>
#include "../Managers/MenuManager.h"
#include "../Managers/RecipeManager.h"
#include "../Managers/OrderManager.h"
#include "../Managers/TransactionManager.h"

using namespace std;

class AdminInterface {
private:
    MenuManager* menuManager;
    RecipeManager* recipeManager;
    OrderManager* orderManager;
    TransactionManager* transactionManager;
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    AdminInterface(MenuManager* mm, RecipeManager* rm, OrderManager* om, TransactionManager* tm) 
        : menuManager(mm), recipeManager(rm), orderManager(om), transactionManager(tm) {}
    
    void run() {
        int choice;
        
        while (true) {
            cout << "\n=== ADMIN DASHBOARD ===" << endl;
            cout << "1. Menu Management" << endl;
            cout << "2. Recipe Management" << endl;
            cout << "3. View Reports" << endl;
            cout << "4. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    menuManagement();
                    break;
                case 2:
                    recipeManagement();
                    break;
                case 3:
                    viewReports();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
private:
    void menuManagement() {
        int choice;
        
        while (true) {
            cout << "\n=== MENU MANAGEMENT ===" << endl;
            cout << "1. Add Menu Item" << endl;
            cout << "2. Search Item by ID" << endl;
            cout << "3. Filter by Price Range" << endl;
            cout << "4. View All Items" << endl;
            cout << "5. Back" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    addMenuItem();
                    break;
                case 2:
                    searchMenuItem();
                    break;
                case 3:
                    filterByPrice();
                    break;
                case 4:
                    menuManager->displayAllItems();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void addMenuItem() {
        string name, category;
        double price;
        int prepTime;
        
        clearInput();
        cout << "Enter item name: ";
        getline(cin, name);
        
        cout << "Enter price: $";
        cin >> price;
        
        clearInput();
        cout << "Enter category: ";
        getline(cin, category);
        
        cout << "Enter prep time (minutes): ";
        cin >> prepTime;
        
        menuManager->addItem(name, price, category, prepTime);
    }
    
    void searchMenuItem() {
        int id;
        cout << "Enter item ID: ";
        cin >> id;
        
        MenuItem* item = menuManager->searchById(id);
        if (item) {
            item->display();
        } else {
            cout << "Item not found!" << endl;
        }
    }
    
    void filterByPrice() {
        double minPrice, maxPrice;
        
        cout << "Enter minimum price: $";
        cin >> minPrice;
        
        cout << "Enter maximum price: $";
        cin >> maxPrice;
        
        vector<MenuItem> items = menuManager->filterByPriceRange(minPrice, maxPrice);
        
        if (items.empty()) {
            cout << "No items in this price range." << endl;
        } else {
            cout << "\n=== FILTERED ITEMS ===" << endl;
            for (const auto& item : items) {
                item.display();
            }
        }
    }
    
    void recipeManagement() {
        int choice;
        
        while (true) {
            cout << "\n=== RECIPE MANAGEMENT ===" << endl;
            cout << "1. Create Recipe" << endl;
            cout << "2. View Recipe Workflow" << endl;
            cout << "3. View All Recipes" << endl;
            cout << "4. Back" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    createRecipe();
                    break;
                case 2:
                    viewWorkflow();
                    break;
                case 3:
                    recipeManager->displayAllRecipes();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void createRecipe() {
        int menuItemId;
        string recipeName;
        
        cout << "Enter menu item ID: ";
        cin >> menuItemId;
        
        clearInput();
        cout << "Enter recipe name: ";
        getline(cin, recipeName);
        
        recipeManager->createRecipe(menuItemId, recipeName);
    }
    
    void viewWorkflow() {
        int menuItemId;
        
        cout << "Enter menu item ID: ";
        cin >> menuItemId;
        
        recipeManager->displayRecipe(menuItemId);
    }
    
    void viewReports() {
        cout << "\n=== REPORTS ===" << endl;
        
        // total orders
        int totalOrders = orderManager->getActiveOrders()->getSize();
        cout << "Total Active Orders: " << totalOrders << endl;
        
        // total revenue
        double revenue = transactionManager->getTotalRevenue();
        cout << "Total Revenue: $" << fixed << setprecision(2) << revenue << endl;
        
        // daily total
        double dailyTotal = transactionManager->calculateDailyTotal();
        cout << "Today's Revenue: $" << dailyTotal << endl;
        
        cout << "\nPress Enter to continue...";
        clearInput();
        cin.get();
    }
};

#endif

