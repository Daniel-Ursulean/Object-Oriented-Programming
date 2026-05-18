#include "Sort.h"
#include <cstdlib>
#include <cstdarg>
#include <ctime>
#include <cstring>

Sort::Sort(int nr, int min, int max)
{
	srand(time(0));
	this->n = nr;
	int diff = max - min + 1;
	for (int i = 0; i < nr; i++)
		this->a[i] = rand() % diff + min;
}

Sort::Sort(std::initializer_list<int> list)
{
	this->n = 0;
	for (int x : list)
	{
		this->a[this->n] = x;
		this->n++;
	}
}

Sort::Sort(int nr, int* arr)
{
	this->n = nr;
	for (int i = 0; i < this->n; i++)
		this->a[i] = arr[i];
}

Sort::Sort(int nr, ...)
{
	this->n = nr;
	va_list arg;
	va_start(arg, nr);
	for (int i = 0; i < nr; i++)
		this->a[i] = va_arg(arg, int);
	va_end(arg);
}

Sort::Sort(const char* s)
{
	int n = strlen(s);
	int x = 0, j = 0;
	for (int i = 0; i < n; i++)
	{
		if (s[i] != ',')
		{
			x = x*10 + (s[i] - '0');
		}
		else
		{
			this->a[j] = x;
			x = 0;
			j++;
		}
	}
	this->a[j] = x;
	j++;
	this->n = j;
}

void Sort::InsertSort(bool ascendent)
{
	if(ascendent)
		for (int i = 1; i < this->n; i++)
		{
			int aux = this->a[i];
			int j = i-1;
			while (j>=0 && this->a[j] > aux)
			{
				this->a[j + 1] = this->a[j];
				j--;
			}
			this->a[j + 1] = aux;
		}
	else
		for (int i = 1; i < this->n; i++)
		{
			int aux = this->a[i];
			int j = i - 1;
			while (j>=0 && this->a[j] < aux)
			{
				this->a[j + 1] = this->a[j];
				j--;
			}
			this->a[j + 1] = aux;
		}
}

void quickSort(int v[], int st, int dr, bool ascendent)
{
	if (st < dr)
	{
		int m = (st + dr) / 2;
		int aux = v[st];
		v[st] = v[m];
		v[m] = aux;
		int i = st, j = dr, d = 0;
		while (i < j)
		{
			if (v[i] > v[j] && ascendent)
			{
				aux = v[i];
				v[i] = v[j];
				v[j] = aux;
				d = 1 - d;
			}
			else if (v[i] < v[j] && !ascendent)
			{
				aux = v[i];
				v[i] = v[j];
				v[j] = aux;
				d = 1 - d;
			}
			i += d;
			j -= 1 - d;
		}
		quickSort(v, st, i - 1, ascendent);
		quickSort(v, i + 1, dr, ascendent);
	}
}

void Sort::QuickSort(bool ascendent)
{
	quickSort(this->a, 0, this->n - 1, ascendent);
}


void Sort::BubbleSort(bool ascendent)
{
	for(int i=0; i<this->n-1; i++)
		for (int j = i + 1; j < this->n; j++)
		{
			if (ascendent && this->a[i] > this->a[j])
			{
				int aux = this->a[i];
				this->a[i] = this->a[j];
				this->a[j] = aux;
			}
			else if (!ascendent && this->a[i] < this->a[j])
			{
				int aux = this->a[i];
				this->a[i] = this->a[j];
				this->a[j] = aux;
			}
		}
			
}

void Sort::Print()
{
	for (int i = 0; i < this->n; i++)
		printf("%d ", this->a[i]);
	printf("\n");
}

int Sort::GetElementsCount()
{
	return this->n;
}

int Sort::GetElementFromIndex(int index)
{
	return this->a[index];
}
