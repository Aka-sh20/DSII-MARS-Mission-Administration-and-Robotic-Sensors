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

#ifndef COMMAND_STACK_H
#define COMMAND_STACK_H

#include "LinkedList.h"

template <typename T>
class CommandStack
{
public:
    // Start with an empty command stack.
    CommandStack() = default;
    // Copy the stack from another object of the same type.
    CommandStack(const CommandStack<T>& other) = default;

    // Put an item on top of the stack.
    void push(const T& item);
    // Look at the top item and return nullptr if the stack is empty.
    const T* top() const;
    // Remove the top item if the stack has one.
    bool pop();
    // Return a copy of the items, starting at the top.
    vector<T> getItems() const;
    // Replace the stack with the given items in top-to-bottom order.
    void setItems(const vector<T>& values);
    // Check whether the stacks contain the same items in the same order.
    bool operator==(const CommandStack<T>& other) const;

private:
    LinkedList<T> items;
};

#include "CommandStack.tpp"

#endif
