#pragma once
#include "Car.h"
class Volvo: public Car
{
public:
	Volvo();
    int GetFuelCap() ;
    int GetFuelConsumption() ;
    int GetAvgSpeed(Weather x) ;
    const char* GetName() ;
};