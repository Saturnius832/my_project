
#include <iostream>
#include <stdexcept>
#include <locale.h>

#include "BitVector.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Rus");

    try
    {
        // Создание векторов
        BitVector first("10110101");
        BitVector second("11001010");

        cout << "Первый вектор: " << first << endl;
        cout << "Второй вектор: " << second << endl;

        // Получение размера и веса
        cout << "\nРазмер: " << first.size() << endl;
        cout << "Вес: " << first.getWeight() << endl;

        // Изменение отдельного бита
        first.setBit(0, false);
        first.flip(1);

        cout << "\nПосле изменения битов: " << first << endl;

        // Работа с оператором []
        first[0] = true;
        
        first[2] = false;

        cout << "После operator[]: " << first << endl;

        // Установка нескольких битов
        first.setBits(2, 3, true);

        cout << "После setBits: " << first << endl;

        // Побитовые операции
        cout << "\nAND: " << (first & second) << endl;
        cout << "OR: " << (first | second) << endl;
        cout << "XOR: " << (first ^ second) << endl;
        cout << "NOT: " << ~first << endl;

        // Побитовые сдвиги
        cout << "\nСдвиг влево: " << (first << 2) << endl;
        cout << "Сдвиг вправо: " << (first >> 2) << endl;

        // Присваивание
        BitVector third;
        third = first;

        cout << "\nСкопированный вектор: " << third << endl;

        // Инверсия всех битов
        third.flip();

        cout << "После инверсии: " << third << endl;

        // Создание вектора с одинаковыми битами
        BitVector fourth(10, true);

        cout << "\nНовый вектор: " << fourth << endl;
        cout << "Его вес: " << fourth.getWeight() << endl;

        // Обмен содержимым
        first.swap(second);

        cout << "\nПосле обмена:" << endl;
        cout << "Первый: " << first << endl;
        cout << "Второй: " << second << endl;

        // Ввод нового вектора
        BitVector input;

        cout << "\nВведите битовый вектор: ";

        if (cin >> input)
            cout << "Результат: " << input << endl;
        else
            cout << "Ошибка ввода!" << endl;
    }
    catch (const exception& error)
    {
        cerr << "Ошибка: " << error.what() << endl;
        return 1;
    }

    return 0;
}
