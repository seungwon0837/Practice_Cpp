#pragma once
#include "Car.h"

class Pointer
{
private:
	Car* c1;
	// 어떤 대상의 포인터다. 
public:
	Pointer(Car* pi) : c1(pi) {}
	~Pointer() { delete c1; }
	Car* operator->() const { return c1; }
	// 그 대상의 포인터를 준다. 
	Car& operator*() const { return *c1; }
	// 그 대상의 값을 준다. 
};
