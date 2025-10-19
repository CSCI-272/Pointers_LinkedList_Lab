#ifndef INVENTORY_H
#define INVENTORY_H

#include "Book.h"
#include <string>
#include <cstddef> // for size_t

class Inventory
{
private:
    // Node structure for linked list
    struct Node
    {
        Book *data;
        Node *next;

        Node(Book *bookPtr) : data(bookPtr), next(nullptr) {}
    };

    Node *head; // Head pointer of the linked list

public:
    // Constructor
    Inventory() : head(nullptr) {}

    // Destructor
    ~Inventory();

    // Copy constructor and assignment operator disabled
    Inventory(const Inventory &other) = delete;
    Inventory &operator=(const Inventory &other) = delete;

    // Member functions
    void addBook(Book *bookPtr);
    void displayAll() const;
    void removeBook(const std::string &title);
    Book *findBook(const std::string &title) const;
    size_t getBookCount() const;
    bool isEmpty() const;
};

#endif
