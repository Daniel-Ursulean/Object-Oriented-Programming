#define _CRT_SECURE_NO_WARNINGS
#include "Number.h"
#include <cstring>
#include <cstdio>

int ch2nr(char c)
{
	if (c >= '0' && c <= '9')
		return int(c - '0');
	else
		return int(c - 'A' + 10);
}

char nr2ch(int x)
{
	if (x < 10)
		return '0' + x;
	else
		return 'A' + x - 10;
}

int base10nr(const char* val, int b)
{
	int n = strlen(val);
	int x = 0;
	for (int i = 0; i < n; i++)
	{
		x = x * b + ch2nr(val[i]);
	}
	return x;
}

void nr2stringBase(char *v, int x, int b)
{
	int n = 0;
	do
	{
		v[n] = nr2ch(x % b);
		n++;
		x /= b;
	} while (x);
	v[n] = '\0';

	for (int i = 0; i < n / 2; i++) {
		char aux = v[i];
		v[i] = v[n - 1 - i];
		v[n - 1 - i] = aux;
	}
}

Number::Number(const char* value, int base)
{
	v = new char[strlen(value)+1];
	strcpy(v, value);
	b = base;
}

Number::~Number()
{
	delete[] v;
	v = nullptr;
}

Number::Number(int x)
{
	b = 10;
	char temp[256];
	nr2stringBase(temp, x, 10);
	v = new char[strlen(temp) + 1];
	strcpy(v, temp);
}

Number::Number(const Number& n)
{
	b = n.b;
	v = new char[strlen(n.v)+1];
	strcpy(v, n.v);
}

Number::Number(Number&& n)
{
	v = n.v;
	b = n.b;
	n.v = nullptr;
}

Number& Number::operator=(Number&& n)
{
	if (this != &n)
	{
		delete[] v;
		v = n.v;
		b = n.b;
		n.v = nullptr;
	}
	return *this;
}
Number& Number::operator=(const Number& n)
{
	v = new char[strlen(n.v) + 1];
	strcpy(v, n.v);
	b = n.b;
	return *this;
}
Number& Number::operator=(int x)
{
	char temp[255];
	nr2stringBase(temp, x, b);
	delete[]v;
	v = new char[strlen(temp) + 1];
	strcpy(v, temp);
	return *this;
}
Number& Number::operator=(const char* string)
{
	char temp[255];
	int x = base10nr(string, 10);
	nr2stringBase(temp, x, b);
	delete[]v;
	v = new char[strlen(temp) + 1];
	strcpy(v, temp);
	return *this;
}
Number operator+(const Number& n1, const Number& n2)
{
	int base;
	if (n1.b > n2.b)
		base = n1.b;
	else
		base = n2.b;
	int x = base10nr(n1.v, n1.b) + base10nr(n2.v, n2.b);
	char temp[256];
	nr2stringBase(temp, x, base);
	return Number(temp, base);
}

Number operator-(const Number& n1, const Number& n2)
{
	int base;
	if (n1.b > n2.b)
		base = n1.b;
	else
		base = n2.b;
	int x = base10nr(n1.v, n1.b) - base10nr(n2.v, n2.b);
	char temp[256];
	nr2stringBase(temp, x, base);
	return Number(temp, base);
}

Number& Number::operator+=(const Number& n)
{
	int x = base10nr(v, b) + base10nr(n.v, n.b);
	if (b < n.b)
		b = n.b;
	char temp[256];
	nr2stringBase(temp, x, b);
	delete[] this->v;
	this->v = new char[strlen(temp) + 1];
	strcpy(this->v, temp);
	return *this;
}

bool Number::operator>(const Number& n)
{
	return base10nr(v,b)>base10nr(n.v,n.b);
}

bool Number::operator<(const Number& n)
{
	return base10nr(v, b) < base10nr(n.v, n.b);
}

bool Number::operator>=(const Number& n)
{
	return base10nr(v, b) >= base10nr(n.v, n.b);
}

bool Number::operator<=(const Number& n)
{
	return base10nr(v, b) <= base10nr(n.v, n.b);
}

bool Number::operator==(const Number& n)
{
	return base10nr(v, b) == base10nr(n.v, n.b);
}

char Number::operator[](int i)
{
	return v[i];
}

Number& Number::operator--()
{
	strcpy(v, v + 1);
	return *this;
}

Number& Number::operator--(int)
{
	v[strlen(v) - 1] = '\0';
	return *this;
}

void Number::SwitchBase(int newBase)
{
	if (b == newBase)
		return;

	int x = base10nr(v, b);
	char temp[256] = {};
	int n = 0;
	b = newBase;
	do
	{
		temp[n] = nr2ch(x % b);
		n++;
		x /= b;
	} while (x);
	temp[n] = '\0';
	delete[]v;
	v = new char[n+1];
	strcpy(v, temp);
	for (int i = 0; i < n / 2; i++)
	{
		char aux = v[i];
		v[i] = v[n - 1 - i];
		v[n - 1 - i] = aux;
	}
	return;
}

void Number::Print()
{
	int n = strlen(v);
	for (int i = 0; i < n; i++)
		printf("%c", v[i]);
	printf("(%d)\n", b);

}

int Number::GetDigitsCount()
{
	return strlen(v);
}

int Number::GetBase()
{
	return b;
}


