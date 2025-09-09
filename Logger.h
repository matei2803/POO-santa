#pragma once
#include <iostream>
#include <fstream>
#include <ctime>
#include <map>
#include <vector>
using namespace std;
class Logger
{
private:
    map<int, pair<int, int>> timp;
    void timer();
    void scrieFisier(string);
    static string users;
public:
    Logger(string);
    Logger(string, string);
};

