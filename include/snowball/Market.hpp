#pragma once
#include <vector>
#include <list>
#include <string>
#include <random>
#include <unordered_map>
#include <algorithm>
#include "snowball/Utilities.hpp"

class Market {
public:
    Market();
    ~Market();

    ReturnCode addPlayer(PlayerID playerID, std::string name);
    ReturnCode startProject();
    ReturnCode endProject();
private:
};