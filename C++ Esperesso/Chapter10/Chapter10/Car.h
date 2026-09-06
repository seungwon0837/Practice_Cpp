#pragma once
#include <string>
#include <iostream>
using namespace std;

class Car
{
	friend ostream& operator<<(ostream& os, const Car& c);
private:
	int speed;
	int gear;
	string color;
public:
	void set_speed(int s) { speed = s; }
	void set_gear(int g) { gear = g; }
	void set_color(string c) { color = c; }
	int get_speed() const { return speed; }
	int get_gear() const { return gear; }
	string get_color() const { return color; }

	Car(int s = 0, int g = 1, string c = "white") : speed(s), gear(g), color(c) {}
};

ostream& operator<<(ostream& os, const Car& c)
{
	os << "속도 : " << c.speed << endl << "기어 : " << c.gear << endl << "색깔 : " << c.color << endl;
	return os;
}
