#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <iostream>
#include <vector>
using namespace std;

template<typename T>
struct CLLNode {
    T data;
    CLLNode* next;
    
    CLLNode(T d) : data(d), next(nullptr) {}
};

template<typename T>
class CircularLinkedList {
private:
    CLLNode<T>* head;
    CLLNode<T>* current; // for rotation
    int size;
    
public:
    CircularLinkedList() : head(nullptr), current(nullptr), size(0) {}
    
    ~CircularLinkedList() {
        if (head == nullptr) return;
        
        CLLNode<T>* temp = head;
        CLLNode<T>* toDelete;
        
        do {
            toDelete = temp;
            temp = temp->next;
            delete toDelete;
        } while (temp != head);
    }
    
    // add to end of waitlist
    void add(T data) {
        CLLNode<T>* newNode = new CLLNode<T>(data);
        
        if (head == nullptr) {
            head = newNode;
            newNode->next = newNode; // points to itself
            current = head;
        } else {
            // find last node
            CLLNode<T>* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            
            temp->next = newNode;
            newNode->next = head;
        }
        
        size++;
    }
    
    // remove from head (seat next customer)
    T removeNext() {
        if (head == nullptr) {
            throw runtime_error("Waitlist is empty");
        }
        
        T data = head->data;
        
        if (head->next == head) {
            // only one node
            delete head;
            head = nullptr;
            current = nullptr;
        } else {
            // find last node
            CLLNode<T>* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            
            CLLNode<T>* toDelete = head;
            head = head->next;
            temp->next = head;
            current = head;
            delete toDelete;
        }
        
        size--;
        return data;
    }
    
    // rotate to view next customer
    void rotate() {
        if (current != nullptr) {
            current = current->next;
        }
    }
    
    T* getCurrent() {
        if (current == nullptr) return nullptr;
        return &(current->data);
    }
    
    void display() {
        if (head == nullptr) {
            cout << "Waitlist is empty." << endl;
            return;
        }
        
        CLLNode<T>* temp = head;
        int position = 1;
        
        do {
            cout << position << ". " << temp->data << endl;
            temp = temp->next;
            position++;
        } while (temp != head);
    }
    
    vector<T> getAllItems() {
        vector<T> items;
        
        if (head == nullptr) return items;
        
        CLLNode<T>* temp = head;
        do {
            items.push_back(temp->data);
            temp = temp->next;
        } while (temp != head);
        
        return items;
    }
    
    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
};

#endif

