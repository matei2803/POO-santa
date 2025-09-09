#pragma once
#include <map>
#include <iostream>
#include <fstream>
#include "Masina.h"
#include "Papusa.h"
#include "Tren.h"
#include "Minge.h"

using namespace std;
class ISpiridus
{
private:
	Cadouri* pCadouri;
	map<string, int> cadouriDisponibile;
	void citire();
	void insertmap(string, int);
	bool repeat(string, int);
public:
	ISpiridus();
	Cadouri* creazaCadouri(string);
	virtual ~ISpiridus() {};
};

