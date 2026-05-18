#pragma once
class Number
{
	char* v;
	int b;
public:
	//constructers
	Number(const char* value, int base); 
	~Number();
	Number(int x);
	Number(const Number& n);
	Number(Number&& n);

	//operators
	Number& operator=(Number&& n);
	Number& operator=(const Number& n);
	Number& operator=(int x);
	Number& operator=(const char *string);
	friend Number operator+(const Number& n1, const Number& n2);
	friend Number operator-(const Number& n1, const Number& n2);
	Number& operator+=(const Number& n);
	bool operator>(const Number& n);
	bool operator<(const Number& n);
	bool operator>=(const Number& n);
	bool operator<=(const Number& n);
	bool operator==(const Number& n);
	char operator [] (int i);
	Number& operator-- ();
	Number& operator-- (int);

	//methods
	void SwitchBase(int newBase);
	void Print();
	int  GetDigitsCount(); // returns the number of digits for the current number
	int  GetBase(); // returns the current base
};