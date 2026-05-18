#include "Sort.h"
#include <iostream>

int main()
{
	Sort s1(6, 3, 69);
	s1.Print();
	Sort s2 = {6,89,32,65,12,65};
	s2.Print();
	int a[6] = { 6,89,32,65,12,65 };
	Sort s3(6, a);
	s3.Print();
	Sort s4(6, 6, 89, 32, 65, 12, 65);
	s4.Print();
	Sort s5="6,89,32,65,12,65";
	s5.Print();
	printf("Count s5: %d, Element i=3 s5: %d\n", s5.GetElementsCount(), s5.GetElementFromIndex(3));
	s3.BubbleSort(true);
	s3.Print();
	s4.InsertSort(false);
	s4.Print();
	s5.QuickSort(false);
	s5.Print();
	return 0;
}