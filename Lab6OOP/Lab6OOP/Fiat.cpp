#include "Fiat.h"

Fiat::Fiat()
{
	fuel_cap = 40;
	fuel_consumption = 5;
	rain_avg_speed = 80;
	sun_avg_speed = 90;
	snow_avg_speed = 60;
	name = "Fiat";
}

int Fiat::GetFuelCap()
{
	return fuel_cap;
}

int Fiat::GetFuelConsumption()
{
	return fuel_consumption;
}

int Fiat::GetAvgSpeed(Weather x)
{
	if (x == Weather::Rain)
		return rain_avg_speed;
	if (x == Weather::Sunny)
		return sun_avg_speed;
	if (x == Weather::Snow)
		return snow_avg_speed;
}

const char* Fiat::GetName()
{
	return name;
}
