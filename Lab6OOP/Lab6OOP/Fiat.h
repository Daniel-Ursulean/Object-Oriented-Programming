#pragma once
#include "Car.h"
class Fiat : public Car
{
public:
    Fiat();
    int GetFuelCap();
    int GetFuelConsumption();
    int GetAvgSpeed(Weather x);
    const char* GetName();
};
