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

#include <utility>

// Start with an empty list and set both end pointers to nullptr.
template <typename T>
LinkedList<T>::LinkedList() : firstPtr(nullptr), lastPtr(nullptr)
{
}

// Make a separate copy of every node in the other list.
template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) : firstPtr(nullptr), lastPtr(nullptr)
{
    // Give the copy its own nodes in the same order.
    LinkedList<T> copy;
    const Node* currentPtr = other.getFirstPtr();

    while (currentPtr != nullptr)
    {
        copy.insertBack(currentPtr->getValue());
        currentPtr = currentPtr->getNextPtr();
    }

    swapNodes(copy);
}

// Replace this list with its own copy of the other list.
template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other)
{
    if (this != &other)
    {
        LinkedList<T> copy(other);
        swapNodes(copy);
    }

    return *this;
}

// Delete all nodes when the list is destroyed.
template <typename T>
LinkedList<T>::~LinkedList()
{
    clear();
}

// Add a new node before the current first node.
template <typename T>
void LinkedList<T>::insertFront(const T& value)
{
    Node* newNodePtr = new Node(value);
    newNodePtr->setNextPtr(this->firstPtr);
    setFirstPtr(newNodePtr);

    if (getLastPtr() == nullptr)
    {
        setLastPtr(newNodePtr);
    }
}

// Add a new node after the current last node.
template <typename T>
void LinkedList<T>::insertBack(const T& value)
{
    Node* newNodePtr = new Node(value);

    if (getLastPtr() == nullptr)
    {
        setFirstPtr(newNodePtr);
    }
    else
    {
        this->lastPtr->setNextPtr(newNodePtr);
    }

    setLastPtr(newNodePtr);
}

// Return a pointer to the first value, or nullptr if the list is empty.
template <typename T>
const T* LinkedList<T>::front() const
{
    if (this->firstPtr == nullptr)
    {
        return nullptr;
    }

    return &this->firstPtr->getValue();
}

// Delete the first node and update the end pointers if needed.
template <typename T>
bool LinkedList<T>::removeFront()
{
    if (this->firstPtr == nullptr)
    {
        return false;
    }

    Node* oldFirstPtr = this->firstPtr;
    setFirstPtr(this->firstPtr->getNextPtr());
    delete oldFirstPtr;

    if (this->firstPtr == nullptr)
    {
        setLastPtr(nullptr);
    }

    return true;
}

// Delete the first matching value and reconnect the surrounding nodes.
template <typename T>
bool LinkedList<T>::remove(const T& value)
{
    Node* previousPtr = nullptr;
    Node* currentPtr = this->firstPtr;

    while (currentPtr != nullptr && !(currentPtr->getValue() == value))
    {
        previousPtr = currentPtr;
        currentPtr = currentPtr->getNextPtr();
    }

    if (currentPtr == nullptr)
    {
        return false;
    }

    if (previousPtr == nullptr)
    {
        return removeFront();
    }

    previousPtr->setNextPtr(currentPtr->getNextPtr());

    if (currentPtr == this->lastPtr)
    {
        setLastPtr(previousPtr);
    }

    delete currentPtr;
    return true;
}

// Copy the values into a vector from first to last.
template <typename T>
vector<T> LinkedList<T>::getItems() const
{
    vector<T> items;
    const Node* currentPtr = this->firstPtr;

    while (currentPtr != nullptr)
    {
        items.push_back(currentPtr->getValue());
        currentPtr = currentPtr->getNextPtr();
    }

    return items;
}

// Remove all nodes from the list.
template <typename T>
void LinkedList<T>::clear()
{
    while (this->firstPtr != nullptr)
    {
        removeFront();
    }
}

// Exchange the first and last pointers with another list.
template <typename T>
void LinkedList<T>::swapNodes(LinkedList<T>& other)
{
    swap(this->firstPtr, other.firstPtr);
    swap(this->lastPtr, other.lastPtr);
}

// Return a pointer to the first node.
template <typename T>
const typename LinkedList<T>::Node* LinkedList<T>::getFirstPtr() const
{
    return this->firstPtr;
}

// Return a pointer to the last node.
template <typename T>
const typename LinkedList<T>::Node* LinkedList<T>::getLastPtr() const
{
    return this->lastPtr;
}

// Update the pointer that marks the start of the list.
template <typename T>
void LinkedList<T>::setFirstPtr(Node* const nodePtr)
{
    this->firstPtr = nodePtr;
}

// Update the pointer that marks the end of the list.
template <typename T>
void LinkedList<T>::setLastPtr(Node* const nodePtr)
{
    this->lastPtr = nodePtr;
}

// Check whether both lists have the same values in the same order.
template <typename T>
bool LinkedList<T>::operator==(const LinkedList<T>& other) const
{
    const Node* leftPtr = getFirstPtr();
    const Node* rightPtr = other.getFirstPtr();

    while (leftPtr != nullptr && rightPtr != nullptr)
    {
        if (!(leftPtr->getValue() == rightPtr->getValue()))
        {
            return false;
        }
        leftPtr = leftPtr->getNextPtr();
        rightPtr = rightPtr->getNextPtr();
    }

    return leftPtr == nullptr && rightPtr == nullptr;
}
