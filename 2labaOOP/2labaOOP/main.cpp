#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <cassert>
#include<locale.h>
#include "IntArray.h"
#include "DynamicArray.h"

using namespace std;

void testIntArray()
{
    cout << "\n INT ARRAY \n";

    // Создание массива из обычного массива
    int rawArray[] = { 15, 8, 42, 8, 63, 21, 5 };

    IntArray a(rawArray, 7);

    cout << "Исходный массив: " << a << endl;

    assert(a.getSize() == 7);
    assert(a[0] == 15);

    // Проверка конструктора копирования
    IntArray b(a);

    assert(b.getSize() == a.getSize());
    assert(b[2] == 42);

    cout << "Копия массива: " << b << endl;

    // Добавление элемента
    a += 99;

    assert(a.getSize() == 8);
    assert(a[7] == 99);

    cout << "После добавления 99: " << a << endl;

    // Вставка элемента
    a.insertAt(2, 777);

    assert(a[2] == 777);
    assert(a.getSize() == 9);

    cout << "После вставки 777: " << a << endl;

    // Удаление элемента
    a.removeAt(2);

    assert(a.getSize() == 8);
    assert(a[2] == 42);

    cout << "После удаления элемента: " << a << endl;

    // Удаление всех элементов со значением 8
    a.removeAllByValue(8);

    assert(a.getSize() == 6);

    cout << "После удаления всех восьмерок: " << a << endl;

    // Сортировка
    a.sort();

    assert(a[0] == 5);
    assert(a[a.getSize() - 1] == 99);

    cout << "После сортировки: " << a << endl;

    // Поиск минимума и максимума
    assert(a.findMin() == 5);
    assert(a.findMax() == 99);

    cout << "Минимум: " << a.findMin() << endl;
    cout << "Максимум: " << a.findMax() << endl;

    // Проверка итераторов
    cout << "Перебор через итераторы: ";

    for (auto it = a.begin(); it != a.end(); ++it)
        cout << *it << " ";

    cout << endl;

    // Удаление диапазона
    a.erase(a.begin() + 1, a.begin() + 3);

    cout << "После удаления диапазона: " << a << endl;

    // Вставка через итератор
    a.insert(a.begin() + 1, 954);

    assert(a[1] == 954);

    cout << "После вставки через итератор: " << a << endl;

    // Объединение массивов
    IntArray c = a + b;

    assert(c.getSize() == a.getSize() + b.getSize());

    cout << "Объединение массивов: " << c << endl;

    // Проверка потокового ввода
    stringstream input("3 100 200 300");

    IntArray inputArray;
    input >> inputArray;

    assert(inputArray.getSize() == 3);
    assert(inputArray[0] == 100);

    cout << "Массив после ввода: " << inputArray << endl;

    cout << "Тесты IntArray пройдены!\n";
}

