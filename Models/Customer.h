#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <ctime>
#include <iostream>
using namespace std;

class Customer {
public:
    string name;
    int partySize;
    time_t arrivalTime;
    
    Customer() : name(""), partySize(0), arrivalTime(time(0)) {}
    
    Customer(string n, int ps) 
        : name(n), partySize(ps), arrivalTime(time(0)) {}
    
    void display() const {
        cout << name << " (Party of " << partySize << ")";
    }
    
    friend ostream& operator<<(ostream& os, const Customer& c) {
        os << c.name << " (Party of " << c.partySize << ")";
        return os;
    }
};

#endif

