// ============================================================
// main.cpp
// Entry point for the Library Book Manager application.
//
// This file:
//   1. Creates the LibraryManager and FileManager
//   2. Loads saved data from "library.txt" at startup
//   3. Runs the main menu loop until the user chooses Exit
//   4. Auto-saves after every operation that changes data
// ============================================================

#include <iostream>
#include <limits>           // for std::numeric_limits (input buffer clearing)
#include "LibraryManager.h"
#include "FileManager.h"

int main() {
    // Create the LibraryManager — it owns all Item objects
    LibraryManager manager;

    // Create FileManager pointed at "library.txt"
    // Data is stored in the same folder as the executable
    FileManager fileManager("library.txt");

    std::cout << "======================================" << std::endl;
    std::cout << "   Welcome to the Library Manager!   " << std::endl;
    std::cout << "======================================" << std::endl;

    // Load any previously saved data from the file
    fileManager.loadFromFile(manager);

    int choice = 0;

    // Keep showing the menu until the user picks option 7 (Exit)
    do {
        std::cout << "\n===== LIBRARY MENU =====" << std::endl;
        std::cout << "1. Add Item"       << std::endl;
        std::cout << "2. View All Items" << std::endl;
        std::cout << "3. Edit Item"      << std::endl;
        std::cout << "4. Delete Item"    << std::endl;
        std::cout << "5. Borrow Book"    << std::endl;
        std::cout << "6. Return Book"    << std::endl;
        std::cout << "7. Exit"           << std::endl;
        std::cout << "========================" << std::endl;
        std::cout << "Enter your choice (1-7): ";

        std::cin >> choice;

        // Handle bad input: user typed a letter instead of a number
        if (std::cin.fail()) {
            std::cin.clear();  // Reset the error flag on cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number." << std::endl;
            choice = 0;
            continue;
        }

        // Route to the correct operation based on the user's choice
        switch (choice) {
            case 1:
                manager.addItem();
                fileManager.saveToFile(manager);   // Auto-save
                break;

            case 2:
                manager.viewAllItems();
                break;

            case 3:
                manager.editItem();
                fileManager.saveToFile(manager);   // Auto-save
                break;

            case 4:
                manager.deleteItem();
                fileManager.saveToFile(manager);   // Auto-save
                break;

            case 5:
                manager.borrowBook();
                fileManager.saveToFile(manager);   // Auto-save
                break;

            case 6:
                manager.returnBook();
                fileManager.saveToFile(manager);   // Auto-save
                break;

            case 7:
                std::cout << "\nGoodbye! Your data has been saved." << std::endl;
                break;

            default:
                std::cout << "Invalid choice! Please enter a number from 1 to 7."
                          << std::endl;
        }

    } while (choice != 7);

    return 0;  // Program ends, LibraryManager destructor frees all memory
}
