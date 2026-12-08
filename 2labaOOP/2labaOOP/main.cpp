#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "IntArray.h"
#include "Templearray.h"
#include<locale.h>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Rus");
    srand(time(0));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    // Работа с классом IntArray
    IntArray arr;

    for (int i = 0; i < n; i++)
    {
        arr.pushBack(rand() % 99 + 1);
    }

    cout << "\nМассив IntArray: ";
    for (int i = 0; i < arr.getSize(); i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\nРазмер массива: " << arr.getSize();
    cout << "\nВместимость массива: " << arr.getCapacity();

    // Работа с шаблонным классом TempleArray
    TempleArray<int> temple;

    for (int i = 0; i < n; i++)
    {
        temple.add(rand() % 99 + 1);
    }

    cout << "\n\nМассив TempleArray: ";
    for (int i = 0; i < temple.getSize(); i++)
    {
        cout << temple[i] << " ";
    }

    cout << "\nМинимальный элемент: " << temple.findMin();
    cout << "\nМаксимальный элемент: " << temple.findMax();

    temple.sort();

    cout << "\nОтсортированный массив: ";
    for (int i = 0; i < temple.getSize(); i++)
    {
        cout << temple[i] << " ";
    }

    cout << endl;

    return 0;
}