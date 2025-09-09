#define _CRT_SECURE_NO_WARNINGS
#include "Logger.h"
#include <string>

string Logger::users;
fstream myfile;

Logger::Logger(string user)
{
    myfile.open("Fisier_jurnal.txt", ios::app);
    timer();
    scrieFisier(user);
    myfile << "s-a logat\n";
}

Logger::Logger(string info, string pers)
{ 
    timer();
    scrieFisier(users);
    if (info == "create" && pers == "mos")
        myfile << "a adaugat un copil in lista\n";
    else if (info == "create" && pers == "spiridus")
        myfile << "a fabricat cadouri\n";
    else if (info == "logout")
        myfile << "a iesit din cont\n";
    else if (info == "crearecont")
        myfile << "si-a creat cont\n";
}

void Logger::timer()
{
    time_t t= time(NULL);
    tm* timePtr= localtime(&t);
    int seconds = (timePtr->tm_sec);
    int minutes = (timePtr->tm_min);
    int hrs = (timePtr->tm_hour);
   
    timp.insert(make_pair(hrs, pair<int, int>{minutes, seconds}));
}

void Logger::scrieFisier(string user)
{
    for (auto it :timp)
        myfile << "[" << it.first << ":" << it.second.first << ":" << it.second.second << "] ";
    myfile << user << ": ";
    users = user;
}
