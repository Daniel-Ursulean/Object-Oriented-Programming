#pragma once

#include "Car.h"
class RangeRover :  public Car
{
public:
    RangeRover();
    int GetFuelCap();
    int GetFuelConsumption();
    int GetAvgSpeed(Weather x);
    const char* GetName();
};
