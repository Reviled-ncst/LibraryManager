// ============================================================
// Magazine.cpp
// Method implementations for the Magazine class.
// ============================================================

#include "Magazine.h"
#include <iostream>

// Constructor:
//   Item(id, title)          -- calls the parent class constructor
//   issueNumber(issueNumber) -- sets Magazine's own private field
Magazine::Magazine(int id, const std::string& title, int issueNumber)
    : Item(id, title), issueNumber(issueNumber) {}

// ---- GETTER ----
int Magazine::getIssueNumber() const { return issueNumber; }

// ---- SETTER ----
void Magazine::setIssueNumber(int newIssueNumber) {
    issueNumber = newIssueNumber;
}

// ---- POLYMORPHISM in action! ----
// This is the Magazine-specific implementation of showInfo().
// Notice it shows "Issue #" instead of "Author" and "Year" like Book does.
// The SAME function name (showInfo) produces DIFFERENT output
// depending on whether the Item* points to a Book or a Magazine.
void Magazine::showInfo() const {
    std::cout << "  ----------------------------------------" << std::endl;
    std::cout << "  ID     : " << getId()       << std::endl;
    std::cout << "  Type   : Magazine"          << std::endl;
    std::cout << "  Title  : " << getTitle()   << std::endl;
    std::cout << "  Issue  : " << issueNumber  << std::endl;
    std::cout << "  ----------------------------------------" << std::endl;
}

// Identifies this object type — used when saving to file
std::string Magazine::getType() const {
    return "MAGAZINE";
}
