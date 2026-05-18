#include "RangeRover.h"

RangeRover::RangeRover()
{
	fuel_cap = 90;
	fuel_consumption = 15;
	rain_avg_speed = 110;
	sun_avg_speed = 130;
	snow_avg_speed = 100;
	name = "RangeRover";
}

int RangeRover::GetFuelCap()
{
	return fuel_cap;
}

int RangeRover::GetFuelConsumption()
{
	return fuel_consumption;
}

int RangeRover::GetAvgSpeed(Weather x)
{
	if (x == Weather::Rain)
		return rain_avg_speed;
	if (x == Weather::Sunny)
		return sun_avg_speed;
	if (x == Weather::Snow)
		return snow_avg_speed;
}

const char* RangeRover::GetName()
{
	return name;
}
