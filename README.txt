======================================
  Library Book Manager — README
======================================

A beginner-friendly C++ console project demonstrating
the four core Object-Oriented Programming (OOP) concepts:
Encapsulation, Inheritance, Polymorphism, and Abstraction.


--------------------------------------
HOW TO COMPILE
--------------------------------------

Using g++ (GCC — recommended for beginners):

  g++ main.cpp Book.cpp Magazine.cpp LibraryManager.cpp FileManager.cpp -o library

On Windows you can also use:

  g++ main.cpp Book.cpp Magazine.cpp LibraryManager.cpp FileManager.cpp -o library.exe

Requires: g++ with C++11 or later.
Use the -std=c++11 flag if your compiler needs it:

  g++ -std=c++11 main.cpp Book.cpp Magazine.cpp LibraryManager.cpp FileManager.cpp -o library


--------------------------------------
HOW TO RUN
--------------------------------------

On Windows:
  library.exe

On Linux / macOS:
  ./library


--------------------------------------
RUN LOCALLY WITHOUT KEEPING AN EXE
--------------------------------------

Use the included PowerShell script. It builds to a temporary EXE,
runs the app, then deletes the EXE automatically.

Command:

  powershell -ExecutionPolicy Bypass -File .\run-local.ps1


--------------------------------------
DATA FILE
--------------------------------------

The program automatically loads from and saves to "library.txt"
in the same folder as the executable.

File format (one item per line):
  BOOK|id|title|author|year|isBorrowed(0 or 1)
  MAGAZINE|id|title|issueNumber

Example library.txt:
  BOOK|1|The Great Gatsby|F. Scott Fitzgerald|1925|0
  MAGAZINE|2|National Geographic|204
  BOOK|3|1984|George Orwell|1949|1

Note: Do not use the '|' character in titles or author names.


--------------------------------------
MENU OPTIONS
--------------------------------------

1. Add Item      — Add a new Book or Magazine to the library
2. View All Items — Display all stored items
3. Edit Item     — Update the fields of an existing item
4. Delete Item   — Permanently remove an item
5. Borrow Book   — Mark a book as "Borrowed"
6. Return Book   — Mark a book as "Available" again
7. Exit          — Close the program (data is already auto-saved)


--------------------------------------
OOP CONCEPTS IN THIS PROJECT
--------------------------------------

1. ENCAPSULATION
   - All class variables are private (id, title, author, etc.)
   - Access is provided only through public getter and setter methods
   - Files: Item.h, Book.h/Book.cpp, Magazine.h/Magazine.cpp

2. INHERITANCE
   - Item is the parent class (base class)
   - Book inherits from Item (Book IS-A Item)
   - Magazine inherits from Item (Magazine IS-A Item)
   - Child classes reuse the id and title fields from Item
   - Files: Book.h, Magazine.h

3. POLYMORPHISM
   - showInfo() is declared virtual in Item and overridden in Book and Magazine
   - LibraryManager stores vector<Item*> (base-class pointers)
   - Calling item->showInfo() automatically calls the correct version
     (Book version for books, Magazine version for magazines)
   - Files: LibraryManager.cpp (viewAllItems method)

4. ABSTRACTION
   - Item is an abstract class (cannot be instantiated directly)
   - showInfo() and getType() are pure virtual functions (= 0)
   - Item defines WHAT subclasses must do without saying HOW
   - Files: Item.h


--------------------------------------
PROJECT FILE STRUCTURE
--------------------------------------

main.cpp            — Entry point, main menu loop
Item.h              — Abstract base class (Abstraction + Encapsulation)
Book.h / Book.cpp   — Book class (Inheritance + Polymorphism)
Magazine.h          — Magazine class (Inheritance + Polymorphism)
Magazine.cpp
LibraryManager.h    — Manages item collection, menu operations
LibraryManager.cpp
FileManager.h       — Reads/writes library.txt
FileManager.cpp
README.txt          — This file


======================================
