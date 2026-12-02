#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <vector>

using namespace std;

template <typename T>
class LinkedList
{
public:
    LinkedList();
    LinkedList(const LinkedList<T>& other);
    LinkedList<T>& operator=(const LinkedList<T>& other);
    ~LinkedList();

    void insertFront(const T& value);
    void insertBack(const T& value);
    const T* front() const;
    bool removeFront();
    bool remove(const T& value);
    vector<T> getItems() const;
    void swapNodes(LinkedList<T>& other);

private:
    class Node
    {
    public:
        Node(const T& item) : value(item), next(nullptr)
        {
        }

        const T& getValue() const
        {
            return value;
        }

        Node* getNext() const
        {
            return next;
        }

        void setNext(Node* nextNode)
        {
            next = nextNode;
        }

    private:
        T value;
        Node* next;
    };

    Node* first;
    Node* last;

    void clear();
};

#include "LinkedList.tpp"

#endif
