#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <ctime>
#include <iostream>
#include <iomanip>
using namespace std;

enum OrderStatus {
    PENDING,
    COOKING,
    READY,
    PAID
};

struct OrderItem {
    int menuItemId;
    string itemName;
    int quantity;
    double price;
    
    OrderItem() : menuItemId(0), itemName(""), quantity(0), price(0.0) {}
    OrderItem(int id, string name, int qty, double p) 
        : menuItemId(id), itemName(name), quantity(qty), price(p) {}
};

class Order {
public:
    int orderId;
    int tableNumber;
    vector<OrderItem> items;
    OrderStatus status;
    time_t timestamp;
    double total;
    
    Order() : orderId(0), tableNumber(0), status(PENDING), timestamp(time(0)), total(0.0) {}
    
    Order(int id, int table) 
        : orderId(id), tableNumber(table), status(PENDING), timestamp(time(0)), total(0.0) {}
    
    void addItem(int itemId, string itemName, int quantity, double price) {
        items.push_back(OrderItem(itemId, itemName, quantity, price));
        total += price * quantity;
    }
    
    void calculateTotal() {
        total = 0.0;
        for (const auto& item : items) {
            total += item.price * item.quantity;
        }
    }
    
    string getStatusString() const {
        switch(status) {
            case PENDING: return "PENDING";
            case COOKING: return "COOKING";
            case READY: return "READY";
            case PAID: return "PAID";
            default: return "UNKNOWN";
        }
    }
    
    void display() const {
        cout << "\n=== Order #" << orderId << " ===" << endl;
        cout << "Table: " << tableNumber << endl;
        cout << "Status: " << getStatusString() << endl;
        cout << "Items:" << endl;
        for (const auto& item : items) {
            cout << "  - " << item.itemName << " x" << item.quantity 
                 << " @ $" << item.price << " = $" << (item.price * item.quantity) << endl;
        }
        cout << "Total: $" << fixed << setprecision(2) << total << endl;
    }
    
    bool operator==(const Order& other) const {
        return orderId == other.orderId;
    }
};

// for undo/redo
struct Action {
    string type; // "ADD_ITEM" or "REMOVE_ITEM"
    int menuItemId;
    string itemName;
    int quantity;
    double price;
    
    Action() : type(""), menuItemId(0), itemName(""), quantity(0), price(0.0) {}
    Action(string t, int id, string name, int qty, double p)
        : type(t), menuItemId(id), itemName(name), quantity(qty), price(p) {}
};

#endif

