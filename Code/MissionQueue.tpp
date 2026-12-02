template <typename T>
void MissionQueue<T>::enqueue(const T& item)
{
    items.insertBack(item);
}

template <typename T>
bool MissionQueue<T>::dequeue(T& item)
{
    const T* firstItem = front();

    if (firstItem == nullptr)
    {
        return false;
    }

    item = *firstItem;
    return removeNext();
}

template <typename T>
const T* MissionQueue<T>::front() const
{
    return items.front();
}

template <typename T>
bool MissionQueue<T>::removeNext()
{
    return items.removeFront();
}

template <typename T>
bool MissionQueue<T>::cancel(const T& item)
{
    return items.remove(item);
}

template <typename T>
vector<T> MissionQueue<T>::getItems() const
{
    return items.getItems();
}

template <typename T>
void MissionQueue<T>::swapWith(MissionQueue<T>& other)
{
    items.swapNodes(other.items);
}
