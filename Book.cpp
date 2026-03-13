// ============================================================
// Book.cpp
// Method implementations for the Book class.
// ============================================================

#include "Book.h"
#include <iostream>

// Constructor:
//   Item(id, title)  -- calls the parent class constructor (INHERITANCE)
//   author(author)   -- initializes Book's own private field
//   year(year)       -- initializes Book's own private field
//   isBorrowed(false)-- new books start as available (not borrowed)
Book::Book(int id, const std::string& title,
           const std::string& author, int year, int quantity)
    : Item(id, title), author(author), year(year),
      quantity(quantity), borrowedCount(0) {}

// ---- GETTERS ----
std::string Book::getAuthor()        const { return author; }
int         Book::getYear()          const { return year; }
int         Book::getQuantity()      const { return quantity; }
int         Book::getBorrowedCount() const { return borrowedCount; }
int         Book::getAvailable()     const { return quantity - borrowedCount; }

// ---- SETTERS ----
void Book::setAuthor(const std::string& newAuthor) { author = newAuthor; }
void Book::setYear(int newYear)                    { year = newYear; }
void Book::setQuantity(int qty)                    { quantity = qty; }
void Book::setBorrowedCount(int count)             { borrowedCount = count; }

// ---- POLYMORPHISM in action! ----
// This is the Book-specific implementation of showInfo().
// When we call showInfo() on an Item* pointer that actually
// points to a Book, THIS function runs — not Item's version.
void Book::showInfo() const {
    std::cout << "  ----------------------------------------" << std::endl;
    std::cout << "  ID        : " << getId()          << std::endl;
    std::cout << "  Type      : Book"                 << std::endl;
    std::cout << "  Title     : " << getTitle()       << std::endl;
    std::cout << "  Author    : " << author           << std::endl;
    std::cout << "  Year      : " << year             << std::endl;
    std::cout << "  Quantity  : " << quantity         << std::endl;
    std::cout << "  Available : " << getAvailable()   << std::endl;
    std::cout << "  Borrowed  : " << borrowedCount    << std::endl;
    std::cout << "  ----------------------------------------" << std::endl;
}

// Identifies this object type — used when saving to file
std::string Book::getType() const {
    return "BOOK";
}
