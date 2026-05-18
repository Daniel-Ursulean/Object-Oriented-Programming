#include "Seat.h"

Seat::Seat()
{
	fuel_cap = 50;
	fuel_consumption = 6;
	rain_avg_speed = 90;
	sun_avg_speed = 110;
	snow_avg_speed = 70;
	name = "Seat";
}

int Seat::GetFuelCap()
{
	return fuel_cap;
}

int Seat::GetFuelConsumption()
{
	return fuel_consumption;
}

int Seat::GetAvgSpeed(Weather x)
{
	if (x == Weather::Rain)
		return rain_avg_speed;
	if (x == Weather::Sunny)
		return sun_avg_speed;
	if (x == Weather::Snow)
		return snow_avg_speed;
}

const char* Seat::GetName()
{
	return name;
}
