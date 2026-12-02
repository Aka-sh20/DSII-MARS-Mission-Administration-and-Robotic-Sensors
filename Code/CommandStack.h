#ifndef COMMAND_STACK_H
#define COMMAND_STACK_H

#include "LinkedList.h"

template <typename T>
class CommandStack
{
public:
    void push(const T& item);
    const T* top() const;
    bool pop();
    vector<T> getItems() const;

private:
    LinkedList<T> items;
};

#include "CommandStack.tpp"

#endif
