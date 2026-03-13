// ============================================================
// FileManager.cpp
// Saves and loads library data using a plain text file.
//
// Library items are stored one per line with fields separated
// by the '|' character. Note: do not use '|' in titles or names.
// ============================================================

#include "FileManager.h"
#include "Book.h"
#include "Magazine.h"
#include <fstream>     // for ifstream (reading) and ofstream (writing)
#include <sstream>     // for stringstream (parsing lines)
#include <iostream>
#include <stdexcept>   // for std::stoi exception handling

// Constructor: store the filename to use for all operations
FileManager::FileManager(const std::string& filename)
    : filename(filename) {}

// ==============================================================
//  SAVE — Write every item in the library to the file
// ==============================================================
void FileManager::saveToFile(LibraryManager& manager) {
    // Open the file for writing.
    // std::ofstream creates the file if it doesn't exist,
    // or replaces its content if it does.
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cout << "Error: Could not open '" << filename
                  << "' for saving." << std::endl;
        return;
    }

    // Write each item as one pipe-delimited line
    for (Item* item : manager.getItems()) {

        if (item->getType() == "BOOK") {
            // Cast Item* to Book* so we can access Book-specific fields
            Book* book = dynamic_cast<Book*>(item);
            if (book != nullptr) {
                // Format: BOOK|id|title|author|year|quantity|borrowedCount
                outFile << "BOOK"
                        << "|" << book->getId()
                        << "|" << book->getTitle()
                        << "|" << book->getAuthor()
                        << "|" << book->getYear()
                        << "|" << book->getQuantity()
                        << "|" << book->getBorrowedCount()
                        << "\n";
            }

        } else if (item->getType() == "MAGAZINE") {
            // Cast Item* to Magazine*
            Magazine* mag = dynamic_cast<Magazine*>(item);
            if (mag != nullptr) {
                // Format: MAGAZINE|id|title|issueNumber
                outFile << "MAGAZINE"
                        << "|" << mag->getId()
                        << "|" << mag->getTitle()
                        << "|" << mag->getIssueNumber()
                        << "\n";
            }
        }
    }

    outFile.close();
    std::cout << "[Data saved to " << filename << "]" << std::endl;
}

// ==============================================================
//  LOAD — Read items from the file into the library
// ==============================================================
void FileManager::loadFromFile(LibraryManager& manager) {
    // Open the file for reading
    std::ifstream inFile(filename);

    // If the file doesn't exist (e.g., first run), that is fine.
    // We just start with an empty library.
    if (!inFile.is_open()) {
        std::cout << "[No save file found. Starting with an empty library.]"
                  << std::endl;
        return;
    }

    std::string line;
    int maxId = 0;  // Track the highest ID seen, to set nextId correctly

    // Read the file one line at a time
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;  // Skip any blank lines

        // Use a stringstream to split the line by '|'
        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, '|');  // First field is the item type

        try {
            if (type == "BOOK") {
                // Expected format: BOOK|id|title|author|year|quantity|borrowedCount
                std::string idStr, title, author, yearStr, qtyStr, borrowedStr;
                std::getline(ss, idStr,      '|');
                std::getline(ss, title,      '|');
                std::getline(ss, author,     '|');
                std::getline(ss, yearStr,    '|');
                std::getline(ss, qtyStr,     '|');
                std::getline(ss, borrowedStr,'|');

                int id           = std::stoi(idStr);
                int year         = std::stoi(yearStr);
                int quantity     = qtyStr.empty()     ? 1 : std::stoi(qtyStr);
                int borrowedCount= borrowedStr.empty() ? 0 : std::stoi(borrowedStr);

                // Create the Book and add it directly (no user prompt)
                Book* book = new Book(id, title, author, year, quantity);
                book->setBorrowedCount(borrowedCount);
                manager.addItemDirect(book);

                if (id > maxId) maxId = id;  // Track highest ID

            } else if (type == "MAGAZINE") {
                // Expected format: MAGAZINE|id|title|issueNumber
                std::string idStr, title, issueStr;
                std::getline(ss, idStr,   '|');
                std::getline(ss, title,   '|');
                std::getline(ss, issueStr,'|');

                int id    = std::stoi(idStr);
                int issue = std::stoi(issueStr);

                Magazine* mag = new Magazine(id, title, issue);
                manager.addItemDirect(mag);

                if (id > maxId) maxId = id;
            }
            // Lines with unknown types are silently skipped

        } catch (const std::exception& e) {
            // If a line is malformed (missing fields, bad number), skip it
            std::cout << "Warning: Skipped a malformed line in '"
                      << filename << "'." << std::endl;
        }
    }

    inFile.close();

    // Make sure new items get IDs higher than any loaded item
    if (maxId > 0) {
        manager.setNextId(maxId + 1);
    }

    std::cout << "[Loaded " << manager.getItems().size()
              << " item(s) from " << filename << "]" << std::endl;
}
