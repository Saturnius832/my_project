
#include <iostream>
#include "LinkedList.h"
#include "ListNode.h"
#include <locale.h>

int main() {
    setlocale(LC_ALL, "RUS");
    try {
        int numbers[] = { 5, 2, 8, 1, 4 };
        
        LinkedList<int> list(numbers, 5);

        std::cout << "Исходный список: "
            << list << std::endl;

        list.pushFront(10);
        list.pushBack(20);
        list.insertAt(2, 15);
        list.insertAfter(8, 30);

        std::cout << "После добавления: "
            << list << std::endl;

        if (list.find(8) != list.end()) {
            std::cout << "Элемент 8 найден" << std::endl;
        }
        else {
            std::cout << "Элемент 8 не найден" << std::endl;
        }

        list.remove(2);
        list.popFront();
        list.popBack();

        std::cout << "После удаления: "
            << list << std::endl;

        std::cout << "Элемент с индексом 0: "
            << list[0] << std::endl;

        std::cout << "Минимальный элемент: "
            << list.getMin() << std::endl;

        std::cout << "Максимальный элемент: "
            << list.getMax() << std::endl;

        list.sort();

        std::cout << "Отсортированный список: "
            << list << std::endl;

        LinkedList<int> copy = list;

        std::cout << "Скопированный список: "
            << copy << std::endl;

        std::cout << "Списки равны: "
            << (list == copy ? "Да" : "Нет")
            << std::endl;

        LinkedList<int> second;
        second.pushBack(100);
        second.pushBack(200);

        LinkedList<int> result = list + second;

        std::cout << "Объединенный список: "
            << result << std::endl;

        std::cout << "Перебор обычным итератором: ";

        for (LinkedList<int>::Iterator i = list.begin();
            i != list.end(); ++i) {
            std::cout << *i << " ";
        }

        std::cout << std::endl;

        const LinkedList<int> constList = list;

        std::cout << "Перебор константным итератором: ";

        for (LinkedList<int>::ConstIterator i =
            constList.begin();
            i != constList.end(); ++i) {
            std::cout << *i << " ";
        }

        std::cout << std::endl;

        list.clear();

        std::cout << "Список очищен" << std::endl;

        std::cout << "Список пустой: "
            << (list.isEmpty() ? "Да" : "Нет")
            << std::endl;
    }
    catch (const std::exception& error) {
        std::cout << "Ошибка: "
            << error.what() << std::endl;
    }

    return 0;
}
