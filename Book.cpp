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
           const std::string& author, int year)
    : Item(id, title), author(author), year(year), isBorrowed(false) {}

// ---- GETTERS ----
std::string Book::getAuthor()     const { return author; }
int         Book::getYear()       const { return year; }
bool        Book::getIsBorrowed() const { return isBorrowed; }

// ---- SETTERS ----
void Book::setAuthor(const std::string& newAuthor) { author = newAuthor; }
void Book::setYear(int newYear)                     { year = newYear; }
void Book::setIsBorrowed(bool borrowed)             { isBorrowed = borrowed; }

// ---- POLYMORPHISM in action! ----
// This is the Book-specific implementation of showInfo().
// When we call showInfo() on an Item* pointer that actually
// points to a Book, THIS function runs — not Item's version.
void Book::showInfo() const {
    std::cout << "  ----------------------------------------" << std::endl;
    std::cout << "  ID     : " << getId()                                   << std::endl;
    std::cout << "  Type   : Book"                                          << std::endl;
    std::cout << "  Title  : " << getTitle()                               << std::endl;
    std::cout << "  Author : " << author                                   << std::endl;
    std::cout << "  Year   : " << year                                     << std::endl;
    std::cout << "  Status : " << (isBorrowed ? "Borrowed" : "Available")  << std::endl;
    std::cout << "  ----------------------------------------" << std::endl;
}

// Identifies this object type — used when saving to file
std::string Book::getType() const {
    return "BOOK";
}
