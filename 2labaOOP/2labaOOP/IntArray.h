#pragma once

#pragma once

#ifndef INT_ARRAY_H
#define INT_ARRAY_H

#include <iostream>
#include <stdexcept>
#include <algorithm>

class IntArray
{
public:
    using iterator = int*;
    using const_iterator = const int*;

    IntArray();
    IntArray(const int* array, int size);
    IntArray(const IntArray& other);
    ~IntArray();

    IntArray& operator=(const IntArray& other);

    int getSize() const;
    int getCapacity() const;

    int& operator[](int index);
    const int& operator[](int index) const;

    void pushBack(int value);
    IntArray& operator+=(int value);

    void insertAt(int index, int value);
    void removeAt(int index);
    int removeAllByValue(int value);

    void sort();

    int findMin() const;
    int findMax() const;

    iterator begin();
    iterator end();

    iterator erase(iterator first, iterator last);
    iterator insert(iterator position, int value);

    IntArray operator+(const IntArray& other) const;

    friend std::ostream& operator<<(std::ostream& out,
        const IntArray& array);

    friend std::istream& operator>>(std::istream& in,
        IntArray& array);

private:
    int* data_;
    int size_;
    int capacity_;

    void changeCapacity(int newCapacity);
    void shrinkIfNeeded();
};

#include "IntArray.inl"

#endif
