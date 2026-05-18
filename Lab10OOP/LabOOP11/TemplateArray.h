#pragma once
#include <exception>
#include <iostream>
using namespace std;

template <class T> class Array;

class IndexOutOfRange : public exception
{
    virtual const char* what() const throw()
    {
        return "Indexul este inafara domeniului";
    }
};

class Compare
{
public:
    virtual int CompareElements(void* e1, void* e2) = 0;
};

template<class T>
class ArrayIterator
{
private:
    int Current;
    Array<T>* Parent;
public:
    ArrayIterator();
    ArrayIterator& operator ++ ();
    ArrayIterator& operator -- ();
    bool operator= (ArrayIterator<T>&);
    bool operator!=(const ArrayIterator<T>&);
    T* GetElement();
    friend class Array<T>;
};

template<class T>
class Array
{
private:
    T** List; // lista cu pointeri la obiecte de tipul T*
    int Capacity; // dimensiunea listei de pointeri
    int Size; // cate elemente sunt in lista
public:
    Array(); // Lista nu e alocata, Capacity si Size = 0
    ~Array(); // destructor
    Array(int capacity); // Lista e alocata cu 'capacity' elemente
    Array(const Array<T>& otherArray); // constructor de copiere

    T& operator[] (int index); // arunca exceptie daca index este out of range

    const Array<T>& operator+=(const T& newElem); // adauga un element de tipul T la sfarsitul listei si returneaza this
    const Array<T>& Insert(int index, const T& newElem); // adauga un element pe pozitia index, retureaza this. Daca index e invalid arunca o exceptie
    const Array<T>& Insert(int index, const Array<T>& otherArray); // adauga o lista pe pozitia index, retureaza this. Daca index e invalid arunca o exceptie
    const Array<T>& Delete(int index); // sterge un element de pe pozitia index, returneaza this. Daca index e invalid arunca o exceptie

    bool operator=(const Array<T>& otherArray);

    void Sort(); // sorteaza folosind comparatia intre elementele din T
    void Sort(int(*compare)(const T&, const T&)); // sorteaza folosind o functie de comparatie
    void Sort(Compare* comparator); // sorteaza folosind un obiect de comparatie

    // functii de cautare - returneaza pozitia elementului sau -1 daca nu exista
    int BinarySearch(const T& elem); // cauta un element folosind binary search in Array
    int BinarySearch(const T& elem, int(*compare)(const T&, const T&));//  cauta un element folosind binary search si o functie de comparatie
    int BinarySearch(const T& elem, Compare* comparator);//  cauta un element folosind binary search si un comparator

    int Find(const T& elem); // cauta un element in Array
    int Find(const T& elem, int(*compare)(const T&, const T&));//  cauta un element folosind o functie de comparatie
    int Find(const T& elem, Compare* comparator);//  cauta un element folosind un comparator

    int GetSize();
    int GetCapacity();

    ArrayIterator<T> GetBeginIterator();
    ArrayIterator<T> GetEndIterator();

    friend class ArrayIterator<T>;
};

template<class T>
inline Array<T>::Array()
{
    Capacity = 0;
    Size = 0;
    List = nullptr;
}

template<class T>
inline Array<T>::~Array()
{
    for (int i = 0; i < Size; i++)
        delete List[i];
    Capacity = 0;
    Size = 0;
    delete[] List;
}

template<class T>
inline Array<T>::Array(int capacity)
{
    Capacity = capacity;
    Size = 0;
    List = new T*[capacity];
}

template<class T>
inline Array<T>::Array(const Array<T>& otherArray)
{
    Capacity = otherArray.Capacity;
    Size = otherArray.Size;
    List = new T * [Capacity];
    for (int i = 0; i < Size; i++)
        List[i] = new T(*(otherArray.List[i]));
}

template<class T>
inline T& Array<T>::operator[](int index)
{
    if (index < 0 || index >= Size)
        throw IndexOutOfRange();
    return *(this->List[index]);
}

template<class T>
inline const Array<T>& Array<T>::operator+=(const T& newElem)
{
    if (Size == Capacity)
    {
        if (Capacity == 0)
            Capacity++;
        else
            Capacity = Capacity * 2;
        T** Copy = new T * [Capacity];
        for (int i = 0; i < Size; i++)
            Copy[i] = List[i];
        delete[] List;
        List = Copy;
    }
    List[Size] = new T(newElem);
    Size++;
    return *this;
}

template<class T>
inline const Array<T>& Array<T>::Insert(int index, const T& newElem)
{
    if (index < 0 || index > Size)
        throw IndexOutOfRange();
    if (Size == Capacity)
    {
        if (Capacity == 0)
            Capacity++;
        else
            Capacity = Capacity * 2;
        T** Copy = new T * [Capacity];
        for (int i = 0; i < Size; i++)
            Copy[i] = List[i];
        delete[] List;
        List = Copy;
    }
    for (int i = Size; i > index; i--)
        List[i] = List[i - 1];
    List[index] = new T(newElem);
    Size++;
    return *this;
}

template<class T>
inline const Array<T>& Array<T>::Insert(int index, const Array<T>& otherArray)
{
    if (index < 0 || index > Size)
        throw IndexOutOfRange();
    if (Size+otherArray.Size >= Capacity)
    {
        Capacity = Capacity*2 + otherArray.Size;
        T** Copy = new T * [Capacity];
        for (int i = 0; i < Size; i++)
            Copy[i] = List[i];
        delete[] List;
        List = Copy;
    }
    for (int i = Size-1; i >= index; i--)
        List[i+otherArray.Size] = List[i];
    for (int i = 0; i < otherArray.Size; i++)
        List[index + i] = new T(*(otherArray.List[i]));
    Size+=otherArray.Size;
    return *this;
}

