#include <iostream>
#include <string>
#include "TemplateArray.h"

using namespace std;

class IntComparator : public Compare {
public:
    int CompareElements(void* e1, void* e2) override 
    {
        int v1 = *(int*)e1;
        int v2 = *(int*)e2;

        if (v1 < v2) return -1;
        if (v1 > v2) return 1;
        return 0;
    }
};

int CompareInts(const int& a, const int& b) {
    return a - b;
}

int main() {
    try {
        Array<int> v(2);
        v += 50;
        v += 10;
        v += 30;
        v += 20;

        cout << "Size: " << v.GetSize() << ", Capacity: " << v.GetCapacity() << endl;

        ArrayIterator<int> it = v.GetBeginIterator();
        cout << "Elemente: ";
        while (it != v.GetEndIterator()) {
            cout << *it.GetElement() << " ";
            ++it;
        }
        cout << endl << endl;

        v.Insert(1, 99);
        cout << "Dupa inserare la index 1: ";
        for (int i = 0; i < v.GetSize(); i++) cout << v[i] << " ";
        cout << endl;

        v.Delete(0);
        cout << "Dupa stergere la indexul 0: ";
        for (int i = 0; i < v.GetSize(); i++) cout << v[i] << " ";
        cout << endl << endl;

        IntComparator myComp;
        v.Sort(&myComp);
        cout << "Sortare: ";
        for (int i = 0; i < v.GetSize(); i++) cout << v[i] << " ";
        cout << endl << endl;

        int target = 30;
        int foundPos = v.BinarySearch(target);
        if (foundPos != -1) {
            cout << " Gasit la indexul " << foundPos << endl;
        }
        else {
            cout << "Valoarea nu a fost gasita" << endl;
        }
        cout << endl;
        cout << v[50] << endl; 

    }
    catch (const exception& e) {

        cerr << "Eroare: " << e.what() << endl;
    }

    return 0;
}