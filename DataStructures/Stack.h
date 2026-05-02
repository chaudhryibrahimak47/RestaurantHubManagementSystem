#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <vector>
using namespace std;

template<typename T>
struct StackNode {
    T data;
    StackNode* next;
    
    StackNode(T d) : data(d), next(nullptr) {}
};

template<typename T>
class Stack {
private:
    StackNode<T>* top;
    int size;
    
public:
    Stack() : top(nullptr), size(0) {}
    
    ~Stack() {
        while (top != nullptr) {
            pop();
        }
    }
    
    void push(T data) {
        StackNode<T>* newNode = new StackNode<T>(data);
        newNode->next = top;
        top = newNode;
        size++;
    }
    
    T pop() {
        if (top == nullptr) {
            throw runtime_error("Stack is empty");
        }
        
        T data = top->data;
        StackNode<T>* temp = top;
        top = top->next;
        delete temp;
        size--;
        
        return data;
    }
    
    T* peek() {
        if (top == nullptr) {
            return nullptr;
        }
        return &(top->data);
    }
    
    bool isEmpty() {
        return top == nullptr;
    }
    
    int getSize() {
        return size;
    }
    
    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }
    
    // get top N items without removing
    vector<T> peekN(int n) {
        vector<T> items;
        StackNode<T>* current = top;
        int count = 0;
        
        while (current != nullptr && count < n) {
            items.push_back(current->data);
            current = current->next;
            count++;
        }
        
        return items;
    }
    
    // get all items
    vector<T> getAllItems() {
        vector<T> items;
        StackNode<T>* current = top;
        
        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }
        
        return items;
    }
};

#endif

