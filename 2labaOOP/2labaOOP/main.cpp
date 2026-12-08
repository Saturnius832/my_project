#include <iostream>
#include <sstream>
#include <utility>
#include<locale.h>
#include "DynamicArray.h"

using namespace std;

int main()
{
    cout << "===== DYNAMIC ARRAY =====\n";
    setlocale(LC_ALL, "Rus");
    // Создание массива
    DynamicArray<int> a;

    a.pushBack(30);
    a.pushBack(10);
    a.pushBack(50);
    a.pushBack(20);
    a.pushBack(40);

    cout << "Исходный массив: " << a << endl;

    // Конструктор копирования
    DynamicArray<int> b(a);

    cout << "Копия массива: " << b << endl;

    // Добавление элемента
    a += 60;
    cout << "После += 60: " << a << endl;

    // Добавление через оператор +
    DynamicArray<int> c = a + 70;
    cout << "После + 70: " << c << endl;

    // Конкатенация массивов
    DynamicArray<int> d = a + b;
    cout << "Конкатенация: " << d << endl;

    // Сравнение
    cout << "a == b: " << (a == b) << endl;
    cout << "a != b: " << (a != b) << endl;

    // Доступ по индексу
    cout << "Элемент [0]: " << a[0] << endl;

    // Поиск
    cout << "Индекс числа 50: " << a.find(50) << endl;

    // Вставка по индексу
    cout << "Вставка: " << a.insert(2, 777) << endl;
    cout << a << endl;

    // Удаление по индексу
    cout << "Удаление: " << a.removeAt(2) << endl;
    cout << a << endl;

    // Удаление по значению
    a.remove(50);
    cout << "После удаления 50: " << a << endl;

    // Удаление всех совпадений
    a.removeAll(30);
    cout << "После удаления всех 30: " << a << endl;

    // Минимум и максимум
    int minValue, maxValue;

    if (a.getMin(minValue))
        cout << "Минимум: " << minValue << endl;

    if (a.getMax(maxValue))
        cout << "Максимум: " << maxValue << endl;

    // Сортировка
    a.sort();
    cout << "После сортировки: " << a << endl;

    // Обычные итераторы
    cout << "Через итераторы: ";

    for (auto it = a.begin(); it != a.end(); ++it)
        cout << *it << " ";

    cout << endl;

    // Константные итераторы
    const DynamicArray<int>& constArray = a;

    cout << "Через константные итераторы: ";

    for (auto it = constArray.begin(); it != constArray.end(); ++it)
        cout << *it << " ";

    cout << endl;

    // Вставка через итератор
    a.insert(a.begin(), 999);
    cout << "После вставки через итератор: " << a << endl;

    // Удаление через итератор
    a.erase(a.begin());
    cout << "После удаления через итератор: " << a << endl;

    // Удаление диапазона
    if (a.getSize() >= 2)
        a.erase(a.begin(), a.begin() + 2);

    cout << "После удаления диапазона: " << a << endl;

    // Обмен массивов
    a.swap(b);

    cout << "После swap, массив a: " << a << endl;
    cout << "После swap, массив b: " << b << endl;

    // Конструктор перемещения
    DynamicArray<int> moved(move(c));

    cout << "После перемещения: " << moved << endl;

    // Присваивание перемещением
    DynamicArray<int> assigned;
    assigned = move(moved);

    cout << "Перемещенное присваивание: " << assigned << endl;

    // Проверка другого типа
    DynamicArray<double> numbers;

    numbers.pushBack(2.5);
    numbers.pushBack(7.8);
    numbers.pushBack(1.3);

    numbers.sort();

    cout << "Массив double: " << numbers << endl;

    // Проверка потокового ввода
    stringstream input("3 100 200 300");

    DynamicArray<int> inputArray;
    input >> inputArray;

    cout << "Массив после ввода: " << inputArray << endl;

    return 0;
}