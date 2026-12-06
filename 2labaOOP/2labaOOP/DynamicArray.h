#pragma once

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>
#include <limits>

template <class T>
class DynamicArray
{
public:
    using iterator = T*;
    using const_iterator = const T*;

    DynamicArray()
        : data_(nullptr), size_(0), capacity_(0)
    {
    }

    DynamicArray(const T* array, int size)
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

    DynamicArray(const DynamicArray& other)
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

    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_),
        size_(other.size_),
        capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    ~DynamicArray()
    {
        delete[] data_;
    }

    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this != &other)
        {
            DynamicArray temp(other);
            swap(temp);
        }

        return *this;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept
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

    int getSize() const
    {
        return size_;
    }

    int getCapacity() const
    {
        return capacity_;
    }

    void swap(DynamicArray& other) noexcept
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= size_)
            throw std::out_of_range("Некорректный индекс");

        return data_[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= size_)
            throw std::out_of_range("Некорректный индекс");

        return data_[index];
    }

    void pushBack(const T& value)
    {
        T temp(value);

        if (size_ == capacity_)
            changeCapacity(getExpandedCapacity());

        data_[size_] = temp;
        size_++;
    }

    DynamicArray& operator+=(const T& value)
    {
        pushBack(value);
        return *this;
    }

    DynamicArray operator+(const T& value) const
    {
        DynamicArray result(*this);
        result.pushBack(value);
        return result;
    }

    DynamicArray operator+(const DynamicArray& other) const
    {
        DynamicArray result(*this);
        result += other;
        return result;
    }

    DynamicArray& operator+=(const DynamicArray& other)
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

    bool operator==(const DynamicArray& other) const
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

    bool operator!=(const DynamicArray& other) const
    {
        return !(*this == other);
    }

    int find(const T& value) const
    {
        for (int i = 0; i < size_; i++)
        {
            if (data_[i] == value)
                return i;
        }

        return -1;
    }

    void insert(int index, const T& value)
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

    void removeAt(int index)
    {
        if (index < 0 || index >= size_)
            throw std::out_of_range("Некорректный индекс");

        for (int i = index; i < size_ - 1; i++)
            data_[i] = data_[i + 1];

        size_--;
        shrinkIfNeeded();
    }

    bool remove(const T& value)
    {
        int index = find(value);

        if (index == -1)
            return false;

        removeAt(index);
        return true;
    }

    int removeAll(const T& value)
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

    bool getMin(T& result) const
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

    bool getMax(T& result) const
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

    void sort()
    {
        if (size_ > 1)
            std::sort(begin(), end());
    }

    iterator begin()
    {
        return data_;
    }

    const_iterator begin() const
    {
        return data_;
    }

    const_iterator cbegin() const
    {
        return data_;
    }

    iterator end()
    {
        return data_ ? data_ + size_ : nullptr;
    }

    const_iterator end() const
    {
        return data_ ? data_ + size_ : nullptr;
    }

    const_iterator cend() const
    {
        return data_ ? data_ + size_ : nullptr;
    }

    iterator insert(iterator position, const T& value)
    {
        int index = getPositionIndex(position, true);

        insert(index, value);

        return data_ + index;
    }

    iterator erase(iterator position)
    {
        int index = getPositionIndex(position, false);

        removeAt(index);

        if (index < size_)
            return data_ + index;

        return end();
    }

    iterator erase(iterator first, iterator last)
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

    friend std::ostream& operator<<(
        std::ostream& out, const DynamicArray& array)
    {
        for (int i = 0; i < array.size_; i++)
            out << array.data_[i] << " ";

        return out;
    }

    friend std::istream& operator>>(
        std::istream& in, DynamicArray& array)
    {
        int size;

        if (!(in >> size) || size < 0)
        {
            in.setstate(std::ios::failbit);
            return in;
        }

        DynamicArray temp;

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

private:
    T* data_;
    int size_;
    int capacity_;

    int getPositionIndex(iterator position, bool allowEnd) const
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

    int getExpandedCapacity() const
    {
        if (capacity_ == 0)
            return 4;

        if (capacity_ > std::numeric_limits<int>::max() / 2)
            throw std::length_error("Массив слишком большой");

        return capacity_ * 2;
    }

    void changeCapacity(int newCapacity)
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

    void shrinkIfNeeded()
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
};

#endif