// ============================================================
// Book.h
// Represents a physical book in the library.
//
// OOP CONCEPTS DEMONSTRATED:
//   INHERITANCE    -- Book inherits from Item, gaining id and title.
//   POLYMORPHISM   -- showInfo() overrides Item's pure virtual function.
//   ENCAPSULATION  -- author, year, isBorrowed are private with
//                     their own getters and setters.
// ============================================================

#ifndef BOOK_H
#define BOOK_H

#include "Item.h"
#include <string>

// Book INHERITS from Item (public inheritance).
// This means Book IS-A Item, and gets id and title for free.
class Book : public Item {
private:
    // Book-specific private data (ENCAPSULATION)
    std::string author;  // Who wrote the book
    int year;            // Year the book was published
    bool isBorrowed;     // true = currently borrowed, false = available

public:
    // Constructor: passes id and title up to Item, then sets Book's own fields
    Book(int id, const std::string& title, const std::string& author, int year);

    // ---- GETTERS ----
    std::string getAuthor()     const;
    int         getYear()       const;
    bool        getIsBorrowed() const;

    // ---- SETTERS ----
    void setAuthor(const std::string& newAuthor);
    void setYear(int newYear);
    void setIsBorrowed(bool borrowed);

    // OVERRIDE the pure virtual functions from Item (POLYMORPHISM).
    // The keyword 'override' tells the compiler we are intentionally
    // replacing the parent class version.
    void        showInfo() const override;
    std::string getType()  const override;
};

#endif // BOOK_H
