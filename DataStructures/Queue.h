#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <vector>
using namespace std;

template<typename T>
struct QueueNode {
    T data;
    QueueNode* next;
    
    QueueNode(T d) : data(d), next(nullptr) {}
};

template<typename T>
class Queue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int size;
    
public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    
    ~Queue() {
        while (front != nullptr) {
            dequeue();
        }
    }
    
    void enqueue(T data) {
        QueueNode<T>* newNode = new QueueNode<T>(data);
        
        if (rear == nullptr) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        
        size++;
    }
    
    T dequeue() {
        if (front == nullptr) {
            throw runtime_error("Queue is empty");
        }
        
        T data = front->data;
        QueueNode<T>* temp = front;
        front = front->next;
        
        if (front == nullptr) {
            rear = nullptr;
        }
        
        delete temp;
        size--;
        
        return data;
    }
    
    T* peek() {
        if (front == nullptr) {
            return nullptr;
        }
        return &(front->data);
    }
    
    bool isEmpty() {
        return front == nullptr;
    }
    
    int getSize() {
        return size;
    }
    
    void display() {
        if (front == nullptr) {
            cout << "Queue is empty." << endl;
            return;
        }
        
        cout << "Queue has " << size << " items." << endl;
    }
    
    vector<T> getAllItems() {
        vector<T> items;
        QueueNode<T>* current = front;
        
        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }
        
        return items;
    }
};

#endif

