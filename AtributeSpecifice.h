#pragma once
#include "Cadouri.h"
class AtributeSpecifice :
    public Cadouri
{
private:
    string cai_putere;
    int nr_piese;
public:
    AtributeSpecifice(string, int, int);
    virtual ~AtributeSpecifice() {};
};

