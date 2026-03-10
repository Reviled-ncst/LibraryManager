// ============================================================
// LibraryManager.h
// Manages all library items and provides the menu operations.
//
// KEY DESIGN:
//   Uses vector<Item*> — a vector of POINTERS to Item objects.
//   This is what enables POLYMORPHISM: the vector can hold both
//   Book* and Magazine* objects, and calling showInfo() on any
//   element automatically calls the correct version.
// ============================================================

#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <vector>
#include <string>
#include "Item.h"

class LibraryManager {
private:
    // A vector of Item POINTERS — stores both Book and Magazine objects.
    // Using pointers (not objects) is required for polymorphism.
    std::vector<Item*> items;

    // The ID to assign to the next new item (auto-increments)
    int nextId;

    // Private helper: search items by ID.
    // Returns a pointer to the matching item, or nullptr if not found.
    Item* findById(int id);

public:
    LibraryManager();   // Constructor — initializes nextId to 1
    ~LibraryManager();  // Destructor — deletes all items to free memory

    // ---- MENU OPERATIONS ----
    void addItem();      // Ask user to add a Book or Magazine
    void viewAllItems(); // Display all items (demonstrates polymorphism)
    void editItem();     // Edit an existing item's fields
    void deleteItem();   // Remove an item from the library
    void borrowBook();   // Mark a Book as borrowed
    void returnBook();   // Mark a Book as returned

    // ---- USED BY FileManager ----
    std::vector<Item*>& getItems();          // Access items vector for saving
    void addItemDirect(Item* item);          // Add item directly (for loading)
    void setNextId(int id);                  // Set next ID (after loading)
    int  getNextId() const;                  // Get current next ID
};

#endif // LIBRARYMANAGER_H
