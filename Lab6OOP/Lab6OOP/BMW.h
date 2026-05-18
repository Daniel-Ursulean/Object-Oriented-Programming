#pragma once
#include "Car.h"
class BMW : public Car
{
public:
    BMW();
    int GetFuelCap() override;
    int GetFuelConsumption();
    int GetAvgSpeed(Weather x);
    const char* GetName();
};
