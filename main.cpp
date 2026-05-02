#include <iostream>
#include <string>
#include <limits>
#include "Managers/MenuManager.h"
#include "Managers/OrderManager.h"
#include "Managers/WaitlistManager.h"
#include "Managers/RecipeManager.h"
#include "Managers/TransactionManager.h"
#include "Managers/FileManager.h"
#include "CLI/AdminInterface.h"
#include "CLI/WaiterInterface.h"
#include "CLI/ChefInterface.h"
#include "CLI/CashierInterface.h"

using namespace std;

// simple credentials (in real app, would be in database)
struct User {
    string username;
    string password;
    string role; // admin, waiter, chef, cashier
};

class RestaurantHub {
private:
    MenuManager* menuManager;
    OrderManager* orderManager;
    WaitlistManager* waitlistManager;
    RecipeManager* recipeManager;
    TransactionManager* transactionManager;
    FileManager* fileManager;
    
    User users[4] = {
        {"admin", "admin123", "admin"},
        {"waiter", "waiter123", "waiter"},
        {"chef", "chef123", "chef"},
        {"cashier", "cashier123", "cashier"}
    };
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    RestaurantHub() {
        // init managers
        menuManager = new MenuManager();
        orderManager = new OrderManager();
        waitlistManager = new WaitlistManager();
        recipeManager = new RecipeManager();
        transactionManager = new TransactionManager();
        fileManager = new FileManager();
        
        // load data
        loadData();
    }
    
    ~RestaurantHub() {
        // save data before exit
        saveData();
        
        delete menuManager;
        delete orderManager;
        delete waitlistManager;
        delete recipeManager;
        delete transactionManager;
        delete fileManager;
    }
    
    void run() {
        cout << "========================================" << endl;
        cout << "   WELCOME TO RESTAURANTHUB CLI" << endl;
        cout << "========================================" << endl;
        
        while (true) {
            string username, password;
            
            cout << "\n=== LOGIN ===" << endl;
            cout << "Username (or 'exit' to quit): ";
            cin >> username;
            
            if (username == "exit") {
                break;
            }
            
            cout << "Password: ";
            cin >> password;
            
            User* user = authenticate(username, password);
            
            if (user) {
                cout << "\nLogin successful! Welcome, " << user->role << "!" << endl;
                routeToInterface(user->role);
            } else {
                cout << "Invalid credentials!" << endl;
            }
        }
        
        cout << "\nThank you for using RestaurantHub!" << endl;
    }
    
private:
    User* authenticate(string username, string password) {
        for (int i = 0; i < 4; i++) {
            if (users[i].username == username && users[i].password == password) {
                return &users[i];
            }
        }
        return nullptr;
    }
    
    void routeToInterface(string role) {
        if (role == "admin") {
            AdminInterface adminUI(menuManager, recipeManager, orderManager, transactionManager);
            adminUI.run();
        } else if (role == "waiter") {
            WaiterInterface waiterUI(waitlistManager, orderManager, menuManager);
            waiterUI.run();
        } else if (role == "chef") {
            ChefInterface chefUI(orderManager, recipeManager);
            chefUI.run();
        } else if (role == "cashier") {
            CashierInterface cashierUI(orderManager, transactionManager);
            cashierUI.run();
        }
    }
    
    void loadData() {
        cout << "Loading data..." << endl;
        
        // load menu
        vector<MenuItem> menuItems;
        int nextMenuId;
        if (fileManager->loadMenu(menuItems, nextMenuId)) {
            for (const auto& item : menuItems) {
                menuManager->getMenuMap()->insert(item.id, item);
            }
            menuManager->setNextId(nextMenuId);
            cout << "Loaded " << menuItems.size() << " menu items." << endl;
        }
        
        // load orders
        vector<Order> orders;
        int nextOrderId;
        if (fileManager->loadOrders(orders, nextOrderId)) {
            for (const auto& order : orders) {
                orderManager->getActiveOrders()->insert(order);
                // add to kitchen queue if pending or cooking
                if (order.status == PENDING || order.status == COOKING) {
                    orderManager->getKitchenQueue()->enqueue(order);
                }
            }
            orderManager->setNextOrderId(nextOrderId);
            cout << "Loaded " << orders.size() << " orders." << endl;
        }
        
        // load waitlist
        vector<Customer> customers;
        if (fileManager->loadWaitlist(customers)) {
            for (const auto& customer : customers) {
                waitlistManager->getWaitlist()->add(customer);
            }
            cout << "Loaded " << customers.size() << " customers in waitlist." << endl;
        }
        
        // load transactions
        vector<Transaction> transactions;
        int nextTransId;
        if (fileManager->loadTransactions(transactions, nextTransId)) {
            for (const auto& trans : transactions) {
                transactionManager->getTransactionStack()->push(trans);
            }
            transactionManager->setNextTransactionId(nextTransId);
            cout << "Loaded " << transactions.size() << " transactions." << endl;
        }
        
        // load recipes
        int nextRecipeId;
        if (fileManager->loadRecipes(recipeManager->getRecipes(), nextRecipeId)) {
            recipeManager->setNextRecipeId(nextRecipeId);
            cout << "Loaded " << recipeManager->getRecipes().size() << " recipes." << endl;
        }
        
        cout << "Data loaded successfully!\n" << endl;
    }
    
    void saveData() {
        cout << "\nSaving data..." << endl;
        
        // save menu
        vector<MenuItem> menuItems = menuManager->getAllItems();
        fileManager->saveMenu(menuItems, menuManager->getNextId());
        
        // save orders
        vector<Order> orders = orderManager->getActiveOrders()->getAllItems();
        fileManager->saveOrders(orders, orderManager->getNextOrderId());
        
        // save waitlist
        vector<Customer> customers = waitlistManager->getWaitlist()->getAllItems();
        fileManager->saveWaitlist(customers);
        
        // save transactions
        vector<Transaction> transactions = transactionManager->getTransactionStack()->getAllItems();
        fileManager->saveTransactions(transactions, transactionManager->getNextTransactionId());
        
        // save recipes
        fileManager->saveRecipes(recipeManager->getRecipes(), recipeManager->getNextRecipeId());
        
        cout << "Data saved successfully!" << endl;
    }
};

int main() {
    RestaurantHub app;
    app.run();
    return 0;
}

