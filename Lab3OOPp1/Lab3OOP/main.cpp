#define _CRT_SECURE_NO_WARNINGS

#include "Math.h"
#include <iostream>


int main()
{
	printf("13 + 82 = %d\n", Math::Add(13, 82));
	printf("13 + 82 - 67 = %d\n", Math::Add(13, 82, -67));
	printf("13.7 + 82.12 = %.3f\n", Math::Add(13.7, 82.12));
	printf("13.7 + 82.12 - 67.309 = %.3f\n", Math::Add(13.7, 82.12, -67.309));
	printf("13 + 82 - 67 + 32 = %d\n", Math::Add(4, 13, 82, -67, 32));
	printf("2 * 12 = %d\n", Math::Mul(2,12));
	printf("2 * 12 * 9 = %d\n", Math::Mul(2,12,9));
	printf("2.5 * 12.1 = %.3f\n", Math::Mul(2.5,12.1));
	printf("2.5 * 12.1 * 9.75  = %.3f\n", Math::Mul(2.5,12.1,9.75));
	printf("\"ana\" + \" mere\" = %s", Math::Add("ana", " mere"));
	return 0;
}