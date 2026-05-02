#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <ctime>
#include <iostream>
#include <iomanip>
using namespace std;

class Transaction {
public:
    int transactionId;
    int orderId;
    double amount;
    time_t timestamp;
    
    Transaction() : transactionId(0), orderId(0), amount(0.0), timestamp(time(0)) {}
    
    Transaction(int tid, int oid, double amt) 
        : transactionId(tid), orderId(oid), amount(amt), timestamp(time(0)) {}
    
    void display() const {
        cout << "Transaction #" << transactionId 
             << " | Order #" << orderId 
             << " | $" << fixed << setprecision(2) << amount << endl;
    }
};

#endif

