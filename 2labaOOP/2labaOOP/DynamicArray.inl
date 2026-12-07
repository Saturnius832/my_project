// Реализация шаблонного класса DynamicArray

template <class T>
DynamicArray<T>::DynamicArray()
    : data_(nullptr), size_(0), capacity_(0)
{
}

template <class T>
DynamicArray<T>::DynamicArray(const T* array, int size)
    : data_(nullptr), size_(0), capacity_(0)
{
    if (size < 0 || (size > 0 && array == nullptr))
        throw std::invalid_argument("Некорректный массив");

    if (size > 0)
    {
        std::unique_ptr<T[]> newData(new T[size]);

        for (int i = 0; i < size; i++)
            newData[i] = array[i];

        data_ = newData.release();
        size_ = size;
        capacity_ = size;
    }
}

template <class T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : data_(nullptr), size_(0), capacity_(0)
{
    if (other.capacity_ > 0)
    {
        std::unique_ptr<T[]> newData(new T[other.capacity_]);

        for (int i = 0; i < other.size_; i++)
            newData[i] = other.data_[i];

        data_ = newData.release();
        size_ = other.size_;
        capacity_ = other.capacity_;
    }
}

template <class T>
DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept
    : data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template <class T>
DynamicArray<T>::~DynamicArray()
{
    delete[] data_;
}

template <class T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other)
{
    if (this != &other)
    {
        DynamicArray temp(other);
        swap(temp);
    }

    return *this;
}

