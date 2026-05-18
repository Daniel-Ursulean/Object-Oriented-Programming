#include "Circuit.h"
#include <iostream>

Circuit::Circuit()
{
	nr_cars = 0;
	length = 100;
	current = Weather::Sunny;
}

Circuit::~Circuit()
{
	for (int i = 0; i < nr_cars; i++)
		delete v[i];
}

void Circuit::SetLength(int x)
{
	length = x;
}

void Circuit::SetWeather(Weather x)
{
	current = x;
}

void Circuit::AddCar(Car* x)
{
	v[nr_cars] = x;
	nr_cars++;
}

void Circuit::Race()
{
	for (int i = 0; i < nr_cars; i++)
	{
		double max_distantce = (double)v[i]->GetFuelCap() / v[i]->GetFuelConsumption() * 100;
		if (max_distantce >= (double)length)
			r[i] = (double)length / v[i]->GetAvgSpeed(current);
		else
			r[i] = max_distantce - length;
	}
	for(int i=0; i<nr_cars - 1; i++)
		for (int j = i + 1; j < nr_cars; j++)
		{
			if ((r[i] > r[j] && (r[i]>=0) == (r[j] >= 0)) || (r[i]<0 && r[j]>=0))
			{
				double aux = r[i];
				r[i] = r[j];
				r[j] = aux;
				Car* auxx;
				auxx = v[i];
				v[i] = v[j];
				v[j] = auxx;

			}
		}
}

void Circuit::ShowFinalRanks()
{
	printf("\nResults:\n");
	for (int i = 0; i < nr_cars && r[i] >= 0; i++)
		printf("%d: %s - %.2fh\n",i+1,v[i]->GetName(), r[i]);
}

void Circuit::ShowWhoDidNotFinish()
{
	printf("Did not finish:\n");
	for (int i = nr_cars-1; i >= 0 && r[i] < 0; i--)
		printf("%s ", v[i]->GetName());
}
