// ============================================================
// FileManager.h
// Handles saving and loading library data to/from a text file.
//
// FILE FORMAT (one line per item, fields separated by '|'):
//   Books:     BOOK|id|title|author|year|isBorrowed
//   Magazines: MAGAZINE|id|title|issueNumber
//
// EXAMPLE library.txt content:
//   BOOK|1|The Great Gatsby|F. Scott Fitzgerald|1925|0
//   MAGAZINE|2|National Geographic|204
//   BOOK|3|1984|George Orwell|1949|1
// ============================================================

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "LibraryManager.h"

class FileManager {
private:
    std::string filename;  // The file to read from and write to

public:
    // Constructor: sets the filename (e.g., "library.txt")
    FileManager(const std::string& filename);

    // Write all library items to the file (overwrites existing content)
    void saveToFile(LibraryManager& manager);

    // Read all library items from the file into the manager
    void loadFromFile(LibraryManager& manager);
};

#endif // FILEMANAGER_H
