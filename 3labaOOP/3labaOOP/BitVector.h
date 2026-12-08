
#ifndef BIT_VECTOR_H
#define BIT_VECTOR_H

#include <iostream>
#include <cstddef>

class BitVector
{
public:
    BitVector();
    BitVector(std::size_t size, bool value = false);
    BitVector(const char* bits);
    BitVector(const BitVector& other);

    ~BitVector();

    BitVector& operator=(const BitVector& other);

    std::size_t size() const;
    std::size_t getWeight() const;

    void swap(BitVector& other);

    void flip();
    void flip(std::size_t index);

    void setBit(std::size_t index, bool value);
    void setBits(std::size_t index, std::size_t count, bool value);
    void setAll(bool value);

    bool getBit(std::size_t index) const;

private:
    unsigned char* data_;
    std::size_t bitCount_;

    std::size_t getByteCount() const;

    void checkIndex(std::size_t index) const;
    void checkSize(const BitVector& other) const;

    void clearUnusedBits();

    void setBitUnchecked(std::size_t index, bool value);
    bool getBitUnchecked(std::size_t index) const;
};

#endif
