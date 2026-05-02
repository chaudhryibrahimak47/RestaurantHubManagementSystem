#ifndef WAITERINTERFACE_H
#define WAITERINTERFACE_H

#include <iostream>
#include <limits>
#include "../Managers/WaitlistManager.h"
#include "../Managers/OrderManager.h"
#include "../Managers/MenuManager.h"

using namespace std;

class WaiterInterface {
private:
    WaitlistManager* waitlistManager;
    OrderManager* orderManager;
    MenuManager* menuManager;
    Order* currentOrder;
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    WaiterInterface(WaitlistManager* wm, OrderManager* om, MenuManager* mm)
        : waitlistManager(wm), orderManager(om), menuManager(mm), currentOrder(nullptr) {}
    
    void run() {
        int choice;
        
        while (true) {
            cout << "\n=== WAITER INTERFACE ===" << endl;
            cout << "1. Manage Waitlist" << endl;
            cout << "2. Take Order" << endl;
            cout << "3. View Active Orders" << endl;
            cout << "4. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    manageWaitlist();
                    break;
                case 2:
                    takeOrder();
                    break;
                case 3:
                    viewActiveOrders();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
private:
    void manageWaitlist() {
        int choice;
        
        while (true) {
            cout << "\n=== WAITLIST MANAGEMENT ===" << endl;
            cout << "1. Add Customer" << endl;
            cout << "2. Seat Next Customer" << endl;
            cout << "3. Rotate View" << endl;
            cout << "4. View All" << endl;
            cout << "5. Back" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    addCustomer();
                    break;
                case 2:
                    seatNext();
                    break;
                case 3:
                    waitlistManager->rotate();
                    break;
                case 4:
                    waitlistManager->displayWaitlist();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void addCustomer() {
        string name;
        int partySize;
        
        clearInput();
        cout << "Enter customer name: ";
        getline(cin, name);
        
        cout << "Enter party size: ";
        cin >> partySize;
        
        waitlistManager->addCustomer(name, partySize);
    }
    
    void seatNext() {
        Customer* customer = waitlistManager->seatNext();
        if (customer) {
            delete customer;
        }
    }
    
    void takeOrder() {
        int tableNumber;
        
        cout << "Enter table number: ";
        cin >> tableNumber;
        
        currentOrder = orderManager->createOrder(tableNumber);
        orderManager->clearUndoRedo();
        
        int choice;
        
        while (true) {
            cout << "\n=== ORDER TAKING (Table " << tableNumber << ") ===" << endl;
            cout << "Current items: " << currentOrder->items.size() << endl;
            cout << "1. Search Menu" << endl;
            cout << "2. Add Item to Cart" << endl;
            cout << "3. View Cart" << endl;
            cout << "4. Undo" << endl;
            cout << "5. Redo" << endl;
            cout << "6. Submit Order" << endl;
            cout << "7. Cancel" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    menuManager->displayAllItems();
                    break;
                case 2:
                    addItemToCart();
                    break;
                case 3:
                    viewCart();
                    break;
                case 4:
                    orderManager->undo(currentOrder);
                    break;
                case 5:
                    orderManager->redo(currentOrder);
                    break;
                case 6:
                    submitOrder();
                    return;
                case 7:
                    delete currentOrder;
                    currentOrder = nullptr;
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void addItemToCart() {
        int itemId, quantity;
        
        cout << "Enter item ID: ";
        cin >> itemId;
        
        MenuItem* item = menuManager->searchById(itemId);
        if (!item) {
            cout << "Item not found!" << endl;
            return;
        }
        
        cout << "Enter quantity: ";
        cin >> quantity;
        
        orderManager->addItemToOrder(currentOrder, itemId, item->name, quantity, item->price);
    }
    
    void viewCart() {
        if (currentOrder->items.empty()) {
            cout << "Cart is empty." << endl;
            return;
        }
        
        cout << "\n=== CART ===" << endl;
        for (size_t i = 0; i < currentOrder->items.size(); i++) {
            const auto& item = currentOrder->items[i];
            cout << (i+1) << ". " << item.itemName << " x" << item.quantity 
                 << " @ $" << item.price << " = $" << (item.price * item.quantity) << endl;
        }
        cout << "Total: $" << currentOrder->total << endl;
    }
    
    void submitOrder() {
        if (currentOrder->items.empty()) {
            cout << "Cannot submit empty order!" << endl;
            delete currentOrder;
            currentOrder = nullptr;
            return;
        }
        
        orderManager->submitOrder(*currentOrder);
        delete currentOrder;
        currentOrder = nullptr;
    }
    
    void viewActiveOrders() {
        orderManager->displayActiveOrders();
        
        cout << "\nPress Enter to continue...";
        clearInput();
        cin.get();
    }
};

#endif

