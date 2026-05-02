#ifndef CASHIERINTERFACE_H
#define CASHIERINTERFACE_H

#include <iostream>
#include <iomanip>
#include <limits>
#include "../Managers/OrderManager.h"
#include "../Managers/TransactionManager.h"

using namespace std;

class CashierInterface {
private:
    OrderManager* orderManager;
    TransactionManager* transactionManager;
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    CashierInterface(OrderManager* om, TransactionManager* tm)
        : orderManager(om), transactionManager(tm) {}
    
    void run() {
        int choice;
        
        while (true) {
            cout << "\n=== CASHIER INTERFACE ===" << endl;
            cout << "1. Process Payment" << endl;
            cout << "2. View Transaction History" << endl;
            cout << "3. View Daily Total" << endl;
            cout << "4. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    processPayment();
                    break;
                case 2:
                    viewTransactionHistory();
                    break;
                case 3:
                    viewDailyTotal();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
private:
    void processPayment() {
        int tableNumber;
        
        cout << "Enter table number: ";
        cin >> tableNumber;
        
        Order* order = orderManager->searchByTable(tableNumber);
        
        if (!order) {
            cout << "No order found for table " << tableNumber << endl;
            return;
        }
        
        // display bill
        cout << "\n=== BILL ===" << endl;
        cout << "Table: " << tableNumber << endl;
        cout << "Order #" << order->orderId << endl;
        cout << "\nItems:" << endl;
        
        for (const auto& item : order->items) {
            cout << "  " << item.itemName << " x" << item.quantity 
                 << " @ $" << fixed << setprecision(2) << item.price 
                 << " = $" << (item.price * item.quantity) << endl;
        }
        
        double subtotal = order->total;
        double tax = subtotal * 0.1; // 10% tax
        double grandTotal = subtotal + tax;
        
        cout << "\nSubtotal: $" << subtotal << endl;
        cout << "Tax (10%): $" << tax << endl;
        cout << "====================" << endl;
        cout << "TOTAL: $" << grandTotal << endl;
        
        // process payment
        double amountPaid;
        cout << "\nEnter amount paid: $";
        cin >> amountPaid;
        
        if (amountPaid < grandTotal) {
            cout << "Insufficient payment!" << endl;
            return;
        }
        
        double change = amountPaid - grandTotal;
        cout << "Change: $" << change << endl;
        
        // create transaction
        transactionManager->processPayment(order->orderId, grandTotal);
        
        // update order and remove from active list
        orderManager->updateOrderStatus(order->orderId, PAID);
        orderManager->removeOrder(order->orderId);
        
        cout << "\n=== RECEIPT ===" << endl;
        cout << "Thank you for dining with us!" << endl;
        cout << "Table: " << tableNumber << endl;
        cout << "Total Paid: $" << grandTotal << endl;
        cout << "Change: $" << change << endl;
    }
    
    void viewTransactionHistory() {
        transactionManager->viewRecentTransactions(10);
        
        cout << "\nPress Enter to continue...";
        clearInput();
        cin.get();
    }
    
    void viewDailyTotal() {
        double total = transactionManager->calculateDailyTotal();
        
        cout << "\n=== DAILY TOTAL ===" << endl;
        cout << "Today's Revenue: $" << fixed << setprecision(2) << total << endl;
        
        cout << "\nPress Enter to continue...";
        clearInput();
        cin.get();
    }
};

#endif

