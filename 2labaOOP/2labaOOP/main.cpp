#include <iostream>
#include <clocale>
#include <sstream>
#include <string>
#include <utility>
#include "DynamicArray.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Rus");

    try
    {
        DynamicArray<int> numbers;

        cout << " ÑÎÇÄÀÍÈÅ ÄÈÍÀÌÈ×ÅÑÊÎÃÎ ÌÀÑÑÈÂÀ " << endl;

        numbers += 10;
        numbers += 5;
        numbers += 30;
        numbers += 15;
        numbers += 5;

        cout << "Èñõîäíûé ìàññèâ: " << numbers << endl;
        cout << "Êîëè÷åñòâî ýëåìåíòîâ: " << numbers.getSize() << endl;
        cout << "Âìåñòèìîñòü ìàññèâà: " << numbers.getCapacity() << endl;

        cout << "\n ÑÎÐÒÈÐÎÂÊÀ ÌÀÑÑÈÂÀ " << endl;

        numbers.sort();
        cout << "Îòñîðòèðîâàííûé ìàññèâ: " << numbers << endl;

        cout << "\n ÐÀÁÎÒÀ Ñ ÈÒÅÐÀÒÎÐÀÌÈ " << endl;

        cout << "Ýëåìåíòû ìàññèâà: ";

        for (auto it = numbers.begin(); it != numbers.end(); ++it)
            cout << *it << " ";

        cout << endl;

        cout << "\n ÂÑÒÀÂÊÀ ×ÅÐÅÇ ÈÒÅÐÀÒÎÐ " << endl;

        numbers.insert(numbers.begin() + 1, 100);
        cout << "Ïîñëå âñòàâêè: " << numbers << endl;

        cout << "\n ÓÄÀËÅÍÈÅ ×ÅÐÅÇ ÈÒÅÐÀÒÎÐ " << endl;

        numbers.erase(numbers.begin() + 1);
        cout << "Ïîñëå óäàëåíèÿ: " << numbers << endl;

        cout << "\n ÓÄÀËÅÍÈÅ ÄÈÀÏÀÇÎÍÀ " << endl;

        numbers.erase(numbers.begin(), numbers.begin() + 2);
        cout << "Ïîñëå óäàëåíèÿ äèàïàçîíà: " << numbers << endl;

        cout << "\n ÊÎÏÈÐÎÂÀÍÈÅ ÌÀÑÑÈÂÀ " << endl;

        DynamicArray<int> copy(numbers);

        cout << "Êîïèÿ: " << copy << endl;
        cout << "Ìàññèâû ðàâíû: "
            << (numbers == copy ? "Äà" : "Íåò") << endl;

        cout << "\n ÎÁÌÅÍ ÌÀÑÑÈÂÎÂ " << endl;

        DynamicArray<int> second;
        second += 100;
        second += 200;

        numbers.swap(second);

        cout << "Ïåðâûé ìàññèâ: " << numbers << endl;
        cout << "Âòîðîé ìàññèâ: " << second << endl;

        cout << "\n ÊÎÍÑÒÐÓÊÒÎÐ ÏÅÐÅÌÅÙÅÍÈß " << endl;

        DynamicArray<int> moved(std::move(second));

        cout << "Ïåðåìåùåííûé ìàññèâ: " << moved << endl;
        cout << "Ðàçìåð èñõîäíîãî ìàññèâà: "
            << second.getSize() << endl;

        cout << "\n ÊÎÍÑÒÐÓÊÒÎÐ ÈÇ ÎÁÛ×ÍÎÃÎ ÌÀÑÑÈÂÀ " << endl;

        int values[] = { 7, 14, 21, 28 };

        DynamicArray<int> fromArray(values, 4);

        cout << "Ñîçäàííûé ìàññèâ: " << fromArray << endl;

        cout << "\n ÂÂÎÄ ÌÀÑÑÈÂÀ " << endl;

        DynamicArray<int> inputArray;
        istringstream input("3 10 20 30");

        input >> inputArray;

        cout << "Ââåäåííûé ìàññèâ: " << inputArray << endl;

        cout << "\n ÐÀÁÎÒÀ Ñ ÄÐÓÃÈÌ ÒÈÏÎÌ ÄÀÍÍÛÕ " << endl;

        DynamicArray<string> words;

        words += "Hello";
        words += "World";
        words += "C++";

        cout << "Ñòðîêîâûé ìàññèâ: " << words << endl;

        cout << "\n ÏÐÎÃÐÀÌÌÀ ÇÀÂÅÐØÅÍÀ " << endl;
    }
    catch (const exception& error)
    {
        cout << "Îøèáêà: " << error.what() << endl;
    }

    return 0;
}