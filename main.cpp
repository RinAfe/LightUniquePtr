#include <iostream>
#include <string>
#include "UniquePtr.h"

// Вспомогательный класс для тестирования
class TestClass {
public:
    int value;
    static int aliveCount;

    TestClass(int v = 0) : value(v) {
        aliveCount++;
        std::cout << "TestClass created with value " << value << " (alive: " << aliveCount << ")\n";
    }

    ~TestClass() {
        aliveCount--;
        std::cout << "TestClass destroyed (alive: " << aliveCount << ")\n";
    }

    void print() const {
        std::cout << "Value: " << value << std::endl;
    }
};

int TestClass::aliveCount = 0;

int main() {
    std::cout << "=== Тест 1: Создание и базовые операции ===\n";
    {
        UniquePtr<int> ptr1(new int(42));
        std::cout << "ptr1 value: " << *ptr1 << std::endl;
        std::cout << "ptr1 get(): " << ptr1.get() << std::endl;

        UniquePtr<int> ptr2;
        std::cout << "ptr2 is " << (ptr2 ? "not null" : "null") << std::endl;
    }
    std::cout << "ptr1 и ptr2 должны быть уничтожены\n\n";

    std::cout << "=== Тест 2: Конструктор перемещения ===\n";
    {
        UniquePtr<TestClass> ptr1(new TestClass(100));
        std::cout << "ptr1 value: " << ptr1->value << std::endl;

        UniquePtr<TestClass> ptr2(std::move(ptr1));
        std::cout << "После перемещения:\n";
        std::cout << "ptr1 is " << (ptr1 ? "not null" : "null") << std::endl;
        std::cout << "ptr2 value: " << ptr2->value << std::endl;
    }
    std::cout << "Все объекты уничтожены\n\n";

    std::cout << "=== Тест 3: Оператор присваивания перемещением ===\n";
    {
        UniquePtr<TestClass> ptr1(new TestClass(200));
        UniquePtr<TestClass> ptr2(new TestClass(300));

        std::cout << "До присваивания:\n";
        std::cout << "ptr1 value: " << ptr1->value << std::endl;
        std::cout << "ptr2 value: " << ptr2->value << std::endl;

        ptr2 = std::move(ptr1);

        std::cout << "После присваивания:\n";
        std::cout << "ptr1 is " << (ptr1 ? "not null" : "null") << std::endl;
        std::cout << "ptr2 value: " << ptr2->value << std::endl;
    }
    std::cout << "Все объекты уничтожены\n\n";

    std::cout << "=== Тест 4: Присваивание самому себе ===\n";
    {
        UniquePtr<TestClass> ptr(new TestClass(400));
        std::cout << "ptr value: " << ptr->value << std::endl;

        ptr = std::move(ptr); // Присваивание самому себе

        std::cout << "После присваивания самому себе:\n";
        std::cout << "ptr is " << (ptr ? "not null" : "null") << std::endl;
        if (ptr) {
            std::cout << "ptr value: " << ptr->value << std::endl;
        }
    }
    std::cout << "Объект уничтожен\n\n";

    std::cout << "=== Тест 5: reset() ===\n";
    {
        UniquePtr<TestClass> ptr(new TestClass(500));
        std::cout << "ptr value: " << ptr->value << std::endl;

        ptr.reset(new TestClass(501));
        std::cout << "После reset с новым объектом: " << ptr->value << std::endl;

        ptr.reset();
        std::cout << "После reset(): ptr is " << (ptr ? "not null" : "null") << std::endl;

        ptr.reset(new TestClass(502));
        std::cout << "После reset с новым объектом: " << ptr->value << std::endl;
    }
    std::cout << "Объекты уничтожены\n\n";

    std::cout << "=== Тест 6: release() ===\n";
    {
        UniquePtr<TestClass> ptr(new TestClass(600));
        std::cout << "ptr value: " << ptr->value << std::endl;

        TestClass* rawPtr = ptr.release();
        std::cout << "После release(): ptr is " << (ptr ? "not null" : "null") << std::endl;
        std::cout << "rawPtr value: " << rawPtr->value << std::endl;

        delete rawPtr; // Не забываем удалить!
    }
    std::cout << "Объект уничтожен\n\n";

    std::cout << "=== Тест 7: Операторы сравнения ===\n";
    {
        UniquePtr<int> ptr1(new int(10));
        UniquePtr<int> ptr2(new int(20));
        UniquePtr<int> ptr3(nullptr);
        UniquePtr<int> ptr4(std::move(ptr1)); // ptr1 теперь null

        std::cout << "ptr1 == nullptr: " << (ptr1 == nullptr ? "true" : "false") << std::endl;
        std::cout << "ptr2 != nullptr: " << (ptr2 != nullptr ? "true" : "false") << std::endl;
        std::cout << "ptr3 == nullptr: " << (ptr3 == nullptr ? "true" : "false") << std::endl;
        std::cout << "ptr2 == ptr4: " << (ptr2 == ptr4 ? "true" : "false") << std::endl;
        std::cout << "ptr2 != ptr4: " << (ptr2 != ptr4 ? "true" : "false") << " (должно быть true)\n";

        // ptr2 и ptr4 указывают на разные адреса
        std::cout << "ptr2 address: " << ptr2.get() << std::endl;
        std::cout << "ptr4 address: " << ptr4.get() << std::endl;
    }
    std::cout << "Объекты уничтожены\n\n";

    std::cout << "=== Тест 8: Работа с пользовательским типом и оператор-> ===\n";
    {
        UniquePtr<TestClass> ptr(new TestClass(700));
        ptr->print(); // Используем operator->
        (*ptr).print(); // Используем operator*
    }
    std::cout << "Объект уничтожен\n\n";

    std::cout << "=== Тест 9: Тестирование noexcept спецификаций ===\n";
    {
        UniquePtr<int> ptr(new int(42));
        const UniquePtr<int>& constPtr = ptr;

        // Все эти операции должны быть noexcept
        int& ref = *constPtr;
        int* raw = constPtr.get();

        // Явное преобразование в bool (из-за explicit)
        bool b = static_cast<bool>(constPtr);
        bool b2 = (constPtr == nullptr);
        bool b3 = (constPtr != nullptr);
        bool b4 = (ptr == constPtr);
        bool b5 = (ptr != constPtr);

        std::cout << "Все noexcept операции выполнены успешно\n";
        std::cout << "b (явное преобразование) = " << b << std::endl;
    }

    std::cout << "=== Тест 10: Тестирование в контейнерах ===\n";
    {
        UniquePtr<TestClass> arr[3];
        arr[0].reset(new TestClass(10));
        arr[1].reset(new TestClass(20));
        arr[2].reset(new TestClass(30));

        std::cout << "Массив UniquePtr:\n";
        for (int i = 0; i < 3; i++) {
            if (arr[i]) {  // Здесь неявное преобразование работает в if
                std::cout << "arr[" << i << "]: " << arr[i]->value << std::endl;
            }
        }

        // Перемещаем один элемент
        arr[1] = std::move(arr[2]);
        std::cout << "После перемещения arr[2] в arr[1]:\n";
        std::cout << "arr[1] is " << (arr[1] ? "not null" : "null") << std::endl;
        std::cout << "arr[2] is " << (arr[2] ? "not null" : "null") << std::endl;
    }
    std::cout << "Все объекты уничтожены\n\n";

    std::cout << "=== Тест 11: Проверка утечек памяти ===\n";
    std::cout << "Живых объектов до создания: " << TestClass::aliveCount << std::endl;
    {
        UniquePtr<TestClass> ptr(new TestClass(800));
        std::cout << "Живых объектов после создания: " << TestClass::aliveCount << std::endl;
    }
    std::cout << "Живых объектов после уничтожения: " << TestClass::aliveCount << std::endl;

    std::cout << "\n=== Все тесты завершены ===\n";

    return 0;
}