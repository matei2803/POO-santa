#pragma once
#include <iostream>
#include <map>
#include "Exceptii.h"
#include "Mosul.h"
#include "Spiridus1.h"
#include "Spiridus2.h"
#include "Spiridus3.h"
using namespace std;

class CUtilizator
{
private:
	static CUtilizator* instance;
	CUtilizator();
	map<string, string> id_parola;
	int user_parola(string);
	void scriereFisier(string&, string&);
	void citireFisier();
	void incont(ISpiridus*);
	template<typename T>
	void logarea(int&, int&);
	template<typename T>
	void crearea(int&, int&);
public:
	static CUtilizator& getInstance();
	static void destroyInstance();
	void meniu();
};