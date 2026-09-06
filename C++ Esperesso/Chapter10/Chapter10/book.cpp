#include <iostream>
#include <string>
using namespace std;

class Book
{
private:
	int isbn;
	string title;

public:
	Book(int i, string t) :isbn(i), title(t) {}
	explicit Book(int isbn) { this->isbn = isbn; this->title = "Unknown"; }
	operator int() const { return isbn; }
	void display() { cout << "ISBN : " << isbn << endl << "TITLE : " << title << endl << endl; }
};

bool check(int isbn)
{
	cout << isbn << endl;
	return true;
}

int main() 
{
	Book b1(9782001, "Harry Potter");
	b1.display();
	
	int isbn = b1;
	cout << isbn << endl;
	cout << boolalpha << check(b1) << endl;
	return 0;
}