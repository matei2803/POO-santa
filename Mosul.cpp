#pragma once
#include "Mosul.h"
#include "ICreatorLista.h"
#include <string>
#include <fstream>
fstream myf;
Mosul* Mosul::instance = nullptr;

Mosul::Mosul()
{
	cout << "cont mos deschis\n";
}

Mosul& Mosul::getInstance()
{
	if (!Mosul::instance)
	{
		Mosul::instance = new Mosul();
	}
	return (*Mosul::instance);
}

void Mosul::destroyInstance()
{
	if (!Mosul::instance)
	{
		delete Mosul::instance;
		Mosul::instance = nullptr;
	}

}

map<string, int> Mosul::cadouriDorite()
{
	map<string, int> cadouri;
	string cuv, nrs;
	int nr;
	
	while (1)
	{
		cin >> cuv;
		if (cuv == ".") break;
		cin >> nrs;
		nr = stoi(nrs);
		cadouri.insert(make_pair(cuv, nr));
	}
	return cadouri;
}

void Mosul::Fabricate(map<string, int>& cadou)
{
	ifstream myfx;
	myfx.open("CadouriCreate.txt", ios::in);
	string jucarie;
	int nr;
	string line;
	while (getline(myfx, line))
	{
		string s;
		for (auto x : line)
		{
			if (x == ' ')
			{
				jucarie = s;
				s = "";
			}
			else {
				s = s + x;
			}
		}
		nr = stoi(s);
		cadou.insert(make_pair(jucarie, nr));
	}
	myfx.close();
}

void Mosul::updateFiles(map<string, int>& cadouri)
{
	ofstream myfy;
	myfy.open("CadouriCreate.txt", ios::out);
	for (auto it = cadouri.begin(); it != cadouri.end(); it++)
	{
		myfy << it->first << " ";
		myfy << it->second << "\n";
	}
	
	myfy.close();
}

map<string, int> Mosul::verificareDisponibilitate(map<string, int> dorite)
{
	map<string, int> fabricate, cadouri;
	Fabricate(fabricate); //preia cadourile fabricate de spiridusi
	int ok;
	for (auto it1 = dorite.begin(); it1 != dorite.end(); it1++)
	{
		ok = 0;
		for (auto it2 = fabricate.begin(); it2 != fabricate.end(); it2++)
		{
			if (it1->first == it2->first && it2->second != 0)
			{
				ok = 1;
				if (it2->second >= it1->second)
					it2->second -= it1->second;
				else
				{
					it1->second = it2->second;
					it2->second = 0;
				}
			}
		}
		if (!ok)
		{
			it1->second = -1;
		}
	}	
	for (auto it = dorite.begin(); it != dorite.end(); it++)
	{
		if (it->second != -1)
			cadouri.insert(make_pair(it->first, it->second));
	}
	updateFiles(fabricate); //update la atelier
	return cadouri;
}

void Mosul::adaugaCopil()
{
	string nume, data, cuminte, adresa;
	map<string, int> primite, dorite;
	cout << "Nume: "; cin >> nume;
	cout << "\nData nasterii: "; cin >> data;
	cout << "\nCadouri dorite: ";
	dorite = cadouriDorite();
	primite = verificareDisponibilitate(dorite);
	cout << "\nCadouri primite: ";
	for (auto it = primite.begin(); it != primite.end(); it++)
		cout << it->first << " " << it->second << "  ";

	cout << "\nCuminte: "; cin >> cuminte;
	cout << "\nAdresa: "; cin >> adresa;
	
	ICreatorLista::add(nume, data, dorite, primite, cuminte, adresa);
}