template <class T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& other) noexcept
{
    if (this != &other)
    {
        delete[] data_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

template <class T>
int DynamicArray<T>::getSize() const
{
    return size_;
}

template <class T>
int DynamicArray<T>::getCapacity() const
{
    return capacity_;
}

template <class T>
void DynamicArray<T>::swap(DynamicArray& other) noexcept
{
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

template <class T>
T& DynamicArray<T>::operator[](int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

template <class T>
const T& DynamicArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

template <class T>
void DynamicArray<T>::pushBack(const T& value)
{
    T temp(value);

    if (size_ == capacity_)
        changeCapacity(getExpandedCapacity());

    data_[size_] = temp;
    size_++;
}

template <class T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& value)
{
    pushBack(value);
    return *this;
}

template <class T>
DynamicArray<T> DynamicArray<T>::operator+(const T& value) const
{
    DynamicArray result(*this);
    result.pushBack(value);
    return result;
}

template <class T>
DynamicArray<T> DynamicArray<T>::operator+(const DynamicArray& other) const
{
    DynamicArray result(*this);
    result += other;
    return result;
}

template <class T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& other)
{
    if (this == &other)
    {
        DynamicArray temp(other);

        for (int i = 0; i < temp.size_; i++)
            pushBack(temp.data_[i]);
    }
    else
    {
        for (int i = 0; i < other.size_; i++)
            pushBack(other.data_[i]);
    }

    return *this;
}

template <class T>
bool DynamicArray<T>::operator==(const DynamicArray& other) const
{
    if (size_ != other.size_)
        return false;

    for (int i = 0; i < size_; i++)
    {
        if (!(data_[i] == other.data_[i]))
            return false;
    }

    return true;
}

template <class T>
bool DynamicArray<T>::operator!=(const DynamicArray& other) const
{
    return !(*this == other);
}

template <class T>
int DynamicArray<T>::find(const T& value) const
{
    for (int i = 0; i < size_; i++)
    {
        if (data_[i] == value)
            return i;
    }

    return -1;
}

template <class T>
void DynamicArray<T>::insert(int index, const T& value)
{
    if (index < 0 || index > size_)
        throw std::out_of_range("Некорректный индекс");

    T temp(value);

    if (size_ == capacity_)
        changeCapacity(getExpandedCapacity());

    for (int i = size_; i > index; i--)
        data_[i] = data_[i - 1];

    data_[index] = temp;
    size_++;
}

template <class T>
void DynamicArray<T>::removeAt(int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    for (int i = index; i < size_ - 1; i++)
        data_[i] = data_[i + 1];

    size_--;
    shrinkIfNeeded();
}

template <class T>
bool DynamicArray<T>::remove(const T& value)
{
    int index = find(value);

    if (index == -1)
        return false;

    removeAt(index);
    return true;
}

template <class T>
int DynamicArray<T>::removeAll(const T& value)
{
    int removed = 0;
    int newSize = 0;

    for (int i = 0; i < size_; i++)
    {
        if (data_[i] == value)
        {
            removed++;
        }
        else
        {
            data_[newSize] = data_[i];
            newSize++;
        }
    }

    size_ = newSize;
    shrinkIfNeeded();

    return removed;
}

template <class T>
bool DynamicArray<T>::getMin(T& result) const
{
    if (size_ == 0)
        return false;

    result = data_[0];

    for (int i = 1; i < size_; i++)
    {
        if (data_[i] < result)
            result = data_[i];
    }

    return true;
}

template <class T>
bool DynamicArray<T>::getMax(T& result) const
{
    if (size_ == 0)
        return false;

    result = data_[0];

    for (int i = 1; i < size_; i++)
    {
        if (data_[i] > result)
            result = data_[i];
    }

    return true;
}

template <class T>
void DynamicArray<T>::sort()
{
    if (size_ > 1)
        std::sort(begin(), end());
}

template <class T>
typename DynamicArray<T>::iterator DynamicArray<T>::begin()
{
    return data_;
}

template <class T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::begin() const
{
    return data_;
}

template <class T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cbegin() const
{
    return data_;
}

template <class T>
typename DynamicArray<T>::iterator DynamicArray<T>::end()
{
    return data_ ? data_ + size_ : nullptr;
}

template <class T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::end() const
{
    return data_ ? data_ + size_ : nullptr;
}

template <class T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cend() const
{
    return data_ ? data_ + size_ : nullptr;
}

template <class T>
typename DynamicArray<T>::iterator
DynamicArray<T>::insert(iterator position, const T& value)
{
    int index = getPositionIndex(position, true);

    insert(index, value);

    return data_ + index;
}

template <class T>
typename DynamicArray<T>::iterator
DynamicArray<T>::erase(iterator position)
{
    int index = getPositionIndex(position, false);

    removeAt(index);

    if (index < size_)
        return data_ + index;

    return end();
}

template <class T>
typename DynamicArray<T>::iterator
DynamicArray<T>::erase(iterator first, iterator last)
{
    int firstIndex = getPositionIndex(first, true);
    int lastIndex = getPositionIndex(last, true);

    if (firstIndex > lastIndex)
        throw std::invalid_argument("Некорректный диапазон");

    int count = lastIndex - firstIndex;

    for (int i = 0; i < count; i++)
        removeAt(firstIndex);

    if (firstIndex < size_)
        return data_ + firstIndex;

    return end();
}

template <class T>
int DynamicArray<T>::getPositionIndex(iterator position, bool allowEnd) const
{
    if (position == end() && allowEnd)
        return size_;

    for (int i = 0; i < size_; i++)
    {
        if (position == data_ + i)
            return i;
    }

    throw std::out_of_range("Некорректный итератор");
}

template <class T>
int DynamicArray<T>::getExpandedCapacity() const
{
    if (capacity_ == 0)
        return 4;

    if (capacity_ > std::numeric_limits<int>::max() / 2)
        throw std::length_error("Массив слишком большой");

    return capacity_ * 2;
}

template <class T>
void DynamicArray<T>::changeCapacity(int newCapacity)
{
    if (newCapacity < size_ || newCapacity < 0)
        throw std::invalid_argument("Некорректная вместимость");

    if (newCapacity == capacity_)
        return;

    if (newCapacity == 0)
    {
        delete[] data_;
        data_ = nullptr;
        capacity_ = 0;
        return;
    }

    std::unique_ptr<T[]> newData(new T[newCapacity]);

    for (int i = 0; i < size_; i++)
        newData[i] = data_[i];

    delete[] data_;

    data_ = newData.release();
    capacity_ = newCapacity;
}

template <class T>
void DynamicArray<T>::shrinkIfNeeded()
{
    if (capacity_ > 4 && size_ <= capacity_ / 4)
    {
        int newCapacity = capacity_ / 2;

        if (newCapacity < 4)
            newCapacity = 4;

        if (newCapacity < size_)
            newCapacity = size_;

        changeCapacity(newCapacity);
    }
}

template <class T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& array)
{
    for (int i = 0; i < array.size_; i++)
        out << array.data_[i] << " ";

    return out;
}

template <class T>
std::istream& operator>>(std::istream& in, DynamicArray<T>& array)
{
    int size;

    if (!(in >> size) || size < 0)
    {
        in.setstate(std::ios::failbit);
        return in;
    }

    DynamicArray<T> temp;

    for (int i = 0; i < size; i++)
    {
        T value;

        if (!(in >> value))
            return in;

        temp.pushBack(value);
    }

    array.swap(temp);
    return in;
}