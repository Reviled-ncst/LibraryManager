// ============================================================
// LibraryManager.cpp
// Implementations of all library menu operations.
// ============================================================

#include "LibraryManager.h"
#include "Book.h"
#include "Magazine.h"
#include <iostream>
#include <limits>    // for std::numeric_limits (used to clear input buffer)
#include <string>

// ---- Constructor ----
// nextId starts at 1. Each new item gets nextId, then nextId increases by 1.
LibraryManager::LibraryManager() : nextId(1) {}

// ---- Destructor ----
// When LibraryManager is destroyed (program ends), we must delete every
// Item* in the vector to free the memory that was allocated with 'new'.
LibraryManager::~LibraryManager() {
    for (Item* item : items) {
        delete item;   // Free the memory for each Book or Magazine object
    }
    items.clear();
}

// ---- Private Helper ----
// Searches the vector for an item with the given id.
// Returns a pointer to it, or nullptr if not found.
Item* LibraryManager::findById(int id) {
    for (Item* item : items) {
        if (item->getId() == id) {
            return item;
        }
    }
    return nullptr;  // Not found
}

// ==============================================================
//  MENU OPTION 1 — Add a new Item (Book or Magazine)
// ==============================================================
void LibraryManager::addItem() {
    std::cout << "\n=== ADD ITEM ==========================" << std::endl;
    std::cout << "  1. Book" << std::endl;
    std::cout << "  2. Magazine" << std::endl;
    std::cout << "Select type (1 or 2): ";

    int typeChoice;
    std::cin >> typeChoice;

    // Clear the leftover newline from cin >> so getline works correctly later
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (typeChoice == 1) {
        // ---- Add a Book ----
        std::string title, author;
        int year, quantity;

        std::cout << "  Title    : ";
        std::getline(std::cin, title);

        std::cout << "  Author   : ";
        std::getline(std::cin, author);

        std::cout << "  Year     : ";
        std::cin >> year;

        std::cout << "  Quantity : ";
        std::cin >> quantity;
        if (quantity < 1) quantity = 1;  // Minimum 1 copy

        // Create a new Book on the heap and store its pointer in the vector
        Book* newBook = new Book(nextId, title, author, year, quantity);
        items.push_back(newBook);
        nextId++;

        std::cout << "\n  [Book added successfully]" << std::endl;
        newBook->showInfo();

    } else if (typeChoice == 2) {
        // ---- Add a Magazine ----
        std::string title;
        int issueNumber;

        std::cout << "  Title    : ";
        std::getline(std::cin, title);

        std::cout << "  Issue #  : ";
        std::cin >> issueNumber;

        // Create a new Magazine on the heap
        Magazine* newMag = new Magazine(nextId, title, issueNumber);
        items.push_back(newMag);
        nextId++;

        std::cout << "\n  [Magazine added successfully]" << std::endl;
        newMag->showInfo();

    } else {
        std::cout << "  Invalid type. Please choose 1 or 2." << std::endl;
    }
}

// ==============================================================
//  MENU OPTION 2 — View all items
// ==============================================================
void LibraryManager::viewAllItems() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  LIBRARY ITEMS  (" << items.size() << " total)" << std::endl;
    std::cout << "========================================" << std::endl;

    if (items.empty()) {
        std::cout << "  The library is empty. Add some items first!" << std::endl;
        return;
    }

    // Loop through every Item* in the vector and call showInfo().
    // POLYMORPHISM: the correct version of showInfo() is called automatically:
    //   - If the pointer points to a Book     -> Book::showInfo() runs
    //   - If the pointer points to a Magazine -> Magazine::showInfo() runs
    for (Item* item : items) {
        item->showInfo();   // <-- Polymorphic call!
    }
}

