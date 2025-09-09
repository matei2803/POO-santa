#pragma once
#include <iostream>
#include <vector>
#include <map>

using namespace std;

class Lista

{
private:
	string nume_prenume;
	string data_nasterii;
	map<string, int> cadouri_dorite, cadouri_primite;
	string cuminte_sau_obraznic;
	string adresa_curenta;
	void scriereFisier();
public:
	Lista(string, string, map<string, int>, map<string, int>, string, string);
	~Lista() {};
};

