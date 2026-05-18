#pragma once
#include "Weather.h"
#include "Car.h"
class Circuit
{
	int length;
	Weather current;
	int nr_cars;
	Car* v[100];
	double r[100];
public:
	Circuit();
	~Circuit();
	void SetLength(int x);
	void SetWeather(Weather x);
	void AddCar(Car* x);
	void Race();
	void ShowFinalRanks(); // it will print the time each car needed to finish the circuit sorted from the fastest car to the slowest.
	void ShowWhoDidNotFinish();
};