#pragma once

#include <stdexcept>
#include "ISharedPtr.h"

template<typename T>
class MySharedPtr : public ISharedPtr<T>
{
private:
    struct PtrBlock
    {
        T* pointer;
        unsigned int refCount;

        PtrBlock(T* _pointer) : pointer(_pointer), refCount(1){};
    };

    PtrBlock* ptrBlock = nullptr;

    void release() override
    {

        if (ptrBlock == nullptr)
            return;

        ptrBlock->refCount--;

        if (ptrBlock->refCount == 0)
        {
            delete ptrBlock->pointer;
            delete ptrBlock;
        }

        ptrBlock = nullptr;

    }

public:
    MySharedPtr() = default;

    explicit MySharedPtr(T* pointer)
    {
        if (pointer != nullptr)
        {
            ptrBlock = new PtrBlock(pointer);
        }  
        else
        {
            ptrBlock = nullptr;
        }
    }

    MySharedPtr(const MySharedPtr& other)
    {
        ptrBlock = other.ptrBlock;
        
        if (ptrBlock != nullptr)
            ptrBlock->refCount++;

    }

    MySharedPtr(MySharedPtr&& other) noexcept
    {
        ptrBlock = other.ptrBlock;
        other.ptrBlock = nullptr;
    }

    ~MySharedPtr() override
    {
         release();
    }

    MySharedPtr& operator=(const MySharedPtr& other)
    {
        if (this == &other)
            return *this;

        release();

        ptrBlock = other.ptrBlock;

        if(ptrBlock != nullptr)
            ptrBlock->refCount++;

        return *this;
    }

    MySharedPtr& operator=(MySharedPtr&& other) noexcept
    {
        if (this == &other)
            return *this;

        release();
        ptrBlock = other.ptrBlock;

        other.ptrBlock = nullptr;
        return *this;
    }

    T& operator*() const
    {
        T* tempo = get();

        if (tempo != nullptr)
            return *tempo;

        throw std::runtime_error("Null memory access");
    }

    T* operator->() const
    {
        T* tempo = get();

        if (tempo != nullptr)
            return tempo;

        throw std::runtime_error("Null memory access");
    }

    T* get() const override
    {
        return ptrBlock != nullptr ? ptrBlock->pointer : nullptr;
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

    void reset(T* pointer)
    {
        release();

        if(pointer !=nullptr)
            ptrBlock = new PtrBlock(pointer);
    }

    void swap(MySharedPtr& other) noexcept
    {
        PtrBlock* tempo = ptrBlock;

        ptrBlock = other.ptrBlock;
        other.ptrBlock = tempo;
        
    }
};

