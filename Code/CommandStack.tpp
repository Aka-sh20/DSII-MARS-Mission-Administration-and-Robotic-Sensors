template <typename T>
void CommandStack<T>::push(const T& item)
{
    items.insertFront(item);
}

template <typename T>
const T* CommandStack<T>::top() const
{
    return items.front();
}

template <typename T>
bool CommandStack<T>::pop()
{
    return items.removeFront();
}

template <typename T>
vector<T> CommandStack<T>::getItems() const
{
    return items.getItems();
}
