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
    // Конструкторы
    BooleanMatrix();
    BooleanMatrix(std::size_t rows, std::size_t columns,
        bool value = false);
    BooleanMatrix(const char* const* matrix,
        std::size_t rows, std::size_t columns);
    BooleanMatrix(const BooleanMatrix& other);

    // Деструктор
    ~BooleanMatrix() = default;

    // Присваивание
    BooleanMatrix& operator=(const BooleanMatrix& other);

    // Размеры матрицы
    std::size_t getRows() const;
    std::size_t getColumns() const;

    // Обмен матриц
    void swap(BooleanMatrix& other) noexcept;

    // Вес матрицы и строк
    std::size_t getWeight() const;
    std::size_t getRowWeight(std::size_t row) const;

    // Конъюнкция и дизъюнкция строк
    BitVector getConjunction() const;
    BitVector getDisjunction() const;

    // Инверсия битов
    void flip(std::size_t row, std::size_t column);
    void flipBits(std::size_t row, std::size_t column,
        std::size_t count);

    // Установка битов
    void setBit(std::size_t row, std::size_t column, bool value);
    void setBits(std::size_t row, std::size_t column,
        std::size_t count, bool value);

    // Получение строки
    BitVector& operator[](std::size_t row);
    const BitVector& operator[](std::size_t row) const;

    // Побитовые операторы
    BooleanMatrix& operator&=(const BooleanMatrix& other);
    BooleanMatrix& operator|=(const BooleanMatrix& other);
    BooleanMatrix& operator^=(const BooleanMatrix& other);

    BooleanMatrix operator&(const BooleanMatrix& other) const;
    BooleanMatrix operator|(const BooleanMatrix& other) const;
    BooleanMatrix operator^(const BooleanMatrix& other) const;

    BooleanMatrix operator~() const;

    // Потоковый ввод и вывод
    friend std::ostream& operator<<(std::ostream& out,
        const BooleanMatrix& matrix);

    friend std::istream& operator>>(std::istream& in,
        BooleanMatrix& matrix);

private:
    DynamicArray<BitVector> rows_;
    std::size_t columns_;

    void checkRow(std::size_t row) const;
    void checkDimensions(const BooleanMatrix& other) const;
};

#endif