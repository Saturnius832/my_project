#include <iostream>
#include <clocale>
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
    numbers += 15;
    numbers += 5;

    cout << "Èñõîäíûé ìàññèâ: " << numbers << endl;

    cout << "\n ÄÎÁÀÂËÅÍÈÅ ÝËÅÌÅÍÒÀ ÏÎ ÈÍÄÅÊÑÓ " << endl;

    numbers.insert(2, 100);
    cout << "Ïîñëå äîáàâëåíèÿ: " << numbers << endl;

    cout << "\n ÏÎÈÑÊ ÝËÅÌÅÍÒÀ " << endl;

    int index = numbers.find(30);

    if (index != -1)
        cout << "Ýëåìåíò íàéäåí. Èíäåêñ: " << index << endl;
    else
        cout << "Ýëåìåíò íå íàéäåí" << endl;

    cout << "\n ÓÄÀËÅÍÈÅ ÝËÅÌÅÍÒÀ " << endl;

    numbers.removeAt(2);
    cout << "Ïîñëå óäàëåíèÿ ïî èíäåêñó: " << numbers << endl;

    numbers.remove(15);
    cout << "Ïîñëå óäàëåíèÿ çíà÷åíèÿ 15: " << numbers << endl;

    cout << "\n ÌÈÍÈÌÀËÜÍÛÉ È ÌÀÊÑÈÌÀËÜÍÛÉ ÝËÅÌÅÍÒÛ " << endl;

    int minValue;
    int maxValue;

    if (numbers.getMin(minValue))
        cout << "Ìèíèìóì: " << minValue << endl;

    if (numbers.getMax(maxValue))
        cout << "Ìàêñèìóì: " << maxValue << endl;

    cout << "\n ÑÎÐÒÈÐÎÂÊÀ " << endl;

    numbers.sort();
    cout << "Îòñîðòèðîâàííûé ìàññèâ: " << numbers << endl;

    cout << "\n ÊÎÏÈÐÎÂÀÍÈÅ È ÑÐÀÂÍÅÍÈÅ " << endl;

    DynamicArray<int> copy(numbers);

    cout << "Êîïèÿ ìàññèâà: " << copy << endl;
    cout << "Ìàññèâû ðàâíû: " << (numbers == copy ? "Äà" : "Íåò") << endl;

    copy += 50;

    cout << "Ïîñëå èçìåíåíèÿ êîïèè: " << copy << endl;
    cout << "Ìàññèâû ðàâíû: " << (numbers != copy ? "Íåò" : "Äà") << endl;

    cout << "\n ÎÁÚÅÄÈÍÅÍÈÅ ÌÀÑÑÈÂÎÂ " << endl;

    DynamicArray<int> extra;
    extra += 200;
    extra += 300;

    DynamicArray<int> combined = numbers + extra;

    cout << "Ïåðâûé ìàññèâ: " << numbers << endl;
    cout << "Âòîðîé ìàññèâ: " << extra << endl;
    cout << "Îáúåäèíåííûé ìàññèâ: " << combined << endl;

    cout << "\n ÓÄÀËÅÍÈÅ ÂÑÅÕ ÎÄÈÍÀÊÎÂÛÕ ÝËÅÌÅÍÒÎÂ " << endl;

    numbers += 5;
    numbers += 5;

    cout << "Äî óäàëåíèÿ: " << numbers << endl;

    int removed = numbers.removeAll(5);

    cout << "Óäàëåíî ýëåìåíòîâ: " << removed << endl;
    cout << "Ïîñëå óäàëåíèÿ: " << numbers << endl;

    return 0;
}