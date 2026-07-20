#pragma once

#include <stdexcept>
#include "ISharedPtr.h"

template<typename T>
class MySharedArray : public ISharedPtr<T>
{
private:
    struct PtrBlock
    {
        T* pointer;
        unsigned int arrSize;

        unsigned int refCount;

        PtrBlock(T* _pointer, unsigned int _size) : 
            pointer(_pointer),
            arrSize(_size), 
            refCount(1) {};
    };

    PtrBlock* ptrBlock = nullptr;

    void release() override
    {

        if (ptrBlock == nullptr)
            return;

        ptrBlock->refCount--;

        if (ptrBlock->refCount == 0)
        {
            delete [] ptrBlock->pointer;
            delete ptrBlock;
        }

        ptrBlock = nullptr;

    }

public:
    MySharedArray() = default;

    explicit MySharedArray(T* _pointer, unsigned int _size)
    {
        if(_pointer == nullptr)
            throw std::invalid_argument("Null ptr is not allowed!");

        if (_size == 0)
        {
            delete[]_pointer;
            throw std::invalid_argument("Array size cannot be zero");
        }

        ptrBlock = new PtrBlock(_pointer, _size);
    }

    MySharedArray(const MySharedArray& other)
    {
        ptrBlock = other.ptrBlock;

        if (ptrBlock != nullptr)
            ptrBlock->refCount++;

    }

    MySharedArray(MySharedArray&& other) noexcept
    {
        ptrBlock = other.ptrBlock;
        other.ptrBlock = nullptr;
    }

    ~MySharedArray() override
    {
        release();
    }

    MySharedArray& operator=(const MySharedArray& other)
    {
        if (this == &other)
            return *this;

        release();

        ptrBlock = other.ptrBlock;

        if (ptrBlock != nullptr)
            ptrBlock->refCount++;

        return *this;
    }

    MySharedArray& operator=(MySharedArray&& other) noexcept
    {
        if (this == &other)
            return *this;

        release();
        ptrBlock = other.ptrBlock;

        other.ptrBlock = nullptr;
        return *this;
    }

    T& operator [](unsigned int index)
    {

        if (ptrBlock == nullptr)
        {
            throw std::runtime_error("Null memory access");
        }

        if (index >= ptrBlock->arrSize)
        {
            throw std::out_of_range("Index is out of range");
        } 

        return ptrBlock->pointer[index];
        
    }

    T* get() const override
    {
        return ptrBlock != nullptr ? ptrBlock->pointer : nullptr;
    }

    unsigned int getSize() const
    {
        return ptrBlock != nullptr ? ptrBlock->arrSize : 0;
    }

    unsigned int useCount() const override
    {
        return ptrBlock != nullptr ? ptrBlock->refCount : 0;
    }

    bool unique() const override
    {
        return useCount() == 1;
    }

    explicit operator bool() const override
    {
        return ptrBlock != nullptr && ptrBlock->pointer != nullptr;
    }

    void reset() override
    {
        release();
    }

    void reset(T* pointer, unsigned int _size)
    {
        release();

        if (pointer != nullptr && _size > 0)
            ptrBlock = new PtrBlock(pointer, _size);
    }

    void swap(MySharedArray& other) noexcept
    {
        PtrBlock* tempo = ptrBlock;

        ptrBlock = other.ptrBlock;
        other.ptrBlock = tempo;

    }
};
