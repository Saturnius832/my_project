
#include "BitVector.h"

#include <cstring>
#include <stdexcept>
#include <algorithm>


// Конструкторы

BitVector::BitVector()
    : data_(nullptr), bitCount_(0)
{
}

BitVector::BitVector(std::size_t size, bool value)
    : data_(nullptr), bitCount_(size)
{
    std::size_t byteCount = getByteCount();

    if (byteCount > 0)
    {
        data_ = new unsigned char[byteCount];

        std::memset(data_, value ? 0xFF : 0x00, byteCount);

        clearUnusedBits();
    }
}

BitVector::BitVector(const char* bits)
    : data_(nullptr), bitCount_(0)
{
    if (bits == nullptr)
        throw std::invalid_argument("Null pointer");

    bitCount_ = std::strlen(bits);

    for (std::size_t i = 0; i < bitCount_; i++)
    {
        if (bits[i] != '0' && bits[i] != '1')
            throw std::invalid_argument("Invalid bit value");
    }

    std::size_t byteCount = getByteCount();

    if (byteCount > 0)
        data_ = new unsigned char[byteCount]();

    for (std::size_t i = 0; i < bitCount_; i++)
    {
        if (bits[i] == '1')
            setBitUnchecked(i, true);
    }
}

BitVector::BitVector(const BitVector& other)
    : data_(nullptr), bitCount_(other.bitCount_)
{
    std::size_t byteCount = getByteCount();

    if (byteCount > 0)
    {
        data_ = new unsigned char[byteCount];

        std::memcpy(data_, other.data_, byteCount);
    }
}


// Деструктор

BitVector::~BitVector()
{
    delete[] data_;
}


// Оператор присваивания

BitVector& BitVector::operator=(const BitVector& other)
{
    if (this != &other)
    {
        BitVector temp(other);
        swap(temp);
    }

    return *this;
}


// Вспомогательные методы

std::size_t BitVector::getByteCount() const
{
    return bitCount_ / 8 + (bitCount_ % 8 != 0);
}

void BitVector::checkIndex(std::size_t index) const
{
    if (index >= bitCount_)
        throw std::out_of_range("Bit index out of range");
}

void BitVector::checkSize(const BitVector& other) const
{
    if (bitCount_ != other.bitCount_)
        throw std::invalid_argument("Different vector sizes");
}

void BitVector::clearUnusedBits()
{
    if (bitCount_ == 0 || bitCount_ % 8 == 0)
        return;

    unsigned char mask =
        static_cast<unsigned char>((1u << (bitCount_ % 8)) - 1);

    data_[getByteCount() - 1] &= mask;
}

void BitVector::setBitUnchecked(std::size_t index, bool value)
{
    std::size_t byteIndex = index / 8;

    unsigned char mask =
        static_cast<unsigned char>(1u << (index % 8));

    if (value)
        data_[byteIndex] |= mask;
    else
        data_[byteIndex] &= static_cast<unsigned char>(~mask);
}

bool BitVector::getBitUnchecked(std::size_t index) const
{
    std::size_t byteIndex = index / 8;

    unsigned char mask =
        static_cast<unsigned char>(1u << (index % 8));

    return (data_[byteIndex] & mask) != 0;
}


// Размер и вес вектора

std::size_t BitVector::size() const
{
    return bitCount_;
}

std::size_t BitVector::getWeight() const
{
    std::size_t weight = 0;

    for (std::size_t i = 0; i < bitCount_; i++)
    {
        if (getBitUnchecked(i))
            weight++;
    }

    return weight;
}


// Получение и изменение битов

bool BitVector::getBit(std::size_t index) const
{
    checkIndex(index);
    return getBitUnchecked(index);
}

void BitVector::setBit(std::size_t index, bool value)
{
    checkIndex(index);
    setBitUnchecked(index, value);
}

void BitVector::setBits(
    std::size_t index, std::size_t count, bool value)
{
    if (index > bitCount_ || count > bitCount_ - index)
        throw std::out_of_range("Invalid bit range");

    for (std::size_t i = index; i < index + count; i++)
        setBitUnchecked(i, value);
}

void BitVector::setAll(bool value)
{
    std::size_t byteCount = getByteCount();

    if (byteCount > 0)
    {
        std::memset(data_, value ? 0xFF : 0x00, byteCount);
        clearUnusedBits();
    }
}


// Инверсия

void BitVector::flip()
{
    for (std::size_t i = 0; i < getByteCount(); i++)
        data_[i] = static_cast<unsigned char>(~data_[i]);

    clearUnusedBits();
}

void BitVector::flip(std::size_t index)
{
    checkIndex(index);

    setBitUnchecked(index, !getBitUnchecked(index));
}


// Обмен содержимым

void BitVector::swap(BitVector& other)
{
    std::swap(data_, other.data_);
    std::swap(bitCount_, other.bitCount_);
}
