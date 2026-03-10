// ============================================================
// Item.h
// Abstract base class for all library items.
//
// OOP CONCEPTS DEMONSTRATED:
//   ABSTRACTION    -- pure virtual function showInfo() forces all
//                     subclasses to provide their own implementation.
//   ENCAPSULATION  -- private variables id and title are accessed
//                     only through public getters and setters.
// ============================================================

#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>

// Item is an ABSTRACT class because it contains a pure virtual function.
// You CANNOT create an object of type Item directly.
// You CAN create objects of classes that inherit from Item (Book, Magazine).
class Item {
private:
    // ENCAPSULATION: these variables are private.
    // Outside code cannot read or change them directly —
    // they must use the public getter/setter methods below.
    int id;           // Unique ID for each library item
    std::string title; // Title of the book or magazine

public:
    // Constructor: sets the id and title when creating an Item
    Item(int id, const std::string& title);

    // Virtual destructor — IMPORTANT when using polymorphism with pointers.
    // Without this, deleting a derived object through a base pointer
    // would only call the base destructor (memory leak risk).
    virtual ~Item();

    // ---- GETTERS ----
    // Public methods that allow read access to the private variables
    int getId() const;
    std::string getTitle() const;

    // ---- SETTERS ----
    // Public methods that allow controlled modification of private variables
    void setId(int newId);
    void setTitle(const std::string& newTitle);

    // ---- PURE VIRTUAL FUNCTIONS ----
    // These make Item an abstract class (ABSTRACTION).
    // Any class that inherits Item MUST override both of these.
    // The "= 0" means there is no default implementation here.

    // Displays all information about this item to the console
    virtual void showInfo() const = 0;

    // Returns the type as a string (used when saving to file)
    // e.g., "BOOK" or "MAGAZINE"
    virtual std::string getType() const = 0;
};

// ---- Inline Implementations ----
// Because Item has no .cpp file, method bodies are defined here as inline.

inline Item::Item(int id, const std::string& title)
    : id(id), title(title) {}

// Virtual destructor body (empty, but required when declared virtual)
inline Item::~Item() {}

inline int Item::getId() const           { return id; }
inline std::string Item::getTitle() const { return title; }

inline void Item::setId(int newId)                   { id = newId; }
inline void Item::setTitle(const std::string& newTitle) { title = newTitle; }

#endif // ITEM_H
