
IntArray::IntArray()
    : data_(nullptr), size_(0), capacity_(0)
{
}

IntArray::IntArray(const int* array, int size)
    : data_(nullptr), size_(0), capacity_(0)
{
    if (size < 0 || (size > 0 && array == nullptr))
        throw std::invalid_argument("Некорректный массив");

    if (size > 0)
    {
        data_ = new int[size];

        for (int i = 0; i < size; i++)
            data_[i] = array[i];

        size_ = size;
        capacity_ = size;
    }
}

IntArray::IntArray(const IntArray& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_)
{
    if (capacity_ > 0)
    {
        data_ = new int[capacity_];

        for (int i = 0; i < size_; i++)
            data_[i] = other.data_[i];
    }
}

IntArray::~IntArray()
{
    delete[] data_;
}

IntArray& IntArray::operator=(const IntArray& other)
{
    if (this != &other)
    {
        int* newData = nullptr;

        if (other.capacity_ > 0)
        {
            newData = new int[other.capacity_];

            for (int i = 0; i < other.size_; i++)
                newData[i] = other.data_[i];
        }

        delete[] data_;

        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }

    return *this;
}

int IntArray::getSize() const
{
    return size_;
}

int IntArray::getCapacity() const
{
    return capacity_;
}

int& IntArray::operator[](int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

const int& IntArray::operator[](int index) const
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    return data_[index];
}

void IntArray::pushBack(int value)
{
    if (size_ == capacity_)
    {
        int newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        changeCapacity(newCapacity);
    }

    data_[size_] = value;
    size_++;
}

IntArray& IntArray::operator+=(int value)
{
    pushBack(value);
    return *this;
}

void IntArray::insertAt(int index, int value)
{
    if (index < 0 || index > size_)
        throw std::out_of_range("Некорректный индекс");

    if (size_ == capacity_)
    {
        int newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        changeCapacity(newCapacity);
    }

    for (int i = size_; i > index; i--)
        data_[i] = data_[i - 1];

    data_[index] = value;
    size_++;
}

void IntArray::removeAt(int index)
{
    if (index < 0 || index >= size_)
        throw std::out_of_range("Некорректный индекс");

    for (int i = index; i < size_ - 1; i++)
        data_[i] = data_[i + 1];

    size_--;
    shrinkIfNeeded();
}

int IntArray::removeAllByValue(int value)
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

void IntArray::sort()
{
    std::sort(begin(), end());
}

int IntArray::findMin() const
{
    if (size_ == 0)
        throw std::runtime_error("Массив пуст");

    int minimum = data_[0];

    for (int i = 1; i < size_; i++)
    {
        if (data_[i] < minimum)
            minimum = data_[i];
    }

    return minimum;
}

int IntArray::findMax() const
{
    if (size_ == 0)
        throw std::runtime_error("Массив пуст");

    int maximum = data_[0];

    for (int i = 1; i < size_; i++)
    {
        if (data_[i] > maximum)
            maximum = data_[i];
    }

    return maximum;
}

IntArray::iterator IntArray::begin()
{
    return data_;
}

IntArray::iterator IntArray::end()
{
    return data_ ? data_ + size_ : nullptr;
}

IntArray::iterator IntArray::erase(iterator first, iterator last)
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

    if (firstIndex == -1 || lastIndex == -1 ||
        firstIndex > lastIndex || lastIndex > size_)
        throw std::out_of_range("Некорректный диапазон");

    int count = lastIndex - firstIndex;

    for (int i = 0; i < count; i++)
        removeAt(firstIndex);

    return data_ ? data_ + firstIndex : nullptr;
}

IntArray::iterator IntArray::insert(iterator position, int value)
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

IntArray IntArray::operator+(const IntArray& other) const
{
    IntArray result(*this);

    for (int i = 0; i < other.size_; i++)
        result.pushBack(other.data_[i]);

    return result;
}

void IntArray::changeCapacity(int newCapacity)
{
    int* newData = nullptr;

    if (newCapacity > 0)
    {
        newData = new int[newCapacity];

        for (int i = 0; i < size_; i++)
            newData[i] = data_[i];
    }

    delete[] data_;

    data_ = newData;
    capacity_ = newCapacity;
}

void IntArray::shrinkIfNeeded()
{
    if (capacity_ > 4 && size_ <= capacity_ / 4)
    {
        int newCapacity = capacity_ / 2;

        if (newCapacity < 4)
            newCapacity = 4;

        changeCapacity(newCapacity);
    }
}

std::ostream& operator<<(std::ostream& out, const IntArray& array)
{
    for (int i = 0; i < array.size_; i++)
        out << array.data_[i] << " ";

    return out;
}

std::istream& operator>>(std::istream& in, IntArray& array)
{
    int n;

    if (!(in >> n) || n < 0)
    {
        in.setstate(std::ios::failbit);
        return in;
    }

    IntArray temp;

    for (int i = 0; i < n; i++)
    {
        int value;

        if (!(in >> value))
            return in;

        temp.pushBack(value);
    }

    array = temp;

    return in;
}
