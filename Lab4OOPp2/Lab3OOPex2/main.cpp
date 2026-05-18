#include "Canvas.h"

int main()
{
	Canvas a(50, 50);
	a.SetPoint(2, 5, '0');
	a.DrawLine(25, 28, 42, 4, '0');
	a.DrawRect(2, 6, 40, 19, 'x');
	a.FillRect(27, 30, 39, 42, 'Q');
	a.DrawCircle(11, 16,4,'D');
	a.Print();
	return 0;
}