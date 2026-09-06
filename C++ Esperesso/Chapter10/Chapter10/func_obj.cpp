#include <iostream>
#include <string>
using namespace std;

class Negate
{
public:
	int operator()(int value) { return - value; }
};

class Add
{
public:
	int operator() (int x, int y){	return x + y;	}
};



int main()
{
	Negate neg;
	cout << neg(100);
}