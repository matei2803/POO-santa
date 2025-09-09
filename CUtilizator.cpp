#include "CUtilizator.h"
#include "Logger.h"
#include <fstream>
#include <string>
#include <typeinfo>

CUtilizator* CUtilizator::instance = nullptr;

CUtilizator::CUtilizator()
{
}

CUtilizator& CUtilizator::getInstance()
{
	if (!CUtilizator::instance)
	{
		CUtilizator::instance = new CUtilizator();
	}
	return (*CUtilizator::instance);
}

void CUtilizator::destroyInstance()
{
	if (!CUtilizator::instance)
	{
		delete CUtilizator::instance;
		CUtilizator::instance = nullptr;
	}
}

void CUtilizator::scriereFisier(string& user, string& parola)
{
	ofstream fout;
	int ok = 1;
	fout.open("FisierUseri.txt", ios::out);
	for (auto it = id_parola.begin(); it != id_parola.end(); it++)
	{
		if (it->first == user)
			ok = 0;
	}

	if (ok)
	{
		Logger("crearecont", "user");
		id_parola.insert(make_pair(user, parola));
		cout << "Contul a fost creat!\n";
	}

	for (auto it = id_parola.begin(); it != id_parola.end(); it++)
	{
		fout << it->first << " " << it->second << "\n"; 
	}

	fout.close();
	if(!ok)
		throw Exceptii(504, "Contul este deja creat!");
}

void CUtilizator::citireFisier()
{
	string user, parola;
	ifstream fin;
	fin.open("FisierUseri.txt", ios::in);
	string line;
	while (getline(fin, line))
	{
		string s;
		for (auto x : line)
		{
			if (x == ' ')
			{
				user = s;
				s = "";
			}
			else {
				s = s + x;
			}
		}
		parola = s;
		id_parola.insert(make_pair(user, parola));
	}
	fin.close();
}

void CUtilizator::incont(ISpiridus* spiridus)
{
	string create;
	cout << "Scrie create pentru a fabrica o jucarie\n";
	cout << "Scrie logout pentru a te deconecta\n";
	while (cin >> create)
	{
		
		if (create == "create")
		{
			system("cls");
			string jucarie;
			cout << "vei crea jucaria... ";
			cin >> jucarie;
			spiridus->creazaCadouri(jucarie);
			Logger("create", "spiridus");
		}

		if (create == "logout")
		{
			Logger("logout", "spiridus");
			system("cls");
			cout << "La revedere!";
			break;
		}

		cout << "Scrie create pentru a fabrica o jucarie\n";
		cout << "Scrie logout pentru a te deconecta\n";
	}
}

template<typename T>
void CUtilizator::logarea(int& ok, int& cont)
{
	try
	{
		if (user_parola("login"))// 1-id si parola se potrivesc cu cele din fisier
		{
			ok = 1;
			system("cls");
			ISpiridus* spiridus = new T();
			incont(spiridus); //apelarea urmatoarelor actiuni facute de spiridus
		}
	}

	catch (Exceptii& e)
	{
		e.getMsg();
	}

	while (!ok)//cazul in care parola sau id sunt gresite
	{
		cout << "\nincearca din nou apasand tasta 4:\n";
		cin >> cont;
		if (cont == 4)
		{
			ok = 0;
			if (typeid(T) == typeid(Spiridus1))
				cont = 1;
			else if (typeid(T) == typeid(Spiridus2))
				cont = 2;
			else if (typeid(T) == typeid(Spiridus3))
				cont = 3;
			break;
		}
	}
}

template<>
void CUtilizator::logarea<Mosul>(int& ok, int& cont)
{
	try
	{
		if (user_parola("login")) // 1-id si parola se potrivesc cu cele din fisier
		{
			ok = 1;
			system("cls");
			Mosul mos = Mosul::getInstance();

			string create;
			cout << "Scrie create pentru a adauga un copil in lista\n";
			cout << "Scrie logout pentru a te deconecta\n";
			while (cin >> create)
			{
				if (create == "create")
				{
					system("cls");
					mos.adaugaCopil();
					Logger("create", "mos");
				}
				if (create == "logout")
				{
					Logger("logout", "mos");
					system("cls");
					cout << "La revedere!";
					break;
				}
				system("cls");
				cout << "Scrie create pentru a adauga un copil in lista\n";
				cout << "Scrie logout pentru a te deconecta\n";
			}
		}

	}

	catch (Exceptii& e)
	{
		e.getMsg();
	}

	while (!ok) //cazul in care parola sau id sunt gresite
	{
		cout << "\nIncearca din nou apasand tasta 0:\n";
		cin >> cont;
		if (cont == 0)
		{
			ok = 0;
			break;
		}
	}
}

