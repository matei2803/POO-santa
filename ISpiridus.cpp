#include "ISpiridus.h"
#include "Exceptii.h"
#include <string>

void ISpiridus::citire()
{
    string jucarie;
    int nr;
    ifstream fin;
    fin.open("CadouriCreate.txt", ios::in);
    string line;
    while (getline(fin, line))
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
        cadouriDisponibile.insert(make_pair(jucarie, nr));
    }
    fin.close();
}

bool ISpiridus::repeat(string jucarie, int nr)
{
    citire();
    int ok = 0;
    for (auto it = cadouriDisponibile.begin(); it != cadouriDisponibile.end(); it++)
    {
        if (it->first == jucarie)
            ok = 1;
    }
    if (ok)
        return true;
    else return false;
}

void ISpiridus::insertmap(string jucarie, int nr)
{
    if (repeat(jucarie, nr))
    {
        for (auto it = cadouriDisponibile.begin(); it != cadouriDisponibile.end(); it++)
        {
            if (it->first == jucarie)
            {
                it->second += nr;
                break;
            }
        }
    }
    
    else
    {
        citire();
        cadouriDisponibile.insert(make_pair(jucarie, nr));
    }
    ofstream fout;
    fout.open("CadouriCreate.txt", ios::out);
    for (auto it = cadouriDisponibile.begin(); it != cadouriDisponibile.end(); it++)
    {
        fout << it->first << " ";
        fout << it->second << "\n";
    }
    fout.close();    
}

ISpiridus::ISpiridus()
{
}

Cadouri* ISpiridus::creazaCadouri(string tipul)
{
    string cai, culoare;
    int nr, piese, dim;

    if (tipul == "masina" || tipul == "tren")
    {
        cout << "\nnumar jucarii: "; cin >> nr;
        cout << "\ncai putere: "; cin >> cai;
        cout << "\nnr piese: "; cin >> piese;
    }

    else if (tipul == "papusa" || tipul == "minge")
    {
        cout << "\nnumar jucarii: "; cin >> nr;
        cout << "\nculoare: "; cin >> culoare;
        cout << "\ndimensiune: "; cin >> dim;
    }

    else throw Exceptii(604, "Nu se poate crea aceasta jucarie!");

    if (tipul == "masina")
    {
        pCadouri = new Masina(cai, piese, nr);
        insertmap(tipul, nr);
        return pCadouri;
    }
    else if (tipul == "tren")
    {
        pCadouri = new Tren(cai, piese, nr);
        insertmap(tipul, nr);
        return pCadouri;
    }
    else if(tipul == "minge")
    {
        pCadouri = new Minge(culoare, dim, nr);
        insertmap(tipul, nr);
        return pCadouri;
    }
    else if(tipul =="papusa")
    {
        pCadouri = new Papusa(culoare, dim, nr);
        insertmap(tipul, nr);
        return pCadouri;
    }
    else return NULL;
}
