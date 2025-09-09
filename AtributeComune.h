#pragma once
#include "Cadouri.h"
class AtributeComune :
    public Cadouri
{
private:
    string culoare;
    int dimensiune;
public:
    AtributeComune(string, int, int);
    virtual ~AtributeComune() {};
};

