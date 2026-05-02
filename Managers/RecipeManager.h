#ifndef RECIPEMANAGER_H
#define RECIPEMANAGER_H

#include "../Models/Recipe.h"
#include <map>
#include <iostream>

class RecipeManager {
private:
    map<int, Recipe*> recipes; // key: menuItemId
    int nextRecipeId;
    
public:
    RecipeManager() : nextRecipeId(1) {}
    
    ~RecipeManager() {
        for (auto& pair : recipes) {
            delete pair.second;
        }
    }
    
    // create recipe for menu item
    Recipe* createRecipe(int menuItemId, string recipeName) {
        if (recipes.find(menuItemId) != recipes.end()) {
            cout << "Recipe already exists for this item!" << endl;
            return recipes[menuItemId];
        }
        
        Recipe* recipe = new Recipe(nextRecipeId, menuItemId, recipeName);
        recipes[menuItemId] = recipe;
        nextRecipeId++;
        
        cout << "Recipe created: " << recipeName << endl;
        return recipe;
    }
    
    // get recipe by menu item ID
    Recipe* getRecipe(int menuItemId) {
        if (recipes.find(menuItemId) != recipes.end()) {
            return recipes[menuItemId];
        }
        return nullptr;
    }
    
    // Note: Recipes now use hardcoded data, so step/dependency management is not needed
    // Recipes are automatically initialized with hardcoded steps when created
    
    void displayRecipe(int menuItemId) {
        Recipe* recipe = getRecipe(menuItemId);
        if (recipe) {
            recipe->displayWorkflow();
        } else {
            cout << "No recipe found for this item." << endl;
        }
    }
    
    void displayAllRecipes() {
        if (recipes.empty()) {
            cout << "No recipes available." << endl;
            return;
        }
        
        cout << "\n=== ALL RECIPES ===" << endl;
        for (auto& pair : recipes) {
            cout << "Menu Item ID: " << pair.first << " - " << pair.second->recipeName << endl;
        }
    }
    
    map<int, Recipe*>& getRecipes() {
        return recipes;
    }
    
    int getNextRecipeId() {
        return nextRecipeId;
    }
    
    void setNextRecipeId(int id) {
        nextRecipeId = id;
    }
};

#endif

