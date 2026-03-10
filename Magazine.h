// ============================================================
// Magazine.h
// Represents a magazine in the library.
//
// OOP CONCEPTS DEMONSTRATED:
//   INHERITANCE    -- Magazine also inherits from Item (alongside Book).
//                     Both Book and Magazine share id and title from Item.
//   POLYMORPHISM   -- showInfo() is overridden with a DIFFERENT display
//                     format than Book's showInfo(). Same function name,
//                     different behavior depending on the object type.
//   ENCAPSULATION  -- issueNumber is private with getter/setter.
// ============================================================

#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Item.h"
#include <string>

// Magazine also inherits from Item — a second child of the same parent.
// This shows that INHERITANCE creates a family of related types.
class Magazine : public Item {
private:
    // Magazine-specific private data (ENCAPSULATION)
    int issueNumber;  // The edition/issue number of this magazine

public:
    // Constructor: passes id and title to Item, sets issueNumber
    Magazine(int id, const std::string& title, int issueNumber);

    // ---- GETTER ----
    int getIssueNumber() const;

    // ---- SETTER ----
    void setIssueNumber(int newIssueNumber);

    // OVERRIDE the pure virtual functions from Item (POLYMORPHISM).
    // Magazine's showInfo() displays different info than Book's showInfo().
    void        showInfo() const override;
    std::string getType()  const override;
};

#endif // MAGAZINE_H
