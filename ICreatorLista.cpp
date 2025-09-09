#include "ICreatorLista.h"
ICreatorLista::ICreatorLista()
{
}

Lista* ICreatorLista::add(string nume, string data, map<string, int> dorite,
	map<string, int> primite, string cuminte, string adresa)
{
	return new Lista(nume, data, dorite, primite, cuminte, adresa);
}
