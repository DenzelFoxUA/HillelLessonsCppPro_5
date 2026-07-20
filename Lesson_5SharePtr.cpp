#include <iostream>
#include <cassert>
#include <utility>
#include <vector>
#include <memory>

#include "MySharedPtr.h"
#include "MySharedArray.h"

//тест main написаний за допомогою ШІ
// Допоміжний клас для перевірки конструкторів і деструкторів
class Tracked
{
private:
    int value;

public:
    static int aliveCount;

    Tracked(int value = 0)
        : value(value)
    {
        ++aliveCount;
        std::cout << "Tracked created. Alive: "
            << aliveCount << '\n';
    }

    ~Tracked()
    {
        --aliveCount;
        std::cout << "Tracked destroyed. Alive: "
            << aliveCount << '\n';
    }

    void setValue(int newValue)
    {
        value = newValue;
    }

    int getValue() const
    {
        return value;
    }
};

int Tracked::aliveCount = 0;


void testSharedPtrCreation()
{
    std::cout << "\n=== MySharedPtr: creation ===\n";

    MySharedPtr<Tracked> pointer(new Tracked(10));

    assert(pointer);
    assert(pointer.get() != nullptr);
    assert(pointer.useCount() == 1);
    assert(pointer.unique());
    assert(pointer->getValue() == 10);
    assert((*pointer).getValue() == 10);

    pointer->setValue(25);

    assert(pointer->getValue() == 25);
    assert(Tracked::aliveCount == 1);
}


void testSharedPtrCopy()
{
    std::cout << "\n=== MySharedPtr: copy ===\n";

    MySharedPtr<Tracked> first(new Tracked(10));

    assert(first.useCount() == 1);

    {
        MySharedPtr<Tracked> second(first);

        assert(first.useCount() == 2);
        assert(second.useCount() == 2);
        assert(!first.unique());
        assert(!second.unique());

        second->setValue(50);

        // Обидва вказують на той самий об'єкт
        assert(first->getValue() == 50);
    }

    // second знищено
    assert(first.useCount() == 1);
    assert(first.unique());
    assert(Tracked::aliveCount == 1);
}


void testSharedPtrMove()
{
    std::cout << "\n=== MySharedPtr: move ===\n";

    MySharedPtr<Tracked> first(new Tracked(100));

    MySharedPtr<Tracked> second(std::move(first));

    assert(!first);
    assert(first.get() == nullptr);
    assert(first.useCount() == 0);

    assert(second);
    assert(second.useCount() == 1);
    assert(second->getValue() == 100);
}


void testSharedPtrAssignment()
{
    std::cout << "\n=== MySharedPtr: assignment ===\n";

    MySharedPtr<int> first(new int(5));
    MySharedPtr<int> second(new int(20));

    second = first;

    assert(first.useCount() == 2);
    assert(second.useCount() == 2);

    assert(*first == 5);
    assert(*second == 5);

    *second = 100;

    assert(*first == 100);

    MySharedPtr<int> third;

    third = std::move(second);

    assert(!second);
    assert(third);
    assert(first.useCount() == 2);
    assert(third.useCount() == 2);
    assert(*third == 100);

    third.reset();

    assert(!third);
    assert(first.useCount() == 1);
    assert(first.unique());
}


void testSharedPtrResetAndSwap()
{
    std::cout << "\n=== MySharedPtr: reset and swap ===\n";

    MySharedPtr<int> first(new int(10));
    MySharedPtr<int> second(new int(20));

    first.swap(second);

    assert(*first == 20);
    assert(*second == 10);

    first.reset(new int(50));

    assert(*first == 50);
    assert(first.useCount() == 1);

    first.reset();

    assert(!first);
    assert(first.get() == nullptr);
    assert(first.useCount() == 0);
}


void testNullSharedPtr()
{
    std::cout << "\n=== MySharedPtr: null access ===\n";

    MySharedPtr<int> empty;

    assert(!empty);
    assert(empty.get() == nullptr);
    assert(empty.useCount() == 0);
    assert(!empty.unique());

    bool exceptionCaught = false;

    try
    {
        int value = *empty;
        (void)value;
    }
    catch (const std::runtime_error& error)
    {
        exceptionCaught = true;
        std::cout << "Expected exception: "
            << error.what() << '\n';
    }

    assert(exceptionCaught);
}


void testSharedArrayCreation()
{
    std::cout << "\n=== MySharedArray: creation ===\n";

    MySharedArray<int> array(
        new int[5] {10, 20, 30, 40, 50},
        5
    );

    assert(array);
    assert(array.get() != nullptr);
    assert(array.getSize() == 5);
    assert(array.useCount() == 1);
    assert(array.unique());

    assert(array[0] == 10);
    assert(array[1] == 20);
    assert(array[4] == 50);

    array[2] = 300;

    assert(array[2] == 300);
}


