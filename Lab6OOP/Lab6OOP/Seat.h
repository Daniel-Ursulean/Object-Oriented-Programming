#pragma once
#pragma once
#include "Car.h"
class Seat : public Car
{
public:
    Seat();
    int GetFuelCap() override;
    int GetFuelConsumption();
    int GetAvgSpeed(Weather x);
    const char* GetName();
};
