#pragma once

template<typename T>
class ISharedPtr
{
private:
    virtual void release() = 0;
public:

    virtual  T* get() const = 0;
    virtual unsigned int useCount() const = 0;

    virtual bool unique() const = 0;

    virtual explicit operator bool() const = 0;

    virtual void reset() = 0;

    virtual ~ISharedPtr() = default;

};

