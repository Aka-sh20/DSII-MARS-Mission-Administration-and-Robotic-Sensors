#ifndef MISSION_QUEUE_H
#define MISSION_QUEUE_H

#include "LinkedList.h"

template <typename T>
class MissionQueue
{
public:
    void enqueue(const T& item);
    bool dequeue(T& item);
    const T* front() const;
    bool removeNext();
    bool cancel(const T& item);
    vector<T> getItems() const;
    void swapWith(MissionQueue<T>& other);

private:
    LinkedList<T> items;
};

#include "MissionQueue.tpp"

#endif
