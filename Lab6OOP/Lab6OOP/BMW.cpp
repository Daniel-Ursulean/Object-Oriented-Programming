#include "BMW.h"

BMW::BMW()
{
	fuel_cap = 60;
	fuel_consumption = 12;
	rain_avg_speed = 110;
	sun_avg_speed = 150;
	snow_avg_speed = 80;
	name = "BMW";
}

int BMW::GetFuelCap()
{
	return fuel_cap;
}

int BMW::GetFuelConsumption()
{
	return fuel_consumption;
}

int BMW::GetAvgSpeed(Weather x)
{
	if (x == Weather::Rain)
		return rain_avg_speed;
	if (x == Weather::Sunny)
		return sun_avg_speed;
	if (x == Weather::Snow)
		return snow_avg_speed;
}

const char* BMW::GetName()
{
	return name;
}
