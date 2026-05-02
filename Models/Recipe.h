#ifndef RECIPE_H
#define RECIPE_H

#include <string>
#include <vector>
#include <map>
#include <iostream>
using namespace std;

// Simple recipe step structure
struct RecipeStep {
    string stepName;
    int duration; // in minutes
    
    RecipeStep(string name, int dur) : stepName(name), duration(dur) {}
};

class Recipe {
public:
    int recipeId;
    int menuItemId;
    string recipeName;
    vector<RecipeStep> steps; // Ordered list of cooking steps
    int totalTime; // Total cooking time in minutes
    
    Recipe() : recipeId(0), menuItemId(0), recipeName(""), totalTime(0) {}
    
    Recipe(int rid, int mid, string name) 
        : recipeId(rid), menuItemId(mid), recipeName(name), totalTime(0) {
        // Initialize with hardcoded recipe data based on menu item
        initializeHardcodedRecipe(mid);
    }
    
    // Initialize recipe with hardcoded data based on menu item ID
    void initializeHardcodedRecipe(int menuItemId) {
        steps.clear();
        totalTime = 0;
        
        // Hardcoded recipes for common menu items
        map<int, vector<pair<string, int>>> recipeData = {
            // Appetizers (IDs 1-10)
            {1, {{"Prepare ingredients", 5}, {"Mix dressing", 3}, {"Plate salad", 2}}},
            {2, {{"Heat oil", 2}, {"Fry wings", 12}, {"Toss in sauce", 2}}},
            {3, {{"Prepare dough", 5}, {"Add toppings", 4}, {"Bake", 8}}},
            
            // Main Courses (IDs 11-20)
            {11, {{"Season steak", 2}, {"Grill steak", 15}, {"Rest steak", 5}, {"Plate", 2}}},
            {12, {{"Marinate chicken", 10}, {"Grill chicken", 12}, {"Prepare sides", 8}, {"Plate", 3}}},
            {13, {{"Cook pasta", 10}, {"Prepare sauce", 8}, {"Combine", 3}, {"Garnish", 2}}},
            {14, {{"Prepare fish", 5}, {"Pan sear", 8}, {"Bake", 12}, {"Plate", 2}}},
            {15, {{"Cook rice", 15}, {"Stir fry vegetables", 8}, {"Add protein", 6}, {"Combine", 3}}},
            
            // Desserts (IDs 21-30)
            {21, {{"Prepare batter", 10}, {"Bake cake", 25}, {"Cool", 15}, {"Frost", 8}}},
            {22, {{"Mix ingredients", 5}, {"Freeze", 20}, {"Scoop", 3}}},
            {23, {{"Prepare crust", 8}, {"Fill pie", 5}, {"Bake", 30}, {"Cool", 20}}},
        };
        
        // Check if we have hardcoded data for this menu item
        if (recipeData.find(menuItemId) != recipeData.end()) {
            for (const auto& step : recipeData.at(menuItemId)) {
                steps.push_back(RecipeStep(step.first, step.second));
                totalTime += step.second;
            }
        } else {
            // Default recipe for items without specific data
            steps.push_back(RecipeStep("Prepare ingredients", 5));
            steps.push_back(RecipeStep("Cook", 15));
            steps.push_back(RecipeStep("Plate", 3));
            totalTime = 23;
        }
    }
    
    // Get cooking sequence (just return step names in order)
    vector<string> getCookingSequence() {
        vector<string> sequence;
        for (const auto& step : steps) {
            sequence.push_back(step.stepName);
        }
        return sequence;
    }
    
    // Get total cooking time
    int getTotalTime() {
        return totalTime;
    }
    
    // Get number of steps
    int getStepCount() {
        return steps.size();
    }
    
    void displayWorkflow() {
        cout << "\n=== Recipe: " << recipeName << " ===" << endl;
        cout << "\n=== Recipe Steps ===" << endl;
        for (size_t i = 0; i < steps.size(); i++) {
            cout << steps[i].stepName << " (" << steps[i].duration << " min)" << endl;
        }
        
        cout << "\nCooking Sequence: ";
        for (size_t i = 0; i < steps.size(); i++) {
            cout << steps[i].stepName;
            if (i < steps.size() - 1) cout << " -> ";
        }
        cout << endl;
        
        cout << "Total Cooking Time: " << totalTime << " minutes" << endl;
    }
};

#endif