void testDynamicArray()
{
    cout << "\n DYNAMIC ARRAY \n";

    // Создание массива
    int rawArray[] = { 30, 10, 50, 20, 40 };

    DynamicArray<int> a(rawArray, 5);

    cout << "Исходный массив: " << a << endl;

    assert(a.getSize() == 5);
    assert(a[0] == 30);

    // Конструктор копирования
    DynamicArray<int> b(a);

    assert(b == a);

    cout << "Копия массива: " << b << endl;

    // Добавление элемента
    a += 60;

    assert(a.getSize() == 6);
    assert(a[5] == 60);

    cout << "После += 60: " << a << endl;

    // Оператор +
    DynamicArray<int> c = a + 70;

    assert(c.getSize() == 7);
    assert(c[6] == 70);

    cout << "После + 70: " << c << endl;

    // Объединение массивов
    DynamicArray<int> d = a + b;

    assert(d.getSize() == a.getSize() + b.getSize());

    cout << "Объединение массивов: " << d << endl;

    // Сравнение массивов
    assert(a == b == false);
    assert(a != b);

    cout << "a == b: " << (a == b) << endl;
    cout << "a != b: " << (a != b) << endl;

    // Доступ по индексу
    assert(a[0] == 30);

    cout << "Элемент с индексом 0: " << a[0] << endl;

    // Поиск элемента
    assert(a.find(50) == 2);
    assert(a.find(999) == -1);

    cout << "Индекс числа 50: " << a.find(50) << endl;

    // Вставка по индексу
    assert(a.insert(2, 777));

    assert(a[2] == 777);

    cout << "После вставки 777: " << a << endl;

    // Проверка некорректного индекса
    assert(!a.insert(-1, 100));

    // Удаление по индексу
    assert(a.removeAt(2));

    cout << "После удаления элемента: " << a << endl;

    // Проверка некорректного индекса
    assert(!a.removeAt(-1));

    // Удаление по значению
    assert(a.remove(50));

    cout << "После удаления 50: " << a << endl;

    // Удаление всех совпадений
    a += 30;
    a += 30;

    int removed = a.removeAll(30);

    assert(removed == 3);

    cout << "После удаления всех 30: " << a << endl;

    // Минимум и максимум
    int minValue, maxValue;

    assert(a.getMin(minValue));
    assert(a.getMax(maxValue));

    cout << "Минимум: " << minValue << endl;
    cout << "Максимум: " << maxValue << endl;

    // Сортировка
    a.sort();

    for (int i = 1; i < a.getSize(); i++)
        assert(a[i - 1] <= a[i]);

    cout << "После сортировки: " << a << endl;

    // Обычные итераторы
    cout << "Перебор через итераторы: ";

    for (auto it = a.begin(); it != a.end(); ++it)
        cout << *it << " ";

    cout << endl;

    // Константные итераторы
    const DynamicArray<int>& constArray = a;

    cout << "Константные итераторы: ";

    for (auto it = constArray.begin(); it != constArray.end(); ++it)
        cout << *it << " ";

    cout << endl;

    // Вставка через итератор
    a.insert(a.begin(), 999);

    assert(a[0] == 999);

    cout << "После вставки через итератор: " << a << endl;

    // Удаление через итератор
    a.erase(a.begin());

    cout << "После удаления через итератор: " << a << endl;

    // Удаление диапазона
    if (a.getSize() >= 2)
        a.erase(a.begin(), a.begin() + 2);

    cout << "После удаления диапазона: " << a << endl;

    // Проверка swap
    DynamicArray<int> first;
    first += 1;
    first += 2;

    DynamicArray<int> second;
    second += 10;
    second += 20;

    first.swap(second);

    assert(first[0] == 10);
    assert(second[0] == 1);

    cout << "Первый массив после swap: " << first << endl;
    cout << "Второй массив после swap: " << second << endl;

    // Проверка копирующего присваивания
    DynamicArray<int> copyArray;
    copyArray = first;

    assert(copyArray == first);

    cout << "Копирующее присваивание: " << copyArray << endl;

    // Конструктор перемещения
    DynamicArray<int> moved(std::move(c));

    assert(moved.getSize() == 7);

    cout << "После перемещения: " << moved << endl;

    // Перемещающее присваивание
    DynamicArray<int> assigned;
    assigned = std::move(moved);

    assert(assigned.getSize() == 7);

    cout << "Перемещающее присваивание: " << assigned << endl;

    // Проверка другого типа
    DynamicArray<double> decimals;

    decimals += 2.5;
    decimals += 7.8;
    decimals += 1.3;

    decimals.sort();

    assert(decimals[0] == 1.3);

    cout << "Массив double: " << decimals << endl;

    // Проверка строк
    DynamicArray<string> words;

    words += "Apple";
    words += "Orange";
    words += "Banana";

    words.sort();

    cout << "Массив string: " << words << endl;

    // Проверка потокового ввода
    stringstream input("3 100 200 300");

    DynamicArray<int> inputArray;
    input >> inputArray;

    assert(inputArray.getSize() == 3);
    assert(inputArray[0] == 100);

    cout << "Массив после ввода: " << inputArray << endl;

    cout << "Тесты DynamicArray пройдены!\n";
}

int main()
{
    setlocale(LC_ALL, "Rus");
    testIntArray();
    testDynamicArray();

    cout << "\n ВСЕ ТЕСТЫ ПРОЙДЕНЫ \n";

    return 0;
}
