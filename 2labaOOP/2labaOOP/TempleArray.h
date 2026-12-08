
#pragma once

#ifndef TEMPLE_ARRAY_H
#define TEMPLE_ARRAY_H

#include <iostream>
#include <algorithm>
#include <stdexcept>

template <class T>
class TempleArray
{
public:
    using iterator = T*;

    TempleArray();
    TempleArray(const T* array, int size);
    TempleArray(const TempleArray& other);
    ~TempleArray();

    TempleArray& operator=(const TempleArray& other);

    int getSize() const;
    int getCapacity() const;

    T& operator[](int index);
    const T& operator[](int index) const;

    void add(const T& value);
    TempleArray& operator+=(const T& value);

    void insertAt(int index, const T& value);
    void removeAt(int index);
    int removeAllByValue(const T& value);

    void sort();

    T findMin() const;
    T findMax() const;

    iterator begin();
    iterator end();

    iterator erase(iterator first, iterator last);
    iterator insert(iterator position, const T& value);

    TempleArray operator+(const TempleArray& other) const;

    template <class U>
    friend std::ostream& operator<<(std::ostream& out,
        const TempleArray<U>& array);

    template <class U>
    friend std::istream& operator>>(std::istream& in,
        TempleArray<U>& array);

private:
    T* data_;
    int size_;
    int capacity_;

    void changeCapacity(int newCapacity);
    void shrinkIfNeeded();
};

#include "TempleArray.inl"

#endif
