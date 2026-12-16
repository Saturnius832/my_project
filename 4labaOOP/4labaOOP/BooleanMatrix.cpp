#include "BooleanMatrix.h"
#include "BitVector.h"
#include <stdexcept>
#include "DynamicArray.h"
#include <cstring>
#include <limits>
#include <utility>

BooleanMatrix::BooleanMatrix()
    : rows_(), columns_(0)
{
}

BooleanMatrix::BooleanMatrix(
    std::size_t rows,
    std::size_t columns,
    bool value)
    : rows_(), columns_(columns)
{
    if (rows > static_cast<std::size_t>(
        std::numeric_limits<int>::max()))
        throw std::length_error("Too many rows");

    for (std::size_t i = 0; i < rows; i++)
        rows_.pushBack(BitVector(columns, value));
}

BooleanMatrix::BooleanMatrix(
    const char* const* matrix,
    std::size_t rows,
    std::size_t columns)
    : rows_(), columns_(columns)
{
    if (rows > 0 && matrix == nullptr)
        throw std::invalid_argument("Null matrix");

    if (rows > static_cast<std::size_t>(
        std::numeric_limits<int>::max()))
        throw std::length_error("Too many rows");

    for (std::size_t i = 0; i < rows; i++)
    {
        if (matrix[i] == nullptr)
            throw std::invalid_argument("Null row");

        if (std::strlen(matrix[i]) != columns)
            throw std::invalid_argument("Invalid row size");

        rows_.pushBack(BitVector(matrix[i]));
    }
}

BooleanMatrix::BooleanMatrix(const BooleanMatrix& other)
    : rows_(other.rows_), columns_(other.columns_)
{
}

BooleanMatrix& BooleanMatrix::operator=(
    const BooleanMatrix& other)
{
    if (this != &other)
    {
        BooleanMatrix temp(other);
        swap(temp);
    }

    return *this;
}

std::size_t BooleanMatrix::getRows() const
{
    return static_cast<std::size_t>(rows_.getSize());
}

std::size_t BooleanMatrix::getColumns() const
{
    return columns_;
}

void BooleanMatrix::swap(BooleanMatrix& other) noexcept
{
    rows_.swap(other.rows_);
    std::swap(columns_, other.columns_);
}

void BooleanMatrix::checkRow(std::size_t row) const
{
    if (row >= getRows())
        throw std::out_of_range("Row index out of range");
}

void BooleanMatrix::checkDimensions(
    const BooleanMatrix& other) const
{
    if (getRows() != other.getRows() ||
        columns_ != other.columns_)
        throw std::invalid_argument("Different matrix sizes");
}

BitVector& BooleanMatrix::operator[](std::size_t row)
{
    checkRow(row);
    return rows_[static_cast<int>(row)];
}

const BitVector& BooleanMatrix::operator[](
    std::size_t row) const
{
    checkRow(row);
    return rows_[static_cast<int>(row)];
}

std::size_t BooleanMatrix::getWeight() const
{
    std::size_t weight = 0;

    for (std::size_t i = 0; i < getRows(); i++)
        weight += rows_[static_cast<int>(i)].getWeight();

    return weight;
}

std::size_t BooleanMatrix::getRowWeight(
    std::size_t row) const
{
    checkRow(row);
    return rows_[static_cast<int>(row)].getWeight();
}

BitVector BooleanMatrix::getConjunction() const
{
    BitVector result(columns_, true);

    for (std::size_t i = 0; i < getRows(); i++)
        result &= rows_[static_cast<int>(i)];

    return result;
}

BitVector BooleanMatrix::getDisjunction() const
{
    BitVector result(columns_, false);

    for (std::size_t i = 0; i < getRows(); i++)
        result |= rows_[static_cast<int>(i)];

    return result;
}

void BooleanMatrix::flip(
    std::size_t row,
    std::size_t column)
{
    checkRow(row);
    rows_[static_cast<int>(row)].flip(column);
}

void BooleanMatrix::flipBits(
    std::size_t row,
    std::size_t column,
    std::size_t count)
{
    checkRow(row);

    if (column > columns_ || count > columns_ - column)
        throw std::out_of_range("Invalid bit range");

    for (std::size_t i = column; i < column + count; i++)
        rows_[static_cast<int>(row)].flip(i);
}

void BooleanMatrix::setBit(
    std::size_t row,
    std::size_t column,
    bool value)
{
    checkRow(row);
    rows_[static_cast<int>(row)].setBit(column, value);
}

void BooleanMatrix::setBits(
    std::size_t row,
    std::size_t column,
    std::size_t count,
    bool value)
{
    checkRow(row);
    rows_[static_cast<int>(row)].setBits(column, count, value);
}

BooleanMatrix& BooleanMatrix::operator&=(
    const BooleanMatrix& other)
{
    checkDimensions(other);

    for (std::size_t i = 0; i < getRows(); i++)
        rows_[static_cast<int>(i)] &= other.rows_[static_cast<int>(i)];

    return *this;
}

BooleanMatrix BooleanMatrix::operator&(
    const BooleanMatrix& other) const
{
    BooleanMatrix result(*this);
    result &= other;
    return result;
}

BooleanMatrix& BooleanMatrix::operator|=(
    const BooleanMatrix& other)
{
    checkDimensions(other);

    for (std::size_t i = 0; i < getRows(); i++)
        rows_[static_cast<int>(i)] |= other.rows_[static_cast<int>(i)];

    return *this;
}

BooleanMatrix BooleanMatrix::operator|(
    const BooleanMatrix& other) const
{
    BooleanMatrix result(*this);
    result |= other;
    return result;
}

BooleanMatrix& BooleanMatrix::operator^=(
    const BooleanMatrix& other)
{
    checkDimensions(other);

    for (std::size_t i = 0; i < getRows(); i++)
        rows_[static_cast<int>(i)] ^= other.rows_[static_cast<int>(i)];

    return *this;
}

BooleanMatrix BooleanMatrix::operator^(
    const BooleanMatrix& other) const
{
    BooleanMatrix result(*this);
    result ^= other;
    return result;
}

BooleanMatrix BooleanMatrix::operator~() const
{
    BooleanMatrix result(*this);

    for (std::size_t i = 0; i < getRows(); i++)
        result.rows_[static_cast<int>(i)].flip();

    return result;
}

std::ostream& operator<<(
    std::ostream& out,
    const BooleanMatrix& matrix)
{
    for (std::size_t i = 0; i < matrix.getRows(); i++)
        out << matrix.rows_[static_cast<int>(i)] << '\n';

    return out;
}

std::istream& operator>>(
    std::istream& in,
    BooleanMatrix& matrix)
{
    std::size_t rows;
    std::size_t columns;

    if (!(in >> rows >> columns))
        return in;

    try
    {
        BooleanMatrix temp(rows, columns);

        for (std::size_t i = 0; i < rows; i++)
        {
            BitVector row;

            if (!(in >> row))
                return in;

            if (row.size() != columns)
            {
                in.setstate(std::ios::failbit);
                return in;
            }

            temp.rows_[static_cast<int>(i)] = row;
        }

        matrix.swap(temp);
    }
    catch (const std::exception&)
    {
        in.setstate(std::ios::failbit);
    }

    return in;
}