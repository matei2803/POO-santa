#pragma once
#include "Lista.h"
#include <iostream>
#include <map>
#include <vector>

using namespace std;

class ICreatorLista
{
public:
	ICreatorLista();
	static Lista* add(string, string, map<string, int>, map<string, int>, string, string);
	virtual ~ICreatorLista() {};
};

