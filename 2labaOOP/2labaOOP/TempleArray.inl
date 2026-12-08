
template <class T>
TempleArray<T>::TempleArray()
    : data_(nullptr), size_(0), capacity_(0)
{
}

template <class T>
TempleArray<T>::TempleArray(const T* array, int size)
    : data_(nullptr), size_(0), capacity_(0)
{
    if (size < 0 || (size > 0 && array == nullptr))
        throw std::invalid_argument("Некорректный массив");

    if (size > 0)
    {
        data_ = new T[size];

        for (int i = 0; i < size; i++)
            data_[i] = array[i];

        size_ = size;
        capacity_ = size;
    }
}

template <class T>
TempleArray<T>::TempleArray(const TempleArray& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_)
{
    if (capacity_ > 0)
    {
        data_ = new T[capacity_];

        for (int i = 0; i < size_; i++)
            data_[i] = other.data_[i];
    }
}

template <class T>
TempleArray<T>::~TempleArray()
{
    delete[] data_;
}

template <class T>
TempleArray<T>& TempleArray<T>::operator=(const TempleArray& other)
{
    if (this != &other)
    {
        TempleArray temp(other);

        std::swap(data_, temp.data_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }

    return *this;
}

template <class T>
int TempleArray<T>::getSize() const
{
    return size_;
}

template <class T>
int TempleArray<T>::getCapacity() const
{
    return capacity_;
}

template <class T>
T& TempleArray<T>::operator[](int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

template <class T>
const T& TempleArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

template <class T>
void TempleArray<T>::add(const T& value)
{
    if (size_ == capacity_)
    {
        int newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
        changeCapacity(newCapacity);
    }

    data_[size_] = value;
    size_++;
}

template <class T>
TempleArray<T>& TempleArray<T>::operator+=(const T& value)
{
    add(value);
    return *this;
}

template <class T>
void TempleArray<T>::insertAt(int index, const T& value)
{
    if (index < 0 || index > size_)
        throw std::out_of_range("Некорректный индекс");

    if (size_ == capacity_)
    {
        int newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
        changeCapacity(newCapacity);
    }

    for (int i = size_; i > index; i--)
        data_[i] = data_[i - 1];

    data_[index] = value;
    size_++;
}

template <class T>
void TempleArray<T>::removeAt(int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    for (int i = index; i < size_ - 1; i++)
        data_[i] = data_[i + 1];

    size_--;
    shrinkIfNeeded();
}

template <class T>
int TempleArray<T>::removeAllByValue(const T& value)
{
    int removed = 0;
    int newSize = 0;

    for (int i = 0; i < size_; i++)
    {
        if (data_[i] == value)
            removed++;
        else
            data_[newSize++] = data_[i];
    }

    size_ = newSize;
    shrinkIfNeeded();

    return removed;
}

template <class T>
void TempleArray<T>::sort()
{
    std::sort(begin(), end());
}

template <class T>
T TempleArray<T>::findMin() const
{
    if (size_ == 0)
        throw std::runtime_error("Массив пуст");

    T result = data_[0];

    for (int i = 1; i < size_; i++)
        if (data_[i] < result)
            result = data_[i];

    return result;
}

template <class T>
T TempleArray<T>::findMax() const
{
    if (size_ == 0)
        throw std::runtime_error("Массив пуст");

    T result = data_[0];

    for (int i = 1; i < size_; i++)
        if (data_[i] > result)
            result = data_[i];

    return result;
}

template <class T>
typename TempleArray<T>::iterator TempleArray<T>::begin()
{
    return data_;
}

template <class T>
typename TempleArray<T>::iterator TempleArray<T>::end()
{
    return data_ ? data_ + size_ : nullptr;
}

template <class T>
typename TempleArray<T>::iterator
TempleArray<T>::erase(iterator first, iterator last)
{
    int firstIndex = -1;
    int lastIndex = -1;

    for (int i = 0; i <= size_; i++)
    {
        iterator current = data_ ? data_ + i : nullptr;

        if (current == first)
            firstIndex = i;

        if (current == last)
            lastIndex = i;
    }

    if (firstIndex < 0 || lastIndex < 0 ||
        firstIndex > lastIndex)
        throw std::out_of_range("Некорректный диапазон");

    int count = lastIndex - firstIndex;

    for (int i = 0; i < count; i++)
        removeAt(firstIndex);

    return data_ ? data_ + firstIndex : nullptr;
}

template <class T>
typename TempleArray<T>::iterator
TempleArray<T>::insert(iterator position, const T& value)
{
    int index = -1;

    for (int i = 0; i <= size_; i++)
    {
        iterator current = data_ ? data_ + i : nullptr;

        if (current == position)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
        throw std::out_of_range("Некорректный итератор");

    insertAt(index, value);

    return data_ + index;
}

template <class T>
TempleArray<T> TempleArray<T>::operator+(const TempleArray& other) const
{
    TempleArray result(*this);

    for (int i = 0; i < other.size_; i++)
        result.add(other.data_[i]);

    return result;
}

template <class T>
void TempleArray<T>::changeCapacity(int newCapacity)
{
    T* newData = new T[newCapacity];

    for (int i = 0; i < size_; i++)
        newData[i] = data_[i];

    delete[] data_;

    data_ = newData;
    capacity_ = newCapacity;
}

template <class T>
void TempleArray<T>::shrinkIfNeeded()
{
    if (capacity_ > 4 && size_ <= capacity_ / 4)
    {
        int newCapacity = capacity_ / 2;

        if (newCapacity < 4)
            newCapacity = 4;

        changeCapacity(newCapacity);
    }
}

template <class T>
std::ostream& operator<<(std::ostream& out,
    const TempleArray<T>& array)
{
    for (int i = 0; i < array.size_; i++)
        out << array.data_[i] << " ";

    return out;
}

template <class T>
std::istream& operator>>(std::istream& in,
    TempleArray<T>& array)
{
    int n;

    if (!(in >> n) || n < 0)
    {
        in.setstate(std::ios::failbit);
        return in;
    }

    TempleArray<T> temp;

    for (int i = 0; i < n; i++)
    {
        T value;

        if (!(in >> value))
            return in;

        temp.add(value);
    }

    array = temp;

    return in;
}
