#include "Lista.h"
#include <fstream>

void Lista::scriereFisier()
{
	fstream fisier;
	fisier.open("ListaCopii.txt", ios::app);
	fisier << "Nume: " << nume_prenume << "\n" << "Data: " << data_nasterii << "\n";
	fisier << "Dorite: ";
	for (auto it = cadouri_dorite.begin(); it != cadouri_dorite.end(); it++)
		fisier << it->first << " " << it->second << "  ";
	fisier << "\nPrimite: ";
	for (auto it = cadouri_primite.begin(); it != cadouri_primite.end(); it++)
		fisier << it->first << " " << it->second << "  ";
	fisier << "\nCuminte:" << cuminte_sau_obraznic << "\n";
	fisier << "Adresa:" << adresa_curenta << "\n\n";
}

Lista::Lista(string nume, string data, map<string, int> dorite, map<string, int> primite, string cuminte, string adresa)
	:nume_prenume(nume), data_nasterii(data), cadouri_dorite(dorite), cadouri_primite(primite),
	cuminte_sau_obraznic(cuminte), adresa_curenta(adresa)
{
	scriereFisier();
	cout << "copilul a fost adaugat\n";
}
