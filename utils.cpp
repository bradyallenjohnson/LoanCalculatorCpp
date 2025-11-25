#include "utils.hpp"
#include <iostream>
#include <cstdlib>

using namespace std;

void validate(long double n, const string& type)
{
    if(n < 0)
    {
        cout << "Invalid " << type << "! Program Terminated." << endl;
        exit(1);
    }
}

long double stringToLongDouble(const string& s)
{
    try
    {
        return stold(s);
    }
    catch(...)
    {
        cout << "Invalid input! Program Terminated." << endl;
        exit(1);
    }
}
