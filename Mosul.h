#pragma once
#include <vector>
#include <map>
#include <iostream>

using namespace std;
class Mosul
{
private:
	static Mosul* instance;
	Mosul();
	map<string, int> cadouriDorite();
	map<string, int> verificareDisponibilitate(map<string, int>);
	void Fabricate(map<string, int>&);
	void updateFiles(map<string, int>&);
public:
	static Mosul& getInstance();
	static void destroyInstance();
	void adaugaCopil();
};
