#ifndef DAG_H
#define DAG_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>

using namespace std;

// DAG node represents a recipe step
struct DAGNode {
    string stepName;
    int duration; // in minutes
    vector<DAGNode*> dependencies; // steps that must come before this
    vector<DAGNode*> dependents; // steps that come after this
    int inDegree;
    
    DAGNode(string name, int dur) : stepName(name), duration(dur), inDegree(0) {}
};

class DAG {
private:
    map<string, DAGNode*> nodes;
    
public:
    DAG() {}
    
    ~DAG() {
        for (auto& pair : nodes) {
            delete pair.second;
        }
    }
    
    // add a recipe step
    bool addStep(string stepName, int duration) {
        if (nodes.find(stepName) != nodes.end()) {
            cout << "Step already exists!" << endl;
            return false;
        }
        
        nodes[stepName] = new DAGNode(stepName, duration);
        return true;
    }
    
    // add dependency: fromStep must be done before toStep
    bool addDependency(string fromStep, string toStep) {
        if (nodes.find(fromStep) == nodes.end() || nodes.find(toStep) == nodes.end()) {
            cout << "One or both steps don't exist!" << endl;
            return false;
        }
        
        DAGNode* fromNode = nodes[fromStep];
        DAGNode* toNode = nodes[toStep];
        
        fromNode->dependents.push_back(toNode);
        toNode->dependencies.push_back(fromNode);
        toNode->inDegree++;
        
        return true;
    }
    
    // topological sort to get cooking sequence
    vector<string> topologicalSort() {
        vector<string> result;
        queue<DAGNode*> q;
        map<string, int> inDegreeMap;
        
        // initialize in-degrees
        for (auto& pair : nodes) {
            inDegreeMap[pair.first] = pair.second->inDegree;
            
            if (pair.second->inDegree == 0) {
                q.push(pair.second);
            }
        }
        
        // process nodes
        while (!q.empty()) {
            DAGNode* current = q.front();
            q.pop();
            result.push_back(current->stepName);
            
            for (DAGNode* dependent : current->dependents) {
                inDegreeMap[dependent->stepName]--;
                
                if (inDegreeMap[dependent->stepName] == 0) {
                    q.push(dependent);
                }
            }
        }
        
        // check for cycle
        if (result.size() != nodes.size()) {
            cout << "Error: Cycle detected in recipe!" << endl;
            result.clear();
        }
        
        return result;
    }
    
    // calculate critical path (total cooking time)
    int calculateCriticalPath() {
        vector<string> topoOrder = topologicalSort();
        
        if (topoOrder.empty()) {
            return -1;
        }
        
        map<string, int> longestPath;
        
        // init all to 0
        for (const string& step : topoOrder) {
            longestPath[step] = 0;
        }
        
        // calculate longest path to each node
        for (const string& step : topoOrder) {
            DAGNode* node = nodes[step];
            int maxPrevPath = 0;
            
            for (DAGNode* dep : node->dependencies) {
                if (longestPath[dep->stepName] > maxPrevPath) {
                    maxPrevPath = longestPath[dep->stepName];
                }
            }
            
            longestPath[step] = maxPrevPath + node->duration;
        }
        
        // find max
        int maxTime = 0;
        for (auto& pair : longestPath) {
            if (pair.second > maxTime) {
                maxTime = pair.second;
            }
        }
        
        return maxTime;
    }
    
    void displaySteps() {
        if (nodes.empty()) {
            cout << "No steps in recipe." << endl;
            return;
        }
        
        cout << "\n=== Recipe Steps ===" << endl;
        for (auto& pair : nodes) {
            cout << pair.first << " (" << pair.second->duration << " min)" << endl;
            if (!pair.second->dependencies.empty()) {
                cout << "  Depends on: ";
                for (auto dep : pair.second->dependencies) {
                    cout << dep->stepName << " ";
                }
                cout << endl;
            }
        }
    }
    
    map<string, DAGNode*>& getNodes() {
        return nodes;
    }
};

#endif

