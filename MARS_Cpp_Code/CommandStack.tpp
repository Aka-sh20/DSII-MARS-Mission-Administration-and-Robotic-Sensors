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

// Put an item on top of the stack.
template <typename T>
void CommandStack<T>::push(const T& item)
{
    this->items.insertFront(item);
}

// Look at the top item and return nullptr if the stack is empty.
template <typename T>
const T* CommandStack<T>::top() const
{
    return this->items.front();
}

// Remove the top item if the stack has one.
template <typename T>
bool CommandStack<T>::pop()
{
    return this->items.removeFront();
}

// Return a copy of the items, starting at the top.
template <typename T>
vector<T> CommandStack<T>::getItems() const
{
    return this->items.getItems();
}

// Replace the stack with the given items in top-to-bottom order.
template <typename T>
void CommandStack<T>::setItems(const vector<T>& values)
{
    LinkedList<T> replacement;
    // getItems() lists the top first, so copy in that same order.
    typename vector<T>::size_type index = 0;
    while (index < values.size())
    {
        replacement.insertBack(values[index]);
        ++index;
    }
    this->items.swapNodes(replacement);
}

// Check whether the stacks contain the same items in the same order.
template <typename T>
bool CommandStack<T>::operator==(const CommandStack<T>& other) const
{
    return this->items == other.items;
}
