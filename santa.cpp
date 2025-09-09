#include <iostream>
#include "CUtilizator.h"
using namespace std;

int main()
{
	CUtilizator cont = CUtilizator::getInstance();
	cont.meniu();
	
	return 0;
}