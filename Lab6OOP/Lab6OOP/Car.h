#pragma once
#include "Weather.h"
class Car
{
protected:
	int fuel_cap, fuel_consumption, rain_avg_speed, sun_avg_speed, snow_avg_speed;
	const char* name;
public:
	virtual ~Car() {};
	virtual int GetFuelCap() = 0;
	virtual int GetFuelConsumption() = 0;
	virtual int GetAvgSpeed( Weather x ) = 0;
	virtual const char* GetName() = 0;
};