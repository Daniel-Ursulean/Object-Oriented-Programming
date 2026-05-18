#include "Weather.h"
#include "Circuit.h"
#include "Car.h"
#include "Volvo.h"
#include "BMW.h"
#include "Fiat.h"
#include "Seat.h"
#include "RangeRover.h"

int main()
{
	Circuit c;
	c.SetLength(600);
	c.SetWeather(Weather::Rain);
	c.AddCar(new Volvo());
	c.AddCar(new BMW());
	c.AddCar(new Seat());
	c.AddCar(new Fiat());
	c.AddCar(new RangeRover());
	c.Race();
	c.ShowFinalRanks(); 
	c.ShowWhoDidNotFinish(); 
	return 0;
}