// ==============================================================
//  MENU OPTION 3 — Edit an existing item
// ==============================================================
void LibraryManager::editItem() {
    std::cout << "\n=== EDIT ITEM =========================" << std::endl;
    viewAllItems();

    if (items.empty()) return;

    std::cout << "\n  Enter ID to edit: ";
    int id;
    std::cin >> id;

    Item* item = findById(id);
    if (item == nullptr) {
        std::cout << "  [Error] No item found with ID " << id << "." << std::endl;
        return;
    }

    std::cout << "\n  Current record:" << std::endl;
    item->showInfo();
    std::cout << "  (Press ENTER to keep the current value)" << std::endl;

    // Clear the leftover newline before using getline
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // ---- Edit title (applies to all item types) ----
    std::cout << "  Title  [" << item->getTitle() << "]: ";
    std::string newTitle;
    std::getline(std::cin, newTitle);
    if (!newTitle.empty()) {
        item->setTitle(newTitle);
    }

    // ---- If this item is a Book, offer to edit Book-specific fields ----
    Book* book = dynamic_cast<Book*>(item);
    if (book != nullptr) {
        std::cout << "  Author [" << book->getAuthor() << "]: ";
        std::string newAuthor;
        std::getline(std::cin, newAuthor);
        if (!newAuthor.empty()) {
            book->setAuthor(newAuthor);
        }

        std::cout << "  Year   [" << book->getYear() << "] (0 = keep): ";
        int newYear;
        std::cin >> newYear;
        if (newYear != 0) {
            book->setYear(newYear);
        }

        std::cout << "  Qty    [" << book->getQuantity() << "] (0 = keep): ";
        int newQty;
        std::cin >> newQty;
        if (newQty != 0) {
            // Don't allow quantity to go below how many are already borrowed
            if (newQty < book->getBorrowedCount()) {
                std::cout << "  [Warning] Quantity cannot be less than borrowed count ("
                          << book->getBorrowedCount() << "). Kept unchanged." << std::endl;
            } else {
                book->setQuantity(newQty);
            }
        }
    }

    // ---- If this item is a Magazine, offer to edit Magazine-specific fields ----
    Magazine* mag = dynamic_cast<Magazine*>(item);
    if (mag != nullptr) {
        std::cout << "  Issue  [" << mag->getIssueNumber() << "] (0 = keep): ";
        int newIssue;
        std::cin >> newIssue;
        if (newIssue != 0) {
            mag->setIssueNumber(newIssue);
        }
    }

    std::cout << "\n  [Item updated successfully]" << std::endl;
    item->showInfo();
}

// ==============================================================
//  MENU OPTION 4 — Delete an item
// ==============================================================
void LibraryManager::deleteItem() {
    std::cout << "\n=== DELETE ITEM =======================" << std::endl;
    viewAllItems();

    if (items.empty()) return;

    std::cout << "\n  Enter ID to delete: ";
    int id;
    std::cin >> id;

    // Use an iterator to find and remove the item from the vector
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getId() == id) {
            std::cout << "\n  Removing:" << std::endl;
            (*it)->showInfo();

            delete *it;        // Free the memory (avoids memory leak)
            items.erase(it);   // Remove the pointer from the vector

            std::cout << "  [Item deleted successfully]" << std::endl;
            return;
        }
    }

    std::cout << "  [Error] No item found with ID " << id << "." << std::endl;
}

// ==============================================================
//  MENU OPTION 5 — Borrow a book
// ==============================================================
void LibraryManager::borrowBook() {
    std::cout << "\n=== BORROW BOOK =======================" << std::endl;
    viewAllItems();

    if (items.empty()) return;

    std::cout << "\n  Enter ID to borrow: ";
    int id;
    std::cin >> id;

    Item* item = findById(id);
    if (item == nullptr) {
        std::cout << "  [Error] No item found with ID " << id << "." << std::endl;
        return;
    }

    // Use dynamic_cast to check if this Item is actually a Book
    Book* book = dynamic_cast<Book*>(item);
    if (book == nullptr) {
        std::cout << "  [Error] Only books can be borrowed, not magazines." << std::endl;
        return;
    }

    if (book->getAvailable() <= 0) {
        std::cout << "  [Error] No available copies. All "
                  << book->getQuantity() << " copy/copies are borrowed." << std::endl;
        return;
    }

    // Auto-decrement: increase borrowed count by 1
    book->setBorrowedCount(book->getBorrowedCount() + 1);
    std::cout << "\n  [Book borrowed successfully]" << std::endl;
    book->showInfo();
}

// ==============================================================
//  MENU OPTION 6 — Return a book
// ==============================================================
void LibraryManager::returnBook() {
    std::cout << "\n=== RETURN BOOK =======================" << std::endl;
    viewAllItems();

    if (items.empty()) return;

    std::cout << "\n  Enter ID to return: ";
    int id;
    std::cin >> id;

    Item* item = findById(id);
    if (item == nullptr) {
        std::cout << "  [Error] No item found with ID " << id << "." << std::endl;
        return;
    }

    Book* book = dynamic_cast<Book*>(item);
    if (book == nullptr) {
        std::cout << "  [Error] Only books can be returned." << std::endl;
        return;
    }

    if (book->getBorrowedCount() <= 0) {
        std::cout << "  [Error] No copies of this book are currently borrowed." << std::endl;
        return;
    }

    // Auto-increment: decrease borrowed count by 1
    book->setBorrowedCount(book->getBorrowedCount() - 1);
    std::cout << "\n  [Book returned successfully]" << std::endl;
    book->showInfo();
}

// ==============================================================
//  METHODS USED BY FileManager
// ==============================================================

// Returns a reference to the items vector (FileManager uses this to save data)
std::vector<Item*>& LibraryManager::getItems() {
    return items;
}

// Adds an item directly without prompting the user — used when loading from file
void LibraryManager::addItemDirect(Item* item) {
    items.push_back(item);
}

// Sets the next available ID — called after loading so IDs don't repeat
void LibraryManager::setNextId(int id) {
    nextId = id;
}

// Returns the current value of nextId
int LibraryManager::getNextId() const {
    return nextId;
}
