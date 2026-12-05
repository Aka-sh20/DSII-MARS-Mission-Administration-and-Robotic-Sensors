/////////////////////////////////////////////////////////
// Name: Akashkumar Dilipbhai Patel
// Course Name: Data Structure II
// Professor Name: Dr G
// Semester: Fall
// year: 2026
// description: Part of MARS, a C++ project that manages robots, sensors, and missions.
// Reference: I used ChatGPT, Stack Overflow, my lecture notes, and GeeksforGeeks as references while working on
//            this project.
/////////////////////////////////////////////////////////

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <vector>

using namespace std;

template <typename T>
class LinkedList
{
public:
    // Start with an empty list and set both end pointers to nullptr.
    LinkedList();
    // Make a separate copy of every node in the other list.
    LinkedList(const LinkedList<T>& other);
    // Replace this list with its own copy of the other list.
    LinkedList<T>& operator=(const LinkedList<T>& other);
    // Delete all nodes when the list is destroyed.
    ~LinkedList();

    // Add a new node before the current first node.
    void insertFront(const T& value);
    // Add a new node after the current last node.
    void insertBack(const T& value);
    // Return a pointer to the first value, or nullptr if the list is empty.
    const T* front() const;
    // Delete the first node and update the end pointers if needed.
    bool removeFront();
    // Delete the first matching value and reconnect the surrounding nodes.
    bool remove(const T& value);
    // Copy the values into a vector from first to last.
    vector<T> getItems() const;
    // Exchange the first and last pointers with another list.
    void swapNodes(LinkedList<T>& other);
    // Check whether both lists have the same values in the same order.
    bool operator==(const LinkedList<T>& other) const;

private:
    class Node
    {
    public:
        // Store one value and start with no next node.
        Node(const T& item) : value(item), nextPtr(nullptr)
        {
        }

        // Read the value stored in this node.
        const T& getValue() const
        {
            return this->value;
        }

        // Return the pointer to the next node.
        Node* getNextPtr() const
        {
            return this->nextPtr;
        }

        // Replace the value in this node.
        void setValue(const T& newValue)
        {
            this->value = newValue;
        }

        // Change the pointer that connects this node to the next node.
        void setNextPtr(Node* const newNextPtr)
        {
            this->nextPtr = newNextPtr;
        }

    private:
        T value;
        Node* nextPtr;
    };

    Node* firstPtr;
    Node* lastPtr;

    // Return a pointer to the first node.
    const Node* getFirstPtr() const;
    // Return a pointer to the last node.
    const Node* getLastPtr() const;
    // Update the pointer that marks the start of the list.
    void setFirstPtr(Node* const nodePtr);
    // Update the pointer that marks the end of the list.
    void setLastPtr(Node* const nodePtr);
    // Remove all nodes from the list.
    void clear();
};

#include "LinkedList.tpp"

#endif
