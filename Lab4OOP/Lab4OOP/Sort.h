#pragma once
#include <iostream>
#include <initializer_list>

class Sort
{
    int a[100] = {};
    int n;
public:
    Sort(int, int, int);
    Sort(std::initializer_list<int> list);
    Sort(int, int *arr);
    Sort(int nr,  ...);
    Sort(const char*);
    void InsertSort(bool ascendent = false);
    void QuickSort(bool ascendent = false);
    void BubbleSort(bool ascendent = false);
    void Print();
    int  GetElementsCount();
    int  GetElementFromIndex(int index);
};