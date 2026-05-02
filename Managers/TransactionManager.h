#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "../DataStructures/Stack.h"
#include "../Models/Transaction.h"
#include <iostream>
#include <vector>

class TransactionManager {
private:
    Stack<Transaction>* transactionStack;
    int nextTransactionId;
    
public:
    TransactionManager() {
        transactionStack = new Stack<Transaction>();
        nextTransactionId = 1;
    }
    
    ~TransactionManager() {
        delete transactionStack;
    }
    
    // process payment and create transaction
    bool processPayment(int orderId, double amount) {
        Transaction trans(nextTransactionId, orderId, amount);
        transactionStack->push(trans);
        
        cout << "Payment processed: Transaction #" << nextTransactionId << endl;
        nextTransactionId++;
        return true;
    }
    
    // view recent transactions
    void viewRecentTransactions(int n = 10) {
        vector<Transaction> recent = transactionStack->peekN(n);
        
        if (recent.empty()) {
            cout << "No transactions yet." << endl;
            return;
        }
        
        cout << "\n=== RECENT TRANSACTIONS ===" << endl;
        for (const auto& trans : recent) {
            trans.display();
        }
    }
    
    // calculate daily total
    double calculateDailyTotal() {
        vector<Transaction> all = transactionStack->getAllItems();
        double total = 0.0;
        
        time_t now = time(0);
        time_t dayStart = now - (now % 86400); // start of day
        
        for (const auto& trans : all) {
            if (trans.timestamp >= dayStart) {
                total += trans.amount;
            }
        }
        
        return total;
    }
    
    // get total revenue
    double getTotalRevenue() {
        vector<Transaction> all = transactionStack->getAllItems();
        double total = 0.0;
        
        for (const auto& trans : all) {
            total += trans.amount;
        }
        
        return total;
    }
    
    Stack<Transaction>* getTransactionStack() {
        return transactionStack;
    }
    
    int getNextTransactionId() {
        return nextTransactionId;
    }
    
    void setNextTransactionId(int id) {
        nextTransactionId = id;
    }
};

#endif

