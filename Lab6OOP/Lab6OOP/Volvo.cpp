#include "Volvo.h"

Volvo::Volvo()
{
	fuel_cap = 60;
	fuel_consumption = 7;
	rain_avg_speed = 80;
	sun_avg_speed = 100;
	snow_avg_speed = 60;
	name = "Volvo";
}

int Volvo::GetFuelCap()
{
	return fuel_cap;
}

int Volvo::GetFuelConsumption()
{
	return fuel_consumption;
}

int Volvo::GetAvgSpeed(Weather x)
{
	if (x == Weather::Rain)
		return rain_avg_speed;
	if (x == Weather::Sunny)
		return sun_avg_speed;
	if (x == Weather::Snow)
		return snow_avg_speed;
}

const char* Volvo::GetName()
{
	return name;
}
