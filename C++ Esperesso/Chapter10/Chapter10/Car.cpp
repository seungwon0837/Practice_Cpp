#include <iostream>
#include "Pointer.h"
using namespace std;

int main()
{
	Car c1(100, 3, "Red");
	Pointer p1(new Car(200, 5, "Black"));

	p1->set_color("Blue");
	cout << *p1;

	return 0;
}