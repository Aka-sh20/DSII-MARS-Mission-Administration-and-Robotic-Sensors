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

#ifndef MISSION_QUEUE_H
#define MISSION_QUEUE_H

#include "LinkedList.h"

template <typename T>
class MissionQueue
{
public:
    // Start with an empty mission queue.
    MissionQueue() = default;
    // Copy the queue from another object of the same type.
    MissionQueue(const MissionQueue<T>& other) = default;

    // Add an item to the back of the queue.
    void enqueue(const T& item);
    // Copy out the first item and remove it if the queue has one.
    bool dequeue(T& item);
    // Return a pointer to the first item, or nullptr if the queue is empty.
    const T* front() const;
    // Remove the first item without copying it out.
    bool removeNext();
    // Remove the first matching item from the queue.
    bool cancel(const T& item);
    // Copy the items in the order they would be removed.
    vector<T> getItems() const;
    // Replace the queue with these items in the given order.
    void setItems(const vector<T>& values);
    // Check whether both queues have the same items in the same order.
    bool operator==(const MissionQueue<T>& other) const;
    // Exchange the contents of this queue with another queue.
    void swapWith(MissionQueue<T>& other);

private:
    LinkedList<T> items;
};

#include "MissionQueue.tpp"

#endif