template<class T>
inline const Array<T>& Array<T>::Delete(int index)
{
    if (index < 0 || index >= Size)
        throw IndexOutOfRange();
    delete List[index];
    for (int i = index; i < Size - 1; i++)
        List[i] = List[i + 1];
    List[Size - 1] = nullptr;;
    Size--;
    return *this;
}

template<class T>
inline bool Array<T>::operator=(const Array<T>& otherArray)
{
    if (this == &otherArray) 
        return true;
    for (int i = 0; i < Size; i++)
        delete List[i];
    delete[] List;
    Size = otherArray.Size;
    Capacity = otherArray.Capacity;
    List = new T * [Capacity];
    for (int i = 0; i < Size; i++)
        List[i] = new T(*(otherArray.List[i]));
    return true;
}

template<class T>
inline void Array<T>::Sort()
{
    for(int i=0; i<Size-1; i++)
        for(int j=i+1; j<Size; j++)
            if (*List[j] < *List[i])
            {
                T* aux = List[i];
                List[i] = List[j];
                List[j] = aux;
            }
}

template<class T>
inline void Array<T>::Sort(int(*compare)(const T&, const T&))
{
    for (int i = 0; i < Size - 1; i++)
        for (int j = i + 1; j < Size; j++)
            if (compare(*List[j],*List[i]) < 0)
            {
                T* aux = List[i];
                List[i] = List[j];
                List[j] = aux;
            }
}

template<class T>
inline void Array<T>::Sort(Compare* comparator)
{
    for (int i = 0; i < Size - 1; i++)
        for (int j = i + 1; j < Size; j++)
            if (comparator->CompareElements(List[j],List[i]) < 0)
            {
                T* aux = List[i];
                List[i] = List[j];
                List[j] = aux;
            }
}

template<class T>
inline int Array<T>::BinarySearch(const T& elem)
{
    int m;
    int st = 0, dr = Size - 1;
    while (st <= dr)
    {
        m = st + (dr - st) / 2;
        if (*List[m] == elem)
            return m; 
        if (elem < *List[m])
            dr = m - 1;
        else
            st = m + 1;
    }
    return -1;
}

template<class T>
inline int Array<T>::BinarySearch(const T& elem, int(*compare)(const T&, const T&))
{
    int m;
    int st = 0, dr = Size - 1;
    while (st <= dr)
    {
        m = st + (dr - st) / 2;
        if (compare(*List[m], elem)==0)
            return m;
        if (compare(*List[m], elem) > 0)
            dr = m - 1;
        else
            st = m + 1;
    }
    return -1;
}

template<class T>
inline int Array<T>::BinarySearch(const T& elem, Compare* comparator)
{
    int m;
    int st = 0, dr = Size - 1;
    while (st <= dr)
    {
        m = st + (dr - st) / 2;
        if (comparator->CompareElements(List[m],&elem) == 0)
            return m;
        if (comparator->CompareElements(List[m], &elem) > 0)
            dr = m - 1;
        else
            st = m + 1;
    }
    return -1;
}

template<class T>
inline int Array<T>::Find(const T& elem)
{
    for (int i = 0; i < Size; i++)
        if (*List[i] == elem)
            return i;
    return -1;
}

template<class T>
inline int Array<T>::Find(const T& elem, int(*compare)(const T&, const T&))
{
    for (int i = 0; i < Size; i++)
        if (compare(*List[i],elem)==0)
            return i;
    return -1;
}

template<class T>
inline int Array<T>::Find(const T& elem, Compare* comparator)
{
    for (int i = 0; i < Size; i++)
        if (comparator->CompareElements(List[i], &elem)==0)
            return i;
    return -1;
}

template<class T>
inline int Array<T>::GetSize()
{
    return Size;
}

template<class T>
inline int Array<T>::GetCapacity()
{
    return Capacity;
}

template<class T>
inline ArrayIterator<T> Array<T>::GetBeginIterator()
{
    ArrayIterator<T> it;
    it.Current = 0;
    it.Parent = this;
    return it;
}

template<class T>
inline ArrayIterator<T> Array<T>::GetEndIterator()
{
    ArrayIterator<T> it;
    it.Current = Size;
    it.Parent = this;
    return it;
}

template<class T>
inline ArrayIterator<T>::ArrayIterator()
{
    Current = 0;
    Parent = nullptr;
}

template<class T>
inline ArrayIterator<T>& ArrayIterator<T>::operator++() 
{
    Current++;
    return *this;
}

template<class T>
inline ArrayIterator<T>& ArrayIterator<T>::operator--() 
{
    Current--;
    return *this;
}

template<class T>
inline T* ArrayIterator<T>::GetElement() 
{
    return Parent->List[Current];
}

template<class T>
inline bool ArrayIterator<T>::operator!=(const ArrayIterator<T>& other) 
{
    return (this->Current != other.Current) || (this->Parent != other.Parent);
}

template<class T>
inline bool ArrayIterator<T>::operator=(ArrayIterator<T>& other) 
{
    this->Current = other.Current;
    this->Parent = other.Parent;
    return true;
}