#pragma once
#include <string>
#include "snowball/Utilities.hpp"

class Stock {
public:
    Stock(std::string s);
    std::string name;
    Money price;
};