void testSharedArrayCopy()
{
    std::cout << "\n=== MySharedArray: copy ===\n";

    MySharedArray<int> first(
        new int[3] {1, 2, 3},
        3
    );

    {
        MySharedArray<int> second(first);

        assert(first.useCount() == 2);
        assert(second.useCount() == 2);

        assert(first.getSize() == 3);
        assert(second.getSize() == 3);

        second[0] = 100;

        // Обидва володіють одним масивом
        assert(first[0] == 100);
    }

    assert(first.useCount() == 1);
    assert(first.unique());
}


void testSharedArrayMove()
{
    std::cout << "\n=== MySharedArray: move ===\n";

    MySharedArray<int> first(
        new int[3] {5, 10, 15},
        3
    );

    MySharedArray<int> second(std::move(first));

    assert(!first);
    assert(first.get() == nullptr);
    assert(first.getSize() == 0);
    assert(first.useCount() == 0);

    assert(second);
    assert(second.getSize() == 3);
    assert(second.useCount() == 1);
    assert(second[2] == 15);
}


void testSharedArrayResetAndSwap()
{
    std::cout << "\n=== MySharedArray: reset and swap ===\n";

    MySharedArray<int> first(
        new int[2] {1, 2},
        2
    );

    MySharedArray<int> second(
        new int[3] {10, 20, 30},
        3
    );

    first.swap(second);

    assert(first.getSize() == 3);
    assert(first[0] == 10);
    assert(first[2] == 30);

    assert(second.getSize() == 2);
    assert(second[0] == 1);

    first.reset(
        new int[4] {7, 8, 9, 10},
        4
    );

    assert(first.getSize() == 4);
    assert(first.useCount() == 1);
    assert(first[0] == 7);
    assert(first[3] == 10);

    first.reset();

    assert(!first);
    assert(first.get() == nullptr);
    assert(first.getSize() == 0);
    assert(first.useCount() == 0);
}


void testArrayOutOfRange()
{
    std::cout << "\n=== MySharedArray: out of range ===\n";

    MySharedArray<int> array(
        new int[3] {1, 2, 3},
        3
    );

    bool exceptionCaught = false;

    try
    {
        array[3] = 100;
    }
    catch (const std::out_of_range& error)
    {
        exceptionCaught = true;
        std::cout << "Expected exception: "
            << error.what() << '\n';
    }

    assert(exceptionCaught);
}


void testInvalidArrayConstructor()
{
    std::cout << "\n=== MySharedArray: invalid arguments ===\n";

    bool zeroSizeCaught = false;

    try
    {
        // Конструктор повинен сам видалити цей масив
        MySharedArray<int> invalid(new int[5], 0);
    }
    catch (const std::invalid_argument& error)
    {
        zeroSizeCaught = true;
        std::cout << "Expected exception: "
            << error.what() << '\n';
    }

    assert(zeroSizeCaught);

    bool nullPointerCaught = false;

    try
    {
        MySharedArray<int> invalid(nullptr, 5);
    }
    catch (const std::invalid_argument& error)
    {
        nullPointerCaught = true;
        std::cout << "Expected exception: "
            << error.what() << '\n';
    }

    assert(nullPointerCaught);
}


void testPolymorphicContainer()
{
    std::cout << "\n=== ISharedPtr polymorphic container ===\n";

    assert(Tracked::aliveCount == 0);

    {
        std::vector<std::unique_ptr<ISharedPtr<Tracked>>> owners;

        owners.emplace_back(
            new MySharedPtr<Tracked>(
                new Tracked(100)
            )
        );

        owners.emplace_back(
            new MySharedArray<Tracked>(
                new Tracked[3],
                3
            )
        );

        assert(owners.size() == 2);
        assert(Tracked::aliveCount == 4);

        for (const auto& owner : owners)
        {
            assert(owner->useCount() == 1);
            assert(static_cast<bool>(*owner));
            assert(owner->get() != nullptr);
        }

        // При виході з області видимості:
        // MySharedPtr виконає delete
        // MySharedArray виконає delete[]
    }

    assert(Tracked::aliveCount == 0);
}


int main()
{
    testSharedPtrCreation();
    assert(Tracked::aliveCount == 0);

    testSharedPtrCopy();
    assert(Tracked::aliveCount == 0);

    testSharedPtrMove();
    assert(Tracked::aliveCount == 0);

    testSharedPtrAssignment();
    testSharedPtrResetAndSwap();
    testNullSharedPtr();

    testSharedArrayCreation();
    testSharedArrayCopy();
    testSharedArrayMove();
    testSharedArrayResetAndSwap();
    testArrayOutOfRange();
    testInvalidArrayConstructor();

    testPolymorphicContainer();

    std::cout << "\n=============================\n";
    std::cout << "All tests passed successfully\n";
    std::cout << "=============================\n";

    return 0;
}
