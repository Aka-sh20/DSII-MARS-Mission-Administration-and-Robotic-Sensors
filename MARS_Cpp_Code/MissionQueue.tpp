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

// Add an item to the back of the queue.
template <typename T>
void MissionQueue<T>::enqueue(const T& item)
{
    this->items.insertBack(item);
}

// Copy out the first item and remove it if the queue has one.
template <typename T>
bool MissionQueue<T>::dequeue(T& item)
{
    const T* firstItemPtr = front();

    if (firstItemPtr == nullptr)
    {
        return false;
    }

    item = *firstItemPtr;
    return removeNext();
}

// Return a pointer to the first item, or nullptr if the queue is empty.
template <typename T>
const T* MissionQueue<T>::front() const
{
    return this->items.front();
}

// Remove the first item without copying it out.
template <typename T>
bool MissionQueue<T>::removeNext()
{
    return this->items.removeFront();
}

// Remove the first matching item from the queue.
template <typename T>
bool MissionQueue<T>::cancel(const T& item)
{
    return this->items.remove(item);
}

// Copy the items in the order they would be removed.
template <typename T>
vector<T> MissionQueue<T>::getItems() const
{
    return this->items.getItems();
}

// Exchange the contents of this queue with another queue.
template <typename T>
void MissionQueue<T>::swapWith(MissionQueue<T>& other)
{
    this->items.swapNodes(other.items);
}

// Replace the queue with these items in the given order.
template <typename T>
void MissionQueue<T>::setItems(const vector<T>& values)
{
    LinkedList<T> replacement;
    typename vector<T>::size_type index = 0;
    while (index < values.size())
    {
        replacement.insertBack(values[index]);
        ++index;
    }
    this->items.swapNodes(replacement);
}

// Check whether both queues have the same items in the same order.
template <typename T>
bool MissionQueue<T>::operator==(const MissionQueue<T>& other) const
{
    return this->items == other.items;
}
