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

    DynamicArray();
    DynamicArray(const T* array, int size);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    ~DynamicArray();

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;

    int getSize() const;
    int getCapacity() const;

    void swap(DynamicArray& other) noexcept;

    T& operator[](int index);
    const T& operator[](int index) const;

    void pushBack(const T& value);

    DynamicArray& operator+=(const T& value);
    DynamicArray operator+(const T& value) const;

    DynamicArray operator+(const DynamicArray& other) const;
    DynamicArray& operator+=(const DynamicArray& other);

    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    int find(const T& value) const;

    void insert(int index, const T& value);
    void removeAt(int index);
    bool remove(const T& value);
    int removeAll(const T& value);

    bool getMin(T& result) const;
    bool getMax(T& result) const;

    void sort();

    iterator begin();
    const_iterator begin() const;
    const_iterator cbegin() const;

    iterator end();
    const_iterator end() const;
    const_iterator cend() const;

    iterator insert(iterator position, const T& value);
    iterator erase(iterator position);
    iterator erase(iterator first, iterator last);

    template <class U>
    friend std::ostream& operator<<(std::ostream& out,
        const DynamicArray<U>& array);

    template <class U>
    friend std::istream& operator>>(std::istream& in,
        DynamicArray<U>& array);

private:
    T* data_;
    int size_;
    int capacity_;

    int getPositionIndex(iterator position, bool allowEnd) const;
    int getExpandedCapacity() const;
    void changeCapacity(int newCapacity);
    void shrinkIfNeeded();
};

#include "DynamicArray.inl"

#endif