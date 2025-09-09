#pragma once
#include <iostream>
using namespace std;
class Exceptii
{
private:
	string mesaj;
	int cod;
public:
	Exceptii(int, string);
	void getMsg();
};

