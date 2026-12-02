#include <utility>

template <typename T>
LinkedList<T>::LinkedList() : first(nullptr), last(nullptr)
{
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) : first(nullptr), last(nullptr)
{
    // Give the copy its own nodes in the same order.
    LinkedList<T> copy;
    const Node* current = other.first;

    while (current != nullptr)
    {
        copy.insertBack(current->getValue());
        current = current->getNext();
    }

    swapNodes(copy);
}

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

template <typename T>
LinkedList<T>::~LinkedList()
{
    clear();
}

template <typename T>
void LinkedList<T>::insertFront(const T& value)
{
    Node* newNode = new Node(value);
    newNode->setNext(first);
    first = newNode;

    if (last == nullptr)
    {
        last = newNode;
    }
}

template <typename T>
void LinkedList<T>::insertBack(const T& value)
{
    Node* newNode = new Node(value);

    if (last == nullptr)
    {
        first = newNode;
    }
    else
    {
        last->setNext(newNode);
    }

    last = newNode;
}

template <typename T>
const T* LinkedList<T>::front() const
{
    if (first == nullptr)
    {
        return nullptr;
    }

    return &first->getValue();
}

template <typename T>
bool LinkedList<T>::removeFront()
{
    if (first == nullptr)
    {
        return false;
    }

    Node* oldFirst = first;
    first = first->getNext();
    delete oldFirst;

    if (first == nullptr)
    {
        last = nullptr;
    }

    return true;
}

template <typename T>
bool LinkedList<T>::remove(const T& value)
{
    Node* previous = nullptr;
    Node* current = first;

    while (current != nullptr && !(current->getValue() == value))
    {
        previous = current;
        current = current->getNext();
    }

    if (current == nullptr)
    {
        return false;
    }

    if (previous == nullptr)
    {
        return removeFront();
    }

    previous->setNext(current->getNext());

    if (current == last)
    {
        last = previous;
    }

    delete current;
    return true;
}

template <typename T>
vector<T> LinkedList<T>::getItems() const
{
    vector<T> items;
    const Node* current = first;

    while (current != nullptr)
    {
        items.push_back(current->getValue());
        current = current->getNext();
    }

    return items;
}

template <typename T>
void LinkedList<T>::clear()
{
    while (first != nullptr)
    {
        removeFront();
    }
}

template <typename T>
void LinkedList<T>::swapNodes(LinkedList<T>& other)
{
    swap(first, other.first);
    swap(last, other.last);
}
