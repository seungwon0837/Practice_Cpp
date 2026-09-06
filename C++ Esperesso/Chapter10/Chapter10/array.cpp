#include <iostream>
#include <cassert>
using namespace std;

class MyArray
{
	friend ostream& operator << (ostream&, const MyArray&);
private:
	int* data;
	int size;

public:
	MyArray(int size = 10);
	~MyArray();
	int getSize() const { return size; }
	MyArray& operator=(const MyArray& a);
	int& operator[](int i);
};

MyArray::MyArray(int s)
{
	size = (s > 0 ? s : 10); // 0보다 클 때는 s, 아니면 10으로 고정한다. (10은 디폴트 사이즈)
	data = new int[size];	// 배열 선언
	for (int i = 0; i < size; i++){	data[i] = 0;}	// 내부 0으로 초기화
}

MyArray:: ~MyArray(){	delete[]data;	data = NULL;	}

MyArray& MyArray::operator=(const MyArray& a)
// 앞에 쓰이는 &는 반환형이고, 뒤에 쓰이는 &는 참조로 읽는다. 
{
	if (&a != this)
	{
		delete[] data;
		size = a.size;
		data = new int[size];

		for (int i = 0; i < size; i++) { data[i] = a.data[i]; }
		return *this;
	}
}

int& MyArray::operator[](int index)
//배열의 인덱스에 맞게 입력되고 있는지 확인하고 막는 용도.
{
	assert(0 <= index && index < size);
	return data[index];
}


ostream& operator << (ostream &output, const MyArray& a)
{
	// output에 배열 값들을 공백 하나씩 해서 넣어놨고
	// 실제로는 그냥 출력값인거지 배열인걸 알고 뽑는게 아니다.
	for (int i = 0; i < a.size; i++)	{output << a.data[i] << ' ';}
	output << endl;
	return output;
}


int main()
{
	MyArray a1(10);
	
	for (int i = 0; i < 5; i++){	a1[i] = i + 1;	}
	cout << a1;
	
}