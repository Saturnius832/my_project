#include <iostream>
#include <sstream>
#include <clocale>

#include "BooleanMatrix.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    try
    {
        BooleanMatrix a(3, 4, false);

        a[0].setBit(0, true);
        a[0].setBit(2, true);

        a[1].setBit(1, true);
        a[1].setBit(2, true);

        a[2].setBit(0, true);
        a[2].setBit(3, true);

        cout << "Исходная матрица:\n" << a << endl;

        cout << "Количество строк: " << a.getRows() << endl;
        cout << "Количество столбцов: " << a.getColumns() << endl;
        cout << "Вес матрицы: " << a.getWeight() << endl;
        cout << "Вес первой строки: " << a.getRowWeight(0) << endl;

        BooleanMatrix b(a);

        a.flip(0, 0);
        a.flipBits(1, 0, 2);

        a.setBit(0, 0, true);
        a.setBits(2, 1, 2, true);

        cout << "\nМатрица после изменения:\n" << a << endl;

        cout << "Конъюнкция строк: "
            << a.getConjunction() << endl;

        cout << "Дизъюнкция строк: "
            << a.getDisjunction() << endl;

        cout << "\nОперация AND:\n" << (a & b) << endl;
        cout << "Операция OR:\n" << (a | b) << endl;
        cout << "Операция XOR:\n" << (a ^ b) << endl;
        cout << "Инверсия:\n" << (~a) << endl;

        BooleanMatrix c(a);

        c &= b;
        cout << "Операция AND=:\n" << c << endl;

        c = a;
        c |= b;
        cout << "Операция OR=:\n" << c << endl;

        c = a;
        c ^= b;
        cout << "Операция XOR=:\n" << c << endl;

        const char* values[] = {
            "1010",
            "0110",
            "1101"
        };

        BooleanMatrix d(values, 3, 4);

        cout << "Матрица из массива char:\n" << d << endl;

        BooleanMatrix e;
        e = d;

        cout << "После присваивания:\n" << e << endl;

        a.swap(b);

        cout << "После обмена матриц:\n" << a << endl;

        BooleanMatrix input;

        istringstream stream("2 3\n101\n011\n");
        stream >> input;

        cout << "Матрица после потокового ввода:\n"
            << input << endl;
    }
    catch (const exception& error)
    {
        cout << "Ошибка: " << error.what() << endl;
    }

    return 0;
}