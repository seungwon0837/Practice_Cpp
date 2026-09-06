#include <iostream>
#include <string>

using namespace std;

int main()
{
	int slices = 0;
	int persons = -1;
	int slice_per_person = 0;

	try 
	{
		cout << "피자 조각 수를 입력하시오 : ";	cin >> slices;
		cout << "사람 수를 입력하시오 : ";	cin >> persons;

		if (persons <= 0) { throw string("사람 수가 잘못 되었습니다."); }
		else if (slices <= 0) { throw string("피자 조각 수가 잘못 되었습니다."); }
		
		else
		{
			slice_per_person = slices / persons;
			cout << "1인에 피자는 " << slice_per_person << "조각입니다. " << endl;
		}

	}

	catch (string e) { cout << e << endl; }

}