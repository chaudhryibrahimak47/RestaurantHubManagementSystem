#ifndef CHEFINTERFACE_H
#define CHEFINTERFACE_H

#include <iostream>
#include <limits>
#include "../Managers/OrderManager.h"
#include "../Managers/RecipeManager.h"

using namespace std;

class ChefInterface {
private:
    OrderManager* orderManager;
    RecipeManager* recipeManager;
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    ChefInterface(OrderManager* om, RecipeManager* rm)
        : orderManager(om), recipeManager(rm) {}
    
    void run() {
        int choice;
        
        while (true) {
            cout << "\n=== CHEF INTERFACE ===" << endl;
            cout << "1. View Kitchen Queue" << endl;
            cout << "2. Process Next Order" << endl;
            cout << "3. View All Active Orders" << endl;
            cout << "4. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    viewKitchenQueue();
                    break;
                case 2:
                    processNextOrder();
                    break;
                case 3:
                    orderManager->displayActiveOrders();
                    clearInput();
                    cout << "\nPress Enter to continue...";
                    cin.get();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
private:
    void viewKitchenQueue() {
        cout << "\n=== KITCHEN QUEUE ===" << endl;
        orderManager->displayKitchenQueue();
        
        cout << "\nPress Enter to continue...";
        clearInput();
        cin.get();
    }
    
    void processNextOrder() {
        Order* order = orderManager->getNextKitchenOrder();
        
        if (!order) {
            cout << "No orders in queue!" << endl;
            return;
        }
        
        cout << "\n=== PROCESSING ORDER ===" << endl;
        order->display();
        
        // update status to cooking
        orderManager->updateOrderStatus(order->orderId, COOKING);
        
        // show recipes for each item
        cout << "\n=== RECIPES ===" << endl;
        for (const auto& item : order->items) {
            Recipe* recipe = recipeManager->getRecipe(item.menuItemId);
            if (recipe) {
                recipe->displayWorkflow();
            } else {
                cout << "No recipe found for " << item.itemName << endl;
            }
        }
        
        // wait for chef to mark complete
        cout << "\nPress 1 when order is ready: ";
        int confirm;
        cin >> confirm;
        
        if (confirm == 1) {
            orderManager->updateOrderStatus(order->orderId, READY);
            cout << "Order #" << order->orderId << " is ready for serving!" << endl;
        }
        
        delete order;
    }
};

#endif

