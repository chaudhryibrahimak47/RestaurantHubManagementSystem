#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include "../DataStructures/DoublyLinkedList.h"
#include "../DataStructures/Queue.h"
#include "../DataStructures/Stack.h"
#include "../Models/Order.h"
#include <iostream>

class OrderManager {
private:
    DoublyLinkedList<Order>* activeOrders; // DLL for active orders
    Queue<Order>* kitchenQueue; // queue for kitchen
    Stack<Action>* undoStack;
    Stack<Action>* redoStack;
    int nextOrderId;
    
public:
    OrderManager() {
        activeOrders = new DoublyLinkedList<Order>();
        kitchenQueue = new Queue<Order>();
        undoStack = new Stack<Action>();
        redoStack = new Stack<Action>();
        nextOrderId = 1;
    }
    
    ~OrderManager() {
        delete activeOrders;
        delete kitchenQueue;
        delete undoStack;
        delete redoStack;
    }
    
    // create new order
    Order* createOrder(int tableNumber) {
        Order order(nextOrderId, tableNumber);
        nextOrderId++;
        return new Order(order);
    }
    
    // add item to order with undo support
    void addItemToOrder(Order* order, int itemId, string itemName, int quantity, double price) {
        order->addItem(itemId, itemName, quantity, price);
        
        // push to undo stack
        Action action("ADD_ITEM", itemId, itemName, quantity, price);
        undoStack->push(action);
        
        // clear redo stack
        redoStack->clear();
        
        cout << "Added " << itemName << " x" << quantity << endl;
    }
    
    // undo last action
    bool undo(Order* order) {
        if (undoStack->isEmpty()) {
            cout << "Nothing to undo" << endl;
            return false;
        }
        
        Action action = undoStack->pop();
        
        if (action.type == "ADD_ITEM") {
            // remove last matching item
            for (int i = order->items.size() - 1; i >= 0; i--) {
                if (order->items[i].menuItemId == action.menuItemId) {
                    order->items.erase(order->items.begin() + i);
                    order->calculateTotal();
                    break;
                }
            }
        }
        
        redoStack->push(action);
        cout << "Undo successful" << endl;
        return true;
    }
    
    // redo last undone action
    bool redo(Order* order) {
        if (redoStack->isEmpty()) {
            cout << "Nothing to redo" << endl;
            return false;
        }
        
        Action action = redoStack->pop();
        
        if (action.type == "ADD_ITEM") {
            order->addItem(action.menuItemId, action.itemName, action.quantity, action.price);
        }
        
        undoStack->push(action);
        cout << "Redo successful" << endl;
        return true;
    }
    
    // submit order to kitchen
    void submitOrder(Order order) {
        activeOrders->insert(order);
        kitchenQueue->enqueue(order);
        cout << "Order #" << order.orderId << " submitted to kitchen!" << endl;
    }
    
    // chef dequeues next order
    Order* getNextKitchenOrder() {
        if (kitchenQueue->isEmpty()) {
            return nullptr;
        }
        
        Order order = kitchenQueue->dequeue();
        return new Order(order);
    }
    
    // search order by table number
    Order* searchByTable(int tableNumber) {
        return activeOrders->search([tableNumber](const Order& o) {
            return o.tableNumber == tableNumber;
        });
    }
    
    // update order status
    bool updateOrderStatus(int orderId, OrderStatus status) {
        Order* order = activeOrders->search([orderId](const Order& o) {
            return o.orderId == orderId;
        });
        
        if (order) {
            order->status = status;
            return true;
        }
        return false;
    }
    
    // remove order (after payment)
    bool removeOrder(int orderId) {
        vector<Order> orders = activeOrders->getAllItems();
        for (const auto& order : orders) {
            if (order.orderId == orderId) {
                return activeOrders->deleteNode(order);
            }
        }
        return false;
    }
    
    void displayActiveOrders() {
        vector<Order> orders = activeOrders->getAllItems();
        
        if (orders.empty()) {
            cout << "No active orders." << endl;
            return;
        }
        
        cout << "\n=== ACTIVE ORDERS ===" << endl;
        for (const auto& order : orders) {
            order.display();
        }
    }
    
    void displayKitchenQueue() {
        vector<Order> orders = kitchenQueue->getAllItems();
        
        if (orders.empty()) {
            cout << "Kitchen queue is empty." << endl;
            return;
        }
        
        cout << "\n=== KITCHEN QUEUE ===" << endl;
        int position = 1;
        for (const auto& order : orders) {
            cout << position << ". Order #" << order.orderId 
                 << " - Table " << order.tableNumber << endl;
            position++;
        }
    }
    
    DoublyLinkedList<Order>* getActiveOrders() {
        return activeOrders;
    }
    
    Queue<Order>* getKitchenQueue() {
        return kitchenQueue;
    }
    
    int getNextOrderId() {
        return nextOrderId;
    }
    
    void setNextOrderId(int id) {
        nextOrderId = id;
    }
    
    void clearUndoRedo() {
        undoStack->clear();
        redoStack->clear();
    }
};

#endif

