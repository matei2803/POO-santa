#include "Exceptii.h"

Exceptii::Exceptii(int cod, string msj):cod(cod), mesaj(msj)
{
	
}

void Exceptii::getMsg()
{
	cout << "Eroare " << cod << ": " << mesaj << "\n";
}
