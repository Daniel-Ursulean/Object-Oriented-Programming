#define _CRT_SECURE_NO_WARNINGS

#include "Math.h"
#include <cstring>
#include <cstdarg>

int Math::Add(int a, int b)
{
	return a+b;
}

int Math::Add(int a, int b, int c)
{
	return a+b+c;
}

double Math::Add(double a, double b)
{
	return a+b;
}

double Math::Add(double a, double b, double c)
{
	return a+b+c;
}

int Math::Mul(int a, int b)
{
	return a*b;
}

int Math::Mul(int a, int b, int c)
{
	return a*b*c;
}

double Math::Mul(double a, double b)
{
	return a*b;
}

double Math::Mul(double a, double b, double c)
{
	return a + b + c;
}

int Math::Add(int count, ...)
{
	int s=0;
	va_list arg;
	va_start(arg, count);
	for (int i = 0; i < count; i++)
		s += va_arg(arg,int);
	va_end(arg);
	return s;
}

char* Math::Add(const char* a, const char* b)
{
	if (a == nullptr || b == nullptr)
		return nullptr;
	int size = strlen(a) + strlen(b) + 1;
	char* c = new char[size];
	strcpy(c, a);
	strcat(c, b);
	return c;
}
