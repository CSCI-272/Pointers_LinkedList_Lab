#include "Inventory.h"
#include <iostream>
#include <algorithm>

// Destructor: traverse the list and delete all nodes and books
Inventory::~Inventory()
{
    Node *current = head;
    while (current)
    {
        Node *nextNode = current->next;
        delete current->data; // delete Book object
        delete current;       // delete Node
        current = nextNode;
    }
}

// Add a book while keeping list sorted alphabetically by title
void Inventory::addBook(Book *bookPtr)
{
    if (!bookPtr)
        return;

    Node *newNode = new Node(bookPtr);

    if (!head || bookPtr->getTitle() < head->data->getTitle())
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    Node *current = head;
    while (current->next && current->next->data->getTitle() < bookPtr->getTitle())
    {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

// Display all books
void Inventory::displayAll() const
{
    if (!head)
    {
        std::cout << "No books in inventory.\n";
        return;
    }

    Node *current = head;
    int count = 1;
    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    while (current)
    {
        std::cout << "Book #" << count++ << ":\n";
        current->data->displayInfo();
        current = current->next;
    }
}

// Remove a book by title
void Inventory::removeBook(const std::string &title)
{
    if (!head)
        return;

    if (head->data->getTitle() == title)
    {
        Node *temp = head;
        head = head->next;
        delete temp->data;
        delete temp;
        std::cout << "Book '" << title << "' removed.\n";
        return;
    }

    Node *current = head;
    while (current->next && current->next->data->getTitle() != title)
    {
        current = current->next;
    }

    if (current->next)
    {
        Node *temp = current->next;
        current->next = temp->next;
        delete temp->data;
        delete temp;
        std::cout << "Book '" << title << "' removed.\n";
    }
    else
    {
        std::cout << "Book '" << title << "' not found.\n";
    }
}

// Find a book by title
Book *Inventory::findBook(const std::string &title) const
{
    Node *current = head;
    while (current)
    {
        if (current->data->getTitle() == title)
            return current->data;
        current = current->next;
    }
    return nullptr;
}

// Count books
size_t Inventory::getBookCount() const
{
    size_t count = 0;
    Node *current = head;
    while (current)
    {
        count++;
        current = current->next;
    }
    return count;
}

// Check if inventory is empty
bool Inventory::isEmpty() const
{
    return head == nullptr;
}
