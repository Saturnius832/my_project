#include <iostream>
#include <cstdlib>
#include <ctime>
#include "DynamicArray.h"

using namespace std;

int main()
{
    DynamicArray<int> arr;

    int n;

    cout << "Введите размер массива: ";
    cin >> n;

    srand(time(0));

    for (int i = 0; i < n; i++)
    {
        arr += rand() % 100;
    }

    cout << "Исходный массив: " << arr << endl;

    for (int i = 2; i < arr.getSize(); i += 2)
    {
        arr.removeAt(i);
    }

    cout << "Массив после удаления: " << arr << endl;

    return 0;
}