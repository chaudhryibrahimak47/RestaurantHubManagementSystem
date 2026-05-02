# RestaurantHub - CLI Version

A comprehensive restaurant management system demonstrating various data structures implementation.

## Data Structures Used

- **Hybrid HashMap with BST**: Menu item storage and search
- **DAG (Directed Acyclic Graph)**: Recipe workflow and dependencies
- **Doubly Linked List**: Active orders management
- **Circular Linked List**: Customer waitlist
- **Stack**: Undo/Redo operations and transaction history
- **Queue**: Kitchen order processing (FIFO)

## Project Structure

```
RestaurantHub-CLI/
├── DataStructures/       # Core data structure implementations
│   ├── HybridHashMap.h
│   ├── DAG.h
│   ├── DoublyLinkedList.h
│   ├── CircularLinkedList.h
│   ├── Stack.h
│   └── Queue.h
├── Models/              # Data models
│   ├── MenuItem.h
│   ├── Order.h
│   ├── Recipe.h
│   ├── Customer.h
│   └── Transaction.h
├── Managers/            # Business logic
│   ├── MenuManager.h
│   ├── OrderManager.h
│   ├── WaitlistManager.h
│   ├── RecipeManager.h
│   ├── TransactionManager.h
│   └── FileManager.h
├── CLI/                 # User interfaces
│   ├── AdminInterface.h
│   ├── WaiterInterface.h
│   ├── ChefInterface.h
│   └── CashierInterface.h
├── data/                # Data files (auto-created)
└── main.cpp            # Main entry point
```

## Compilation

### Using Make (Recommended for MinGW)
```bash
make
```

### Using CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Direct Compilation
```bash
g++ -std=c++14 -I. -IDataStructures -IModels -IManagers -ICLI -o RestaurantHub main.cpp
```

## Running the Application

```bash
./RestaurantHub
```

On Windows:
```bash
RestaurantHub.exe
```

## Default Login Credentials

| Role     | Username | Password   |
|----------|----------|------------|
| Admin    | admin    | admin123   |
| Waiter   | waiter   | waiter123  |
| Chef     | chef     | chef123    |
| Cashier  | cashier  | cashier123 |

## Features by Role

### Admin
- Add/Edit/Delete menu items (HashMap + BST)
- Search items by ID (O(1) average)
- Filter by price range
- Create recipes with step dependencies (DAG)
- View cooking workflow (Topological sort)
- View reports (orders, revenue)

### Waiter
- Manage customer waitlist (Circular Linked List)
- Take orders with undo/redo support (Stack)
- Submit orders to kitchen (Queue)
- View active orders (Doubly Linked List)

### Chef
- View kitchen order queue (FIFO Queue)
- Process orders
- View recipe workflows (DAG visualization)
- Mark orders complete

### Cashier
- Process payments
- Generate receipts
- View transaction history (Stack - LIFO)
- Calculate daily/total revenue

## Data Persistence

All data is automatically saved to the `data/` folder:
- `menu.dat` - Menu items
- `orders.dat` - Active orders
- `waitlist.dat` - Customer waitlist
- `recipes.dat` - Recipe workflows
- `transactions.dat` - Payment history

Data is loaded on startup and saved on exit.

## Sample Workflow

1. **Admin**: Add menu items and create recipes
2. **Waiter**: Add customers to waitlist, seat them, take orders
3. **Chef**: Process orders from queue, view recipes, mark complete
4. **Cashier**: Process payments, generate receipts

## Notes

- This is the CLI version designed to be easily extended with wxWidgets GUI
- All data structures are implemented from scratch (no STL containers for core DS)
- File I/O handles data persistence
- Simple authentication system included

## Future: GUI Version

The GUI version with wxWidgets will be in the `RestaurantHub-GUI` folder, reusing the same core components.

## Requirements

- C++14 or higher
- MinGW-w64 (Windows) or GCC (Linux/Mac)
- CMake 3.10+ (optional)

