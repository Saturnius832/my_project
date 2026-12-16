#pragma once
#pragma once

#ifndef BOOLEAN_MATRIX_H
#define BOOLEAN_MATRIX_H

#include <iostream>
#include <cstddef>

#include "DynamicArray.h"
#include "BitVector.h"

class BooleanMatrix
{
public:
    BooleanMatrix();
    BooleanMatrix(std::size_t rows, std::size_t columns,
        bool value = false);
    BooleanMatrix(const char* const* matrix,
        std::size_t rows, std::size_t columns);
    BooleanMatrix(const BooleanMatrix& other);

    ~BooleanMatrix() = default;

    BooleanMatrix& operator=(const BooleanMatrix& other);

    std::size_t getRows() const;
    std::size_t getColumns() const;

    void swap(BooleanMatrix& other) noexcept;

    BitVector& operator[](std::size_t row);
    const BitVector& operator[](std::size_t row) const;

private:
    DynamicArray<BitVector> rows_;
    std::size_t columns_;

    void checkRow(std::size_t row) const;
    void checkDimensions(const BooleanMatrix& other) const;
};

#endif