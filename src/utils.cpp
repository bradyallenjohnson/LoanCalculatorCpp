#include "utils.hpp"
#include <iostream>
#include <cstdlib>

using namespace std;

void validate(long double n, const string& type)
{
    if(n < 0)
    {
       throw std::runtime_error("Invalid " + type + " provided!");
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
        throw std::runtime_error("Invalid "+ s + " provided!");
    }
}
