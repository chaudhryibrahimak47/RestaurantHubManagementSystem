#ifndef WAITLISTMANAGER_H
#define WAITLISTMANAGER_H

#include "../DataStructures/CircularLinkedList.h"
#include "../Models/Customer.h"
#include <iostream>

class WaitlistManager {
private:
    CircularLinkedList<Customer>* waitlist;
    
public:
    WaitlistManager() {
        waitlist = new CircularLinkedList<Customer>();
    }
    
    ~WaitlistManager() {
        delete waitlist;
    }
    
    // add customer to waitlist
    void addCustomer(string name, int partySize) {
        Customer customer(name, partySize);
        waitlist->add(customer);
        cout << name << " added to waitlist (Party of " << partySize << ")" << endl;
    }
    
    // seat next customer
    Customer* seatNext() {
        if (waitlist->isEmpty()) {
            cout << "Waitlist is empty!" << endl;
            return nullptr;
        }
        
        Customer customer = waitlist->removeNext();
        cout << customer.name << " is being seated." << endl;
        return new Customer(customer);
    }
    
    // rotate to view customers
    void rotate() {
        waitlist->rotate();
        Customer* current = waitlist->getCurrent();
        if (current) {
            cout << "Now viewing: ";
            current->display();
            cout << endl;
        }
    }
    
    void displayWaitlist() {
        if (waitlist->isEmpty()) {
            cout << "Waitlist is empty." << endl;
            return;
        }
        
        cout << "\n=== WAITLIST ===" << endl;
        waitlist->display();
    }
    
    int getWaitlistSize() {
        return waitlist->getSize();
    }
    
    CircularLinkedList<Customer>* getWaitlist() {
        return waitlist;
    }
};

#endif

