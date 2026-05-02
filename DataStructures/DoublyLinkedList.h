#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
using namespace std;

template<typename T>
struct DLLNode {
    T data;
    DLLNode* prev;
    DLLNode* next;
    
    DLLNode(T d) : data(d), prev(nullptr), next(nullptr) {}
};

template<typename T>
class DoublyLinkedList {
private:
    DLLNode<T>* head;
    DLLNode<T>* tail;
    int size;
    
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    
    ~DoublyLinkedList() {
        while (head != nullptr) {
            DLLNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    // insert at end
    void insert(T data) {
        DLLNode<T>* newNode = new DLLNode<T>(data);
        
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        
        size++;
    }
    
    // delete by matching data
    bool deleteNode(T data) {
        DLLNode<T>* current = head;
        
        while (current != nullptr) {
            if (current->data == data) {
                if (current->prev != nullptr) {
                    current->prev->next = current->next;
                } else {
                    head = current->next;
                }
                
                if (current->next != nullptr) {
                    current->next->prev = current->prev;
                } else {
                    tail = current->prev;
                }
                
                delete current;
                size--;
                return true;
            }
            current = current->next;
        }
        
        return false;
    }
    
    // search
    T* search(function<bool(const T&)> predicate) {
        DLLNode<T>* current = head;
        
        while (current != nullptr) {
            if (predicate(current->data)) {
                return &(current->data);
            }
            current = current->next;
        }
        
        return nullptr;
    }
    
    // navigate
    DLLNode<T>* getHead() { return head; }
    DLLNode<T>* getTail() { return tail; }
    
    DLLNode<T>* navigateNext(DLLNode<T>* current) {
        if (current == nullptr) return head;
        return current->next;
    }
    
    DLLNode<T>* navigatePrev(DLLNode<T>* current) {
        if (current == nullptr) return tail;
        return current->prev;
    }
    
    void display() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        
        DLLNode<T>* current = head;
        while (current != nullptr) {
            cout << current->data << " <-> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }
    
    int getSize() { return size; }
    bool isEmpty() { return size == 0; }
    
    // get all items as vector
    vector<T> getAllItems() {
        vector<T> items;
        DLLNode<T>* current = head;
        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }
        return items;
    }
};

#endif

