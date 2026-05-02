#ifndef HYBRIDHASHMAP_H
#define HYBRIDHASHMAP_H

#include <iostream>
#include <vector>
#include <string>
#include <functional>

using namespace std;

// BST node for handling collisions
template<typename K, typename V>
struct BSTNode {
    K key;
    V value;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(K k, V v) : key(k), value(v), left(nullptr), right(nullptr) {}
};

// BST class for each bucket
template<typename K, typename V>
class BST {
private:
    BSTNode<K, V>* root;
    
    BSTNode<K, V>* insertHelper(BSTNode<K, V>* node, K key, V value, bool& isNewNode) {
        if (node == nullptr) {
            isNewNode = true;
            return new BSTNode<K, V>(key, value);
        }
        
        if (key < node->key) {
            node->left = insertHelper(node->left, key, value, isNewNode);
        } else if (key > node->key) {
            node->right = insertHelper(node->right, key, value, isNewNode);
        } else {
            node->value = value; // update if exists
            isNewNode = false;
        }
        
        return node;
    }
    
    BSTNode<K, V>* searchHelper(BSTNode<K, V>* node, K key) {
        if (node == nullptr || node->key == key) {
            return node;
        }
        
        if (key < node->key) {
            return searchHelper(node->left, key);
        }
        return searchHelper(node->right, key);
    }
    
    void rangeQueryHelper(BSTNode<K, V>* node, K low, K high, vector<V>& result) {
        if (node == nullptr) return;
        
        if (node->key > low) {
            rangeQueryHelper(node->left, low, high, result);
        }
        
        if (node->key >= low && node->key <= high) {
            result.push_back(node->value);
        }
        
        if (node->key < high) {
            rangeQueryHelper(node->right, low, high, result);
        }
    }
    
    void inorderHelper(BSTNode<K, V>* node, vector<V>& result) {
        if (node == nullptr) return;
        inorderHelper(node->left, result);
        result.push_back(node->value);
        inorderHelper(node->right, result);
    }
    
    void deleteTree(BSTNode<K, V>* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
    
public:
    BST() : root(nullptr) {}
    
    ~BST() {
        deleteTree(root);
    }
    
    bool insert(K key, V value) {
        bool isNewNode = false;
        root = insertHelper(root, key, value, isNewNode);
        return isNewNode;
    }
    
    V* search(K key) {
        BSTNode<K, V>* node = searchHelper(root, key);
        return node ? &(node->value) : nullptr;
    }
    
    vector<V> rangeQuery(K low, K high) {
        vector<V> result;
        rangeQueryHelper(root, low, high, result);
        return result;
    }
    
    vector<V> getAllSorted() {
        vector<V> result;
        inorderHelper(root, result);
        return result;
    }
};

// HashMap with BST buckets
template<typename K, typename V>
class HybridHashMap {
private:
    vector<BST<K, V>*> buckets;
    int capacity;
    int size;
    float loadFactor;
    
    int hashFunction(K key) {
        hash<K> hasher;
        return hasher(key) % capacity;
    }
    
public:
    HybridHashMap(int cap = 20) : capacity(cap), size(0), loadFactor(0.75) {
        buckets.resize(capacity, nullptr);
    }
    
    ~HybridHashMap() {
        for (auto bucket : buckets) {
            if (bucket) delete bucket;
        }
    }
    
    void insert(K key, V value) {
        int index = hashFunction(key);
        
        if (buckets[index] == nullptr) {
            buckets[index] = new BST<K, V>();
        }
        
        bool isNewNode = buckets[index]->insert(key, value);
        if (isNewNode) {
            size++;
        }
    }
    
    V* search(K key) {
        int index = hashFunction(key);
        
        if (buckets[index] == nullptr) {
            return nullptr;
        }
        
        return buckets[index]->search(key);
    }
    
    // price range filter for menu items
    vector<V> rangeQuery(K low, K high) {
        vector<V> result;
        
        for (auto bucket : buckets) {
            if (bucket != nullptr) {
                vector<V> bucketResults = bucket->rangeQuery(low, high);
                result.insert(result.end(), bucketResults.begin(), bucketResults.end());
            }
        }
        
        return result;
    }
    
    vector<V> getAllItems() {
        vector<V> result;
        
        for (auto bucket : buckets) {
            if (bucket != nullptr) {
                vector<V> bucketItems = bucket->getAllSorted();
                result.insert(result.end(), bucketItems.begin(), bucketItems.end());
            }
        }
        
        return result;
    }
    
    int getSize() { return size; }
};

#endif

