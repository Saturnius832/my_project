#include <iostream>
#include "DynamicArray.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Rus");

    DynamicArray<int> numbers;

    cout << " ÑÎÇÄÀÍÈÅ ÄÈÍÀÌÈ×ÅÑÊÎÃÎ ÌÀÑÑÈÂÀ " << endl;

    numbers += 10;
    numbers += 5;
    numbers += 30;

    cout << "Ìàññèâ: " << numbers << endl;
    cout << "Êîëè÷åñòâî ýëåìåíòîâ: "
        << numbers.getSize() << endl;
    cout << "Âìåñòèìîñòü ìàññèâà: "
        << numbers.getCapacity() << endl;

    return 0;
}