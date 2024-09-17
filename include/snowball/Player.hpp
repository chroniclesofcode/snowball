#pragma once
#include <vector>
#include <unordered_set>
#include "snowball/Utilities.hpp"

class Player {
public:
    Player() = default;
    Player(uint32_t numStocks, PlayerID playerID, std::string name, uint16_t inf, uint16_t rep);

    std::vector<uint32_t> owned;
    Money money;
    Money result;
    PlayerID id;

    uint16_t punishment;
    uint16_t influences;
    uint16_t reports;

    std::string username;
    std::unordered_set<std::string> companies_owned;
    

    
};