int CUtilizator::user_parola(string cuv)
{
	string user, parola;
	int ok = 0;
	cout << "introduce username: ";
	cin >> user;
	cout << "\nintroduce parola: ";
	cin >> parola;
	citireFisier(); //map<> id_parola preia toate id urile si parolele din fisier
	
	if (cuv == "login")
	{
		for (auto it = id_parola.begin(); it != id_parola.end(); it++)
		{		
			if (it->first == user)
			{
				ok = 1;
				if (it->second == parola)
				{
					Logger(it->first); //scrierea in fisier .log
					return 1;
				}
			}
		}
		if (ok == 0)
			throw Exceptii(304, "NU exista acest user!");
		else if (ok == 1)
			throw Exceptii(304, "Parola gresita!");
	}

	else if (cuv == "creare")
	{
		scriereFisier(user, parola); //verificare daca contul este deja creat si scrierea id_parola in fisier
	}

	return 0;
}

template<typename T>
void CUtilizator::crearea(int& ok, int& cont)
{
	try
	{
		ok = 1;
		user_parola("creare");
		if (typeid(T) == typeid(Spiridus1))
		{
			cout << "Apasa 1 pentru a te loga\n";
			cin >> cont;
			if (cont == 1)
				ok = 0; //dupa creare se va conecta la cont
		}

		else if (typeid(T) == typeid(Spiridus2))
		{
			cout << "Apasa 2 pentru a te loga\n";
			cin >> cont;
			if (cont == 2)
				ok = 0;//dupa creare se va conecta la cont
		}

		else if (typeid(T) == typeid(Spiridus3))
		{
			cout << "Apasa 3 pentru a te loga\n";
			cin >> cont;
			if (cont == 3)
				ok = 0;//dupa creare se va conecta la cont
		}

		else if (typeid(T) == typeid(Mosul))
		{
			cout << "Apasa 0 pentru a te loga\n";
			cin >> cont;
			if (cont == 0)
				ok = 0;//dupa creare se va conecta la cont
		}

		system("cls");
	}

	catch (Exceptii& e)
	{
		e.getMsg();
		if (typeid(T) == typeid(Mosul))
			return; //mosul are un singur cont
		string rasp;
		cout << "Incerci din nou?y/n\n";
		cin >> rasp;
		if (rasp == "y")
			ok = 0;
		else if (rasp == "n")
			ok = 1;
	}
}

void CUtilizator::meniu()
{
	int cont, ok = 0;
	cout << "\t\t\tMENIU\nApasa:\n10 - creare cont mosul\n0 - login mosul\n11 - creare cont spiridus1\n";
	cout << "1 - login spiridus1\n12 - creare cont spiridus2\n2 - login spiridus2\n";
	cout << "13 - creare cont spiridus2\n3 - login spiridus2\n";
	cin >> cont;
	while (!ok)
	{
		switch (cont) //verificarea actiunii dorite
		{
		case 0:
			logarea<Mosul>(ok, cont);	
			break;

		case 10:
			crearea<Mosul>(ok, cont);
			break;

		case 1:	
			logarea<Spiridus1>(ok, cont);
			break;
		case 11:
			crearea<Spiridus1>(ok, cont);
			break;

		case 2:
			logarea<Spiridus2>(ok, cont);
			break;
		case 12:
			crearea<Spiridus2>(ok, cont);
			break;

		case 3:
			logarea<Spiridus3>(ok, cont);
			break;
		case 13:

			crearea<Spiridus3>(ok, cont);
			break;

		default:
			cout<<"nu exista in meniu\nIncearca din nou: ";
			cin >> cont;
			break;
		}
	}
